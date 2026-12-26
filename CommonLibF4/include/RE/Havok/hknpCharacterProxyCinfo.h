#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hknpShape;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hknpCharacterProxyCinfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterProxyCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterProxyCinfo };

		// members
		hkVector4f    position;                       // 10
		hkQuaternionf orientation;                    // 20
		hkVector4f    velocity;                       // 30
		float         dynamicFriction;                // 40 - default 1
		float         staticFriction;                 // 44
		float         keepContactTolerance;           // 48 - default 0.1
		hkVector4f    up;                             // 50
		hknpShape*    shape;                          // 60
		std::uint64_t userData;                       // 68
		void*         world;                          // 70
		std::uint32_t collisionFilterInfo;            // 78
		float         keepDistance;                   // 7C - default 0.05
		float         contactAngleSensitivity;        // 80 - default 10
		std::uint32_t userPlanes;                     // 84 - default 4
		float         maxCharacterSpeedForSolver;     // 88 - default 10
		float         characterStrength;              // 8C - default 7.9e+28
		float         characterMass;                  // 90
		float         maxSlope;                       // 94 - default 1.5707964
		float         penetrationRecoverySpeed;       // 98 - default 1
		std::int32_t  maxCastIterations;              // 9C - default 10
		hkBool        refreshManifoldInCheckSupport;  // A0
		hkBool        presenceInWorld;                // A1
	};
	static_assert(sizeof(hknpCharacterProxyCinfo) == 0xB0);
}
