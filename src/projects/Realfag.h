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

	static void buildHallDraape(sspDomainData* domain);
	static void buildHallKepler(sspDomainData* domain);
	static void buildHallKaskade(sspDomainData* domain);
	static void buildHallKonkret(sspDomainData* domain);
	static void buildTunnelKaskade(sspDomainData* domain);
	static void buildTunnelKonkret(sspDomainData* domain);

	static void buildStartList(sspDomainData* domain);
	static void buildUserOutput(sspDomainData* domain);
};
