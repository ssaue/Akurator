/*
  ==============================================================================

    sspRandomValue.h
    Created: 7 Jan 2019 3:34:27pm
    Author:  sigurds

  ==============================================================================
*/

#pragma once

#include "domain/core/sspDomainPrimitives.h"
#include <boost/serialization/shared_ptr.hpp>

class sspRandomValue : public sspValue
{
	std::shared_ptr<sspValue> low_;
	std::shared_ptr<sspValue> high_;
	bool random_int_;		// If true, then return random integer value between low and high, otherwise return random double value
	
	friend class boost::serialization::access;
	template <typename Archive>
	void serialize(Archive & ar, const unsigned int /*version*/) {
		ar & BOOST_SERIALIZATION_BASE_OBJECT_NVP(sspValue);
		ar & BOOST_SERIALIZATION_NVP(low_);
		ar & BOOST_SERIALIZATION_NVP(high_);
		ar & BOOST_SERIALIZATION_NVP(random_int_);
	}

public:
	sspRandomValue();
	sspRandomValue(const sspRandomValue& val) = delete;
	sspRandomValue& operator= (const sspRandomValue& val) = delete;
	virtual ~sspRandomValue() {}

	// Virtual methods
	virtual double getValue() const override;
	virtual bool verify(int& nErrors, int& nWarnings) const override;

	// Accessors
	void setLow(std::shared_ptr<sspValue> value) { low_ = std::move(value); }
	void setHigh(std::shared_ptr<sspValue> value) { high_ = std::move(value); }
	void setRandomInt(bool random_int) { random_int_ = random_int; }

	std::shared_ptr<sspValue> getLow() const { return low_; }
	std::shared_ptr<sspValue> getHigh() const { return high_; }
	bool getRandomInt() const { return random_int_; }
};

