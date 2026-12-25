#pragma once

#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class TESForm;

	/**
	 * A place in the world: a point and the space it is in, the interior cell or the worldspace. Two places in different
	 * spaces have no distance.
	 */
	class BGSWorldLocation
	{
	public:
		/**
		 * The squared distance in game units; the largest float when the spaces differ.
		 */
		[[nodiscard]] float GetDistanceSquared(const BGSWorldLocation& a_other) const
		{
			using func_t = decltype(&BGSWorldLocation::GetDistanceSquared);
			static REL::Relocation<func_t> func{ REL::RelocationID(56882, 2199849) };  // VR: checked
			return func(this, a_other);
		}

		// members
		NiPoint3 point;             // 00
		TESForm* space{ nullptr };  // 10 - TESObjectCELL or TESWorldSpace
	};
	static_assert(sizeof(BGSWorldLocation) == 0x18);
}
