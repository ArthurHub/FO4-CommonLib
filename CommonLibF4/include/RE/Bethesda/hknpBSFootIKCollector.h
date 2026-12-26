#pragma once

#include "RE/Havok/hknpClosestHitCollector.h"

namespace RE
{
	class bhkWorld;

	/**
	 * The closest hit that isn't a trigger volume: the collector of the engine's foot IK. Set as bhkPickData::collector it
	 * lets a pick go through triggers, which a plain one stops at. Made on the stack; it doesn't hold the world.
	 */
	class __declspec(novtable) hknpBSFootIKCollector :
		public hknpClosestHitCollector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::__hknpBSFootIKCollector };
		static constexpr auto VTABLE{ VTABLE::__hknpBSFootIKCollector };

		explicit hknpBSFootIKCollector(bhkWorld& a_world) :
			world(std::addressof(a_world))
		{
			stl::emplace_vtable(this);
		}

		// override (hknpClosestHitCollector)
		void AddHit(const hknpCollisionResult& a_hit) override;  // 02 - leaves out a hit on a body with hknpCollisionFlagsEnum::kRaiseTriggerEvents

		// members
		bhkWorld* world;  // 90 - looks up the body that was hit
	};
	static_assert(sizeof(hknpBSFootIKCollector) == 0xA0);
	static_assert(offsetof(hknpBSFootIKCollector, world) == 0x90);
}
