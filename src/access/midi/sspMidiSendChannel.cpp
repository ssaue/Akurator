/*
  ==============================================================================

	sspMidiSendChannel.cpp
	Created: 15 Nov 2023
	Author:  Sigurd Saue

  ==============================================================================
*/

#include "sspMidiSendChannel.h"
#include "domain/core/sspDomainPrimitives.h"
#include "access/sspDebug.h"


sspMidiSendChannel::~sspMidiSendChannel()
{
	stop();
}

void sspMidiSendChannel::sendMessage(std::string, ArgumentVector arguments)
{
	// Convert arguments to a vector of bytes
	std::vector<juce::uint8> bytes;
	bytes.reserve(arguments.size());

	for (const auto& arg : arguments)
	{
		const int value = std::get<int>(arg);
		// TODO: Need a better way to handle this, but for now just ignore values outside the MIDI range
		if (value < 0 || value > 255) return;

		bytes.push_back(static_cast<juce::uint8>(value));
	}
	DBOUT("Sending message: ");
	for (const auto& byte : bytes) {
		DBOUT("b" << static_cast<int>(byte) << " ");
	}
	DBOUT(", total " << bytes.size() << " bytes\n");

	if (!bytes.empty())
	{
		juce::MidiMessage message(bytes.data(), static_cast<int>(bytes.size()));
		if (out_device_ != nullptr)
			out_device_->sendMessageNow(message);
	}
}


bool sspMidiSendChannel::play(const std::string& file_path, std::weak_ptr<sspValue> tempo_fac)
{
	juce::File file(file_path);
	juce::FileInputStream midi_stream(file);
	if (midi_stream.failedToOpen()) {
		return false;
	}

	if (not midi_file_.readFrom(midi_stream, false, nullptr)) {
		return false;
	}
	midi_file_.convertTimestampTicksToSeconds();

	tempo_fac_ = tempo_fac.lock();
	play_thread_ = std::thread(&sspMidiSendChannel::play_thread, this);
	play_thread_.detach();

	return true;
}

void sspMidiSendChannel::play_thread()
{
	juce::MidiMessageSequence sequence;

	// Merge the midi tracks into a single-track sequence
	for (auto i = 0; i < midi_file_.getNumTracks(); ++i) {
		auto* track = midi_file_.getTrack(i);
		if (track->getNumEvents() > 0) sequence.addSequence(*track, 0.0);
	}

	used_channels_.clear();
	play_is_running_ = true;
	double previous_stamp = 0.0;

	for (auto event : sequence) {
		std::unique_lock<std::mutex> lck{ play_lock_ };

		const auto& message = event->message;
		auto timestamp = message.getTimeStamp();
		auto relative_stamp = timestamp - previous_stamp;
		previous_stamp = timestamp;

		if (tempo_fac_) relative_stamp *= tempo_fac_->getValue();

		using namespace std::chrono;
		auto wait_time = duration_cast<steady_clock::duration>(duration<double>(relative_stamp));

		play_cv_.wait_for(lck, wait_time, [&]{ return not play_is_running_; });
		if (not play_is_running_) break;

		if (auto channel = message.getChannel()) used_channels_.insert(channel);

		if (out_device_ != nullptr) out_device_->sendMessageNow(message);
	}

	if (play_is_running_) {
		play_is_running_ = false;
		setFinished();
	}
	else {
		allNotesOff();
	}
}

void sspMidiSendChannel::allNotesOff() const
{
	if (out_device_ != nullptr) {
		for(auto channel : used_channels_) {
			out_device_->sendMessageNow(juce::MidiMessage::allNotesOff(channel));
		}
	}
}

void sspMidiSendChannel::stop()
{
	{
		std::scoped_lock<std::mutex> lck{ play_lock_ };
		play_is_running_ = false;
		play_cv_.notify_one();
	}
}
