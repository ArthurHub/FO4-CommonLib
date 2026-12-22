#pragma once

#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class NiBound
	{
	public:
		/**
		 * Grows this bound to the smallest sphere that holds both it and a_other.
		 */
		void Merge(const NiBound* a_other)
		{
			using func_t = decltype(&NiBound::Merge);
			static REL::Relocation<func_t> func{ REL::RelocationID(1237568, 2270817) };  // VR: tested
			return func(this, a_other);
		}

		// members
		NiPoint3 center;  // 00
		union
		{
			float        fRadius;
			std::int32_t iRadius{ 0 };
		};  // 0C
	};
	static_assert(sizeof(NiBound) == 0x10);
}
