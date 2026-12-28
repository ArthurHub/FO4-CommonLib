#pragma once

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkLocalArray.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	class TESObjectCELL;

	class hknpBSWorld;

	/**
	 * A NiRefObject of the engine's.
	 */
	class __declspec(novtable) LoadedAreaBound :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadedAreaBound };
		static constexpr auto VTABLE{ VTABLE::LoadedAreaBound };

		/**
		 * Puts a body that has fallen out of the loaded area back: an actor to a place it may stand on, another body
		 * with those it is joined to, which are added to a_warped.
		 */
		[[nodiscard]] bool WarpPhysicsBody(const hknpBSWorld& a_world, hknpBodyId a_body, hkLocalArray<hknpBodyId>& a_warped)
		{
			using func_t = decltype(&LoadedAreaBound::WarpPhysicsBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(560771, 2208667) };  // VR: checked
			return func(this, a_world, a_body, a_warped);
		}

		// members
		hkAabb         bounds;           // 10 - of the loaded cells, in Havok's units
		TESObjectCELL* cell;             // 30 - it was made for
		hknpBSWorld*   world;            // 38
		bool           recomputeBounds;  // 40
	};
	static_assert(sizeof(LoadedAreaBound) == 0x50);
}
