#pragma once

#include "REX/W32/BASE.h"

namespace REX::W32
{
	using X3DAUDIO_HANDLE = std::uint8_t[20];

	struct X3DAUDIO_VECTOR
	{
		float x;
		float y;
		float z;
	};
	static_assert(sizeof(X3DAUDIO_VECTOR) == 0xC);

	struct X3DAUDIO_CONE
	{
		float innerAngle;
		float outerAngle;
		float innerVolume;
		float outerVolume;
		float innerLPF;
		float outerLPF;
		float innerReverb;
		float outerReverb;
	};
	static_assert(sizeof(X3DAUDIO_CONE) == 0x20);

	struct X3DAUDIO_LISTENER
	{
		X3DAUDIO_VECTOR orientFront;
		X3DAUDIO_VECTOR orientTop;
		X3DAUDIO_VECTOR position;
		X3DAUDIO_VECTOR velocity;
		X3DAUDIO_CONE*  cone;
	};
	static_assert(sizeof(X3DAUDIO_LISTENER) == 0x38);
}
