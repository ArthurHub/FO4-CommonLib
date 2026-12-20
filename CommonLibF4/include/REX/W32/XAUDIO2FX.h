#pragma once

#include "REX/W32/BASE.h"

namespace REX::W32
{
	struct XAUDIO2FX_REVERB_I3DL2_PARAMETERS
	{
		float        wetDryMix;
		std::int32_t room;
		std::int32_t roomHF;
		float        roomRolloffFactor;
		float        decayTime;
		float        decayHFRatio;
		std::int32_t reflections;
		float        reflectionsDelay;
		std::int32_t reverb;
		float        reverbDelay;
		float        diffusion;
		float        density;
		float        hfReference;
	};
	static_assert(sizeof(XAUDIO2FX_REVERB_I3DL2_PARAMETERS) == 0x34);
}
