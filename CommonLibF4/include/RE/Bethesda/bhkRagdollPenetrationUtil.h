#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Havok/hkRefPtr.h"

namespace RE
{
	class bhkRagdollSystem;
	class hkaNpRagdollPenetrationDetector;
	class hknpWorld;
	class hkVector4f;

	/**
	 * What Havok Animation's ragdoll penetration detector casts rays through.
	 */
	class __declspec(novtable) hkaNpRagdollRaycastInterface
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaNpRagdollRaycastInterface };
		static constexpr auto VTABLE{ VTABLE::hkaNpRagdollRaycastInterface };

		virtual ~hkaNpRagdollRaycastInterface();  // 00

		// add
		virtual bool CastRay(const hkVector4f& a_from, const hkVector4f& a_to, hkVector4f& a_hitPoint, hkVector4f& a_hitNormal);  // 01
	};
	static_assert(sizeof(hkaNpRagdollRaycastInterface) == 0x8);

	/**
	 * Finds where an actor's ragdoll passes through the world: MiddleHighProcessData::penetrationDetectUtil, which the engine
	 * makes for an actor's ragdoll. One update casts the rays of all its ragdolls.
	 */
	class __declspec(novtable) bhkRagdollPenetrationUtil :
		public hkaNpRagdollRaycastInterface,  // 00
		public BSIntrusiveRefCounted          // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkRagdollPenetrationUtil };
		static constexpr auto VTABLE{ VTABLE::bhkRagdollPenetrationUtil };

		/**
		 * One ragdoll that is looked at.
		 */
		struct ConstrainedSystem
		{
		public:
			// members
			std::uint64_t                    unk00;          // 00
			bhkRagdollSystem*                ragdollSystem;  // 08
			hkaNpRagdollPenetrationDetector* detector;       // 10
			std::uint64_t                    output[2];      // 18 - the detector's: the bones that went through something
			bool                             isPenetrating;  // 28 - in the last update
		};

		// members
		BSTArray<ConstrainedSystem*> systems;      // 10
		hknpWorld*                   world;        // 28 - while Update casts rays in it
		std::int64_t                 duration;     // 30 - how long it goes on, in the timer's ticks
		std::int64_t                 startTime;    // 38
		std::uint32_t                systemGroup;  // 40 - of the ragdoll: its rays pass through it
		std::uint32_t                pad44;        // 44
		bool                         unk48;        // 48
		std::uint8_t                 pad49[7];     // 49
	};
	static_assert(sizeof(bhkRagdollPenetrationUtil) == 0x50);
}
