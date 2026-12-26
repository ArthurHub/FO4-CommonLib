#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hknpShape;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpVehicleWheelCollide :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleWheelCollide };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleWheelCollide };

		enum class WheelCollideType : std::uint8_t
		{
			kInvalidWheelCollide = 0,
			kRayCastWheelCollide = 1,
			kLinearCastWheelCollide = 2,
			kUserWheelCollide1 = 3,
			kUserWheelCollide2 = 4,
			kUserWheelCollide3 = 5,
			kUserWheelCollide4 = 6,
			kUserWheelCollide5 = 7
		};

		// add
		virtual void Init();                            // 04 - PDB: hknpVehicleLinearCastWheelCollide::init(hknpVehicleInstance*)
		virtual void Unk_05();                          // 05
		virtual void UpdateBeforeCollisionDetection();  // 06 - PDB: hknpVehicleLinearCastWheelCollide::updateBeforeCollisionDetection(hknpVehicleInstance*)
		virtual void Unk_07();                          // 07
		virtual void Unk_08();                          // 08
		virtual void Unk_09();                          // 09
		virtual void Unk_0A();                          // 0A

		// members
		hkBool                                 alreadyUsed;               // 10
		hkEnum<WheelCollideType, std::uint8_t> type;                      // 11
		std::uint32_t                          wheelCollisionFilterInfo;  // 14
	};
	static_assert(sizeof(hknpVehicleWheelCollide) == 0x18);

	/**
	 * A hknpVehicleWheelCollide of the engine's.
	 */
	class __declspec(novtable) hknpVehicleLinearCastWheelCollide :
		public hknpVehicleWheelCollide  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleLinearCastWheelCollide };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleLinearCastWheelCollide };

		struct WheelState
		{
		public:
			// members
			hkAabb       aabb;       // 00
			hknpShape*   shape;      // 20
			hkTransformf transform;  // 30
			hkVector4f   to;         // 70
		};
		static_assert(sizeof(WheelState) == 0x80);

		// add
		virtual void CastSingleWheel();                   // 0B - PDB: hknpVehicleLinearCastWheelCollide::castSingleWheel(hknpVehicleInstance*,uchar,hknpWorld*,hknpCollisionResult&)
		virtual void GetCollisionOutputFromCastResult();  // 0C - PDB: hknpVehicleLinearCastWheelCollide::getCollisionOutputFromCastResult(hknpVehicleInstance*,uchar,hknpCollisionResult&,hknpWorld*,hknpVehicleWheelCollide::CollisionDetectionWheelOutput&)
		virtual void Unk_0D();                            // 0D

		// members
		hkArray<WheelState> wheelStates;          // 18
		float               maxExtraPenetration;  // 28
		float               startPointTolerance;  // 2C
		std::uint32_t       chassisBody;          // 30
	};
	static_assert(sizeof(hknpVehicleLinearCastWheelCollide) == 0x38);

	/**
	 * A hknpVehicleWheelCollide of the engine's. It adds no fields to hknpVehicleWheelCollide.
	 */
	class __declspec(novtable) hknpVehicleRayCastWheelCollide :
		public hknpVehicleWheelCollide  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleRayCastWheelCollide };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleRayCastWheelCollide };

		// add
		virtual void Unk_0B();                            // 0B
		virtual void CastSingleWheel();                   // 0C - PDB: hknpVehicleRayCastWheelCollide::castSingleWheel(hknpVehicleInstance::WheelInfo&,hknpWorld*,hknpCollisionQueryCollector*)
		virtual void GetCollisionOutputFromCastResult();  // 0D - PDB: hknpVehicleRayCastWheelCollide::getCollisionOutputFromCastResult(hknpVehicleInstance*,uchar,hknpClosestHitCollector&,hknpVehicleWheelCollide::CollisionDetectionWheelOutput&,hknpWorld*)
		virtual void Unk_0E();                            // 0E
	};
	static_assert(sizeof(hknpVehicleRayCastWheelCollide) == 0x18);
}
