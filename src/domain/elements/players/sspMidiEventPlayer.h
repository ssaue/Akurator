/*
  ==============================================================================

    sspMidiEventPlayer.h
	Created: 14 Nov 2023
	Author:  sigurds

  ==============================================================================
*/

#pragma once

#include "domain/core/sspPlayer.h"
#include "domain/core/sspSharedVector.h"

#include <memory>
#include <vector>
#include <boost/serialization/weak_ptr.hpp>

class sspMidiEventPlayer : public sspPlayer
{
	std::weak_ptr<sspString> file_path_;

	friend class boost::serialization::access;
	template <typename Archive>
	void serialize(Archive & ar, const unsigned int /*version*/) {
		ar & BOOST_SERIALIZATION_BASE_OBJECT_NVP(sspPlayer);
		ar & BOOST_SERIALIZATION_NVP(file_path_);
	}

public:
	sspMidiEventPlayer();
	sspMidiEventPlayer(const sspMidiEventPlayer& obj) = delete;
	sspMidiEventPlayer& operator= (const sspMidiEventPlayer& obj) = delete;
	virtual ~sspMidiEventPlayer() {}

	virtual bool start(std::weak_ptr<sspSendChannel> channel, std::weak_ptr<sspFinishedResponder> responder) override;
	virtual void stop() override {}

	virtual bool isPlaying() const override {return false;}
	virtual bool verify(int& nErrors, int& nWarnings) const override;

	// Accessors
	void setFilepath(std::weak_ptr<sspString> file) { file_path_ = std::move(file); }
	std::weak_ptr<sspString> getFilepath() const { return file_path_; }

private:
	std::vector<sspSendChannel::ArgumentVector> readEvents(const std::string& file_path) const;
	virtual bool update() override { return false; }
};
