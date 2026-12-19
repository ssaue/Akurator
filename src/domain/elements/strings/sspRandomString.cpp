/*
  ==============================================================================

    sspRandomString.cpp
    Created: 14 Jan 2019 2:20:50pm
    Author:  sigurds

  ==============================================================================
*/

#include "sspRandomString.h"
#include "access/sspLogging.h"

#include <random>

namespace {
	// Establish a random-number engine
	std::random_device rd;
	std::mt19937 random_generator(rd());
}

sspRandomString::sspRandomString()
	: sspString(), strings_(), weights_(), const_weights_()
{
}

std::string sspRandomString::getString() const
{
	double accum_sum = 0.0;
	std::vector<double> accum_weight;

	auto cwi = const_weights_.cbegin();
	for (auto wi = weights_.cbegin(); wi != weights_.cend() && cwi != const_weights_.cend(); ++wi, ++cwi) {
		auto ptr = wi->lock();
		accum_sum += *cwi + (ptr ? ptr->getValue() : 0.0);
		accum_weight.push_back(accum_sum);
	}

	std::uniform_real_distribution<double> dist(0.0, accum_weight.back());
	auto picked = dist(random_generator);

	auto str = strings_.cbegin();
	for (auto awi = accum_weight.cbegin(); awi != accum_weight.cend() && str != strings_.cend(); ++awi, ++str) {
		if (picked <= *awi) {
			break;
		}
	}
	auto ptr = str != strings_.cend() ? str->lock() : strings_.back().lock();
	return ptr ? ptr->getString() : std::string();
}

bool sspRandomString::verify(int & nErrors, int & nWarnings) const
{
	bool bReturn = true;

	if (strings_.empty()) {
		SSP_LOG_WRAPPER_ERROR(nErrors, bReturn, "{}: No strings", getName());
	}
	else if (strings_.size() == 1) {
		SSP_LOG_WRAPPER_WARNING(nWarnings, bReturn, "{}: Only one string", getName());
	}
	for (auto&& str : strings_) {
		auto ptr = str.lock();
		if (!ptr) {
			SSP_LOG_WRAPPER_ERROR(nErrors, bReturn, "{}: Invalid strings", getName());
		}
		else if (ptr.get() == this) {
			SSP_LOG_WRAPPER_ERROR(nErrors, bReturn, "{}: String self reference", getName());
		}
	}
	if (strings_.size() != weights_.size() || strings_.size() != const_weights_.size()) {
		SSP_LOG_WRAPPER_ERROR(nErrors, bReturn, "{}: Mismatch in number of strings and weights", getName());
	}

	return bReturn;
}
