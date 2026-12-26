#pragma once

#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hknpShape;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hknpCharacterRigidBodyCinfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterRigidBodyCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterRigidBodyCinfo };

		// members
		std::uint32_t collisionFilterInfo;       // 10
		hknpShape*    shape;                     // 18
		void*         world;                     // 20
		hkVector4f    position;                  // 30
		hkQuaternionf orientation;               // 40
		float         mass;                      // 50 - default 100
		float         dynamicFriction;           // 54
		float         staticFriction;            // 58
		float         weldingTolerance;          // 5C - default 0.1
		std::uint32_t reservedBodyId;            // 60
		std::uint8_t  additionMode;              // 64 - default 2
		std::uint8_t  additionFlags;             // 65
		hkVector4f    up;                        // 70
		float         maxSlope;                  // 80 - default 1.0471976
		float         maxForce;                  // 84 - default 1000
		float         maxSpeedForSimplexSolver;  // 88 - default 10
		float         supportDistance;           // 8C - default 0.1
		float         hardSupportDistance;       // 90
	};
	static_assert(sizeof(hknpCharacterRigidBodyCinfo) == 0xA0);

	/**
	 * A hknpCharacterRigidBodyCinfo of the engine's. It adds no fields to hknpCharacterRigidBodyCinfo.
	 */
	struct __declspec(novtable) bhkCharacterRigidBodyCinfo :
		public hknpCharacterRigidBodyCinfo  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkCharacterRigidBodyCinfo };
		static constexpr auto VTABLE{ VTABLE::bhkCharacterRigidBodyCinfo };
	};
	static_assert(sizeof(bhkCharacterRigidBodyCinfo) == 0xA0);
}
