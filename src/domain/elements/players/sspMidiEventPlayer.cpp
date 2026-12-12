/*
  ==============================================================================

    sspMidiEventPlayer.cpp
    Created: 14 Nov 2026
    Author:  sigurds

  ==============================================================================
*/

#include "sspMidiEventPlayer.h"
#include "access/sspLogging.h"

#include <fstream>
#include <sstream>
#include <utility>

sspMidiEventPlayer::sspMidiEventPlayer()
	: sspPlayer(), file_path_()
{
}

bool sspMidiEventPlayer::start(std::weak_ptr<sspSendChannel> channel, std::weak_ptr<sspFinishedResponder>)
{
	auto path_ptr = file_path_.lock();
	if (isPlaying() || channel.expired() || not path_ptr)
		return false;

	auto events = readEvents(path_ptr->getString());
	if (events.empty())
		return false;

	if (auto chan_ptr = channel.lock()) {
		for (const auto& event : events) {
			chan_ptr->sendMessage("midi", event);
		}
		chan_ptr->stop();
	}

	return false;	// The player is not playing after sending all events
}

bool sspMidiEventPlayer::verify(int & nErrors, int & ) const
{
	bool bReturn = true;

	auto file_path = file_path_.lock();
	if (!file_path) {
		SSP_LOG_WRAPPER_ERROR(nErrors, bReturn, "{}: No Midi event file path", getName());
	}
	else if (readEvents(file_path->getString()).empty()) {
		SSP_LOG_WRAPPER_ERROR(nErrors, bReturn, "{}: Invalid Midi event file", getName());
	}

	return bReturn;
}

std::vector<sspSendChannel::ArgumentVector> sspMidiEventPlayer::readEvents(const std::string& file_path) const
{
	std::vector<sspSendChannel::ArgumentVector> events;
	std::ifstream event_file(file_path);
	if (!event_file.is_open()) {
		SSP_LOG(err, "{}: Unable to open Midi event file '{}'", getName(), file_path);
		return {};
	}

	std::string line;
	std::size_t line_number = 0;
	while (std::getline(event_file, line)) {
		++line_number;
		std::istringstream line_stream(line);
		sspSendChannel::ArgumentVector event;
		int value = 0;
		bool values_in_range = true;
		while (line_stream >> value) {
			if (value > 255) {
				values_in_range = false;
				break;
			}
			event.emplace_back(value);
		}

		if (!values_in_range || (!line_stream.eof() && line_stream.fail()) || event.size() < 2 || event.size() > 3) {
			SSP_LOG(err, "{}: Invalid Midi event at line {} in '{}'", getName(), line_number, file_path);
			return {};
		}
		events.emplace_back(std::move(event));
	}

	if (event_file.bad()) {
		SSP_LOG(err, "{}: Error reading Midi event file '{}'", getName(), file_path);
		return {};
	}

	return events;
}
