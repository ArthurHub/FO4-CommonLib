#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkaAnnotationTrack
	{
	public:
		struct Annotation
		{
		public:
			// members
			float       time;  // 00
			hkStringPtr text;  // 08
		};
		static_assert(sizeof(Annotation) == 0x10);

		// members
		hkStringPtr         trackName;    // 00
		hkArray<Annotation> annotations;  // 08
	};
	static_assert(sizeof(hkaAnnotationTrack) == 0x18);
}
