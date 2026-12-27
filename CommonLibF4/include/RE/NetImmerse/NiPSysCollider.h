#pragma once

#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPlane.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class NiAVObject;
	class NiPSysColliderManager;
	class NiPSysSpawnModifier;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiPSysCollider :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysCollider };
		static constexpr auto VTABLE{ VTABLE::NiPSysCollider };

		// members
		float                     bounce;          // 10
		bool                      spawnOnCollide;  // 14
		bool                      dieOnCollide;    // 15
		NiPSysSpawnModifier*      spawnModifier;   // 18
		NiPoint3                  collisionPoint;  // 20
		float                     collisionTime;   // 2C
		NiPSysColliderManager*    manager;         // 30
		NiPointer<NiPSysCollider> next;            // 38
	};
	static_assert(sizeof(NiPSysCollider) == 0x40);

	/**
	 * A NiPSysCollider of the engine's.
	 */
	class __declspec(novtable) NiPSysPlanarCollider :
		public NiPSysCollider  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysPlanarCollider };
		static constexpr auto VTABLE{ VTABLE::NiPSysPlanarCollider };

		// members
		NiAVObject* colliderObject;         // 40
		float       width;                  // 48
		float       height;                 // 4C
		NiPoint3    xAxis;                  // 50
		NiPoint3    yAxis;                  // 5C
		float       halfSqScaledWidth;      // 68
		float       halfSqScaledHeight;     // 6C
		NiPlane     plane;                  // 70 - in the particle system's space, like position and rotation
		NiPoint3    position;               // 80
		NiMatrix3   rotation;               // 90
		NiTransform lastColliderTransform;  // C0
		NiTransform lastPSysTransform;      // 100
	};
	static_assert(sizeof(NiPSysPlanarCollider) == 0x140);

	/**
	 * A NiPSysCollider of the engine's.
	 */
	class __declspec(novtable) NiPSysSphericalCollider :
		public NiPSysCollider  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysSphericalCollider };
		static constexpr auto VTABLE{ VTABLE::NiPSysSphericalCollider };

		// members
		NiAVObject* colliderObject;         // 40
		float       radius;                 // 48
		float       scaledRadius;           // 4C
		float       radiusSqr;              // 50 - of scaledRadius
		NiPoint3    position;               // 54 - in the particle system's space
		NiTransform lastColliderTransform;  // 60
		NiTransform lastPSysTransform;      // A0
	};
	static_assert(sizeof(NiPSysSphericalCollider) == 0xE0);
}
