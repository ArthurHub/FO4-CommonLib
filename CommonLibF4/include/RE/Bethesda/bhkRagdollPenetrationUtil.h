#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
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
	 * makes for an actor's ragdoll. Its members aren't mapped.
	 */
	class __declspec(novtable) bhkRagdollPenetrationUtil :
		public hkaNpRagdollRaycastInterface,  // 00
		public BSIntrusiveRefCounted          // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkRagdollPenetrationUtil };
		static constexpr auto VTABLE{ VTABLE::bhkRagdollPenetrationUtil };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(bhkRagdollPenetrationUtil) == 0x50);
}
