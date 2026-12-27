#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Havok/hkbnpPhysicsInterface.h"

namespace RE
{
	class bhkWorld;

	/**
	 * The ray casts of an animation graph that runs apart from the world: it answers with what was found for the reference
	 * before.
	 */
	class __declspec(novtable) CachedRaycastData :
		public hkbSpatialQueryInterface  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CachedRaycastData };
		static constexpr auto VTABLE{ VTABLE::CachedRaycastData };

		// override (hkbSpatialQueryInterface)
		~CachedRaycastData() override;                                                                                                                      // 00
		hkBool CastRay(hkVector4f& a_from, hkVector4f& a_to, std::uint32_t a_filterInfo, float& a_hitFraction, hkVector4f& a_normal) override;              // 01
		hkBool CastRay(hkVector4f& a_from, hkVector4f& a_to, float& a_hitFraction, hkVector4f& a_normal) override;                                          // 02
		void   GetBodiesInSphere(const hkVector4f& a_center, float a_radius, std::uint32_t a_filterInfo, hkArray<hkReferencedObject*>& a_bodies) override;  // 03
		void   Lock() override;                                                                                                                             // 04
		void   Unlock() override;                                                                                                                           // 05

		// members
		ObjectRefHandle reference;         // 08 - whose graph asks
		bhkWorld*       world;             // 10
		std::uint32_t   collisionGroup;    // 18
		bool            useWorldRaycast;   // 1C - true when it is made
		bool            free;              // 1D - no graph has it now
		bool            graphSynced;       // 1E
		bool            graphCastResults;  // 1F
		bool            graphFootIK;       // 20
	};
	static_assert(sizeof(CachedRaycastData) == 0x28);
}
