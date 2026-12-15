/*
  ==============================================================================

    Realfag.h
    Created: 14 Dec 2026 12:48:32pm
    Author:  Admin

  ==============================================================================
*/

#pragma once

class sspDomainData;

// Utility class for building all Realfag content

struct Realfag {
	static void buildContent(sspDomainData* domain);

private:
	static void buildBasicContent(sspDomainData* domain);
	static void buildInputContent(sspDomainData* domain);
	static void buildUserInputContent(sspDomainData* domain);
	static void buildTimelineHierarchy(sspDomainData* domain);

	static void buildBlueLayer(sspDomainData* domain);
	static void buildYellowLayer(sspDomainData* domain);
	static void buildRedLayer(sspDomainData* domain);
	static void buildNeonLayer(sspDomainData* domain);

	static void buildStartList(sspDomainData* domain);
	static void buildTriggerList(sspDomainData* domain);
	static void buildUserOutput(sspDomainData* domain);
};
