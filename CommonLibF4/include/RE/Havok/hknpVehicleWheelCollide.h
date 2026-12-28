#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hknpConvexShape;

	class hknpShape;
	class hknpVehicleInstance;
	class hknpWorld;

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

		/**
		 * Where a wheel touches: an element of CollideWheels' a_wheelOutputs.
		 */
		struct CollisionDetectionWheelOutput
		{
		public:
			// members
			hkVector4f    contactPosition;          // 00
			hkVector4f    contactNormal;            // 10
			float         contactFriction;          // 20
			std::uint32_t contactBodyID;            // 24 - 0x7FFFFFFF for none
			std::uint32_t contactShapeKey;          // 28
			float         currentSuspensionLength;  // 2C
			float         suspensionClosingSpeed;   // 30
			float         suspensionScalingFactor;  // 34 - 1 for a wheel in the air
		};
		static_assert(sizeof(CollisionDetectionWheelOutput) == 0x40);

		// add
		virtual void Init();                                                                                                                               // 04 - PDB: hknpVehicleLinearCastWheelCollide::init(hknpVehicleInstance*)
		virtual void CollideWheels(float a_deltaTime, const hknpVehicleInstance* a_vehicle, CollisionDetectionWheelOutput* a_wheelOutputs, void* a_unk4);  // 05 - a_unk4 goes on to the cast of each wheel
		virtual void UpdateBeforeCollisionDetection();                                                                                                     // 06 - PDB: hknpVehicleLinearCastWheelCollide::updateBeforeCollisionDetection(hknpVehicleInstance*)
		virtual void AddToWorld(hknpWorld* a_world);                                                                                                       // 07
		virtual void RemoveFromWorld();                                                                                                                    // 08
		virtual void SetCollisionFilterInfo(std::uint32_t a_filterInfo);                                                                                   // 09
		virtual void WheelCollideCallback(const hknpVehicleInstance* a_vehicle, std::uint8_t a_wheel, CollisionDetectionWheelOutput& a_wheelOutput);       // 0A - for a mod's own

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
		virtual void CastSingleWheel();                                                                                                                             // 0B - PDB: hknpVehicleLinearCastWheelCollide::castSingleWheel(hknpVehicleInstance*,uchar,hknpWorld*,hknpCollisionResult&)
		virtual void GetCollisionOutputFromCastResult();                                                                                                            // 0C - PDB: hknpVehicleLinearCastWheelCollide::getCollisionOutputFromCastResult(hknpVehicleInstance*,uchar,hknpCollisionResult&,hknpWorld*,hknpVehicleWheelCollide::CollisionDetectionWheelOutput&)
		virtual void GetCollisionOutputWithoutHit(const hknpVehicleInstance* a_vehicle, std::uint8_t a_wheel, CollisionDetectionWheelOutput& a_wheelOutput) const;  // 0D

		/**
		 * A cylinder of 32 sides for a wheel, in the physics world's units. The object itself isn't read.
		 */
		[[nodiscard]] hknpConvexShape* createWheelShape(float a_width, float a_radius)
		{
			using func_t = decltype(&hknpVehicleLinearCastWheelCollide::createWheelShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(513342, 2282275) };  // VR: tested
			return func(this, a_width, a_radius);
		}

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
		virtual void CalcWheelsAABB(const hknpVehicleInstance* a_vehicle, hkAabb& a_aabbOut) const;                                                                 // 0B
		virtual void CastSingleWheel();                                                                                                                             // 0C - PDB: hknpVehicleRayCastWheelCollide::castSingleWheel(hknpVehicleInstance::WheelInfo&,hknpWorld*,hknpCollisionQueryCollector*)
		virtual void GetCollisionOutputFromCastResult();                                                                                                            // 0D - PDB: hknpVehicleRayCastWheelCollide::getCollisionOutputFromCastResult(hknpVehicleInstance*,uchar,hknpClosestHitCollector&,hknpVehicleWheelCollide::CollisionDetectionWheelOutput&,hknpWorld*)
		virtual void GetCollisionOutputWithoutHit(const hknpVehicleInstance* a_vehicle, std::uint8_t a_wheel, CollisionDetectionWheelOutput& a_wheelOutput) const;  // 0E
	};
	static_assert(sizeof(hknpVehicleRayCastWheelCollide) == 0x18);
}
