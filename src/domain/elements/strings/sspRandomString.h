/*
  ==============================================================================

    sspRandomString.h
    Created: 14 Dec 2026 2:20:50pm
    Author:  sigurds

  ==============================================================================
*/

#pragma once

#include "domain/core/sspDomainPrimitives.h"
#include "domain/core/sspSharedVector.h"

class sspRandomString : public sspString
{
	sspWeakVector<sspString> strings_;
	sspWeakVector<sspValue> weights_;
	std::vector<double> const_weights_;

	friend class boost::serialization::access;
	template <typename Archive>
	void serialize(Archive & ar, const unsigned int /*version*/) {
		ar & BOOST_SERIALIZATION_BASE_OBJECT_NVP(sspString);
		ar & BOOST_SERIALIZATION_NVP(strings_);
		ar & BOOST_SERIALIZATION_NVP(weights_);
		ar & BOOST_SERIALIZATION_NVP(const_weights_);
	}

public:
	sspRandomString();
	sspRandomString(const sspRandomString& cond) = delete;
	sspRandomString& operator= (const sspRandomString& cond) = delete;
	virtual ~sspRandomString() {}

	// Virtual methods
	virtual std::string getString() const override;
	virtual bool verify(int& /*nErrors*/, int& /*nWarnings*/) const override;

	// Accessors
	void setStrings(const sspWeakVector<sspString>& strings) { strings_ = strings; }
	void setWeights(const sspWeakVector<sspValue>& values) { weights_ = values; }
	void setConstantWeights(const std::vector<double>& nums) { const_weights_ = nums; }

	const sspWeakVector<sspString>& getStrings() const { return strings_; }
	const sspWeakVector<sspValue>& getWeights() const { return weights_; }
	const std::vector<double>& getConstantWeights() const { return const_weights_; }
};

