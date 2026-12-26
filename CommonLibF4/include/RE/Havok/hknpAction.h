#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkContactPoint.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hkpVehicleFrictionStatus.h"

namespace RE
{
	class hknpTyremarksInfo;
	class hknpVehicleAerodynamics;
	class hknpVehicleBrake;
	class hknpVehicleData;
	class hknpVehicleDriverInput;
	class hknpVehicleDriverInputStatus;
	class hknpVehicleEngine;
	class hknpVehicleSteering;
	class hknpVehicleSuspension;
	class hknpVehicleTransmission;
	class hknpVehicleVelocityDamper;
	class hknpVehicleWheelCollide;
	class hknpWorld;

	/**
	 * Something hknpActionManager runs on its bodies every physics step.
	 */
	class __declspec(novtable) hknpAction :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpAction };
		static constexpr auto VTABLE{ VTABLE::hknpAction };

		enum class Result : std::int32_t
		{
			kOk = 0,
			kRemove = 1
		};

		// add
		virtual void         GetBodies(const hknpBodyId*& a_bodies, std::int32_t& a_numBodies) const = 0;  // 04
		virtual void         Unk_05(std::uint32_t);                                                        // 05 - does nothing here
		virtual std::int32_t ApplyAction(hknpWorld* a_world, float a_deltaTime) = 0;                       // 06
		virtual void         Unk_07();                                                                     // 07 - does nothing here
		virtual void         Unk_08();                                                                     // 08 - does nothing here
		virtual void         Unk_09();                                                                     // 09 - does nothing here

		// members
		std::uint64_t unk10;  // 10 - 0 from the constructor
	};
	static_assert(sizeof(hknpAction) == 0x18);

	/**
	 * An action on a list of bodies.
	 */
	class __declspec(novtable) hknpArrayAction :
		public hknpAction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpArrayAction };
		static constexpr auto VTABLE{ VTABLE::hknpArrayAction };

		// override (hknpAction)
		void GetBodies(const hknpBodyId*& a_bodies, std::int32_t& a_numBodies) const override;  // 04 - bodies' data and size
		void Unk_05(std::uint32_t a_bodyId) override;                                           // 05 - marks that body's entries invalid

		// members
		hkArray<hknpBodyId> bodies;  // 18
	};
	static_assert(sizeof(hknpArrayAction) == 0x28);

	/**
	 * An action on one body; the game's hknpBSMouseSpringAction derives from it.
	 */
	class __declspec(novtable) hknpUnaryAction :
		public hknpAction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpUnaryAction };
		static constexpr auto VTABLE{ VTABLE::hknpUnaryAction };

		// override (hknpAction)
		void GetBodies(const hknpBodyId*& a_bodies, std::int32_t& a_numBodies) const override;  // 04 - its one body
		void Unk_05(std::uint32_t a_bodyId) override;                                           // 05 - makes the body invalid when it is a_bodyId

		// members
		hknpBodyId bodyId;  // 18
	};
	static_assert(sizeof(hknpUnaryAction) == 0x20);

	/**
	 * Eases constrained bodies apart; the game's hknpSafeEaseConstraintsAction (0x58) derives from it.
	 */
	class __declspec(novtable) hknpEaseConstraintsAction :
		public hknpArrayAction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpEaseConstraintsAction };
		static constexpr auto VTABLE{ VTABLE::hknpEaseConstraintsAction };

		// override (hknpAction)
		std::int32_t ApplyAction(hknpWorld* a_world, float a_deltaTime) override;  // 06 - 1 when fewer than two bodies are left, else 0

		// members
		float                  unk28;  // 28 - -1.0 from the constructor
		std::uint32_t          unk2C;  // 2C
		hkArray<std::uint32_t> unk30;  // 30 - sized to the constructor's count; element type unproven
		hkArray<std::uint32_t> unk40;  // 40 - element type unproven
	};
	static_assert(sizeof(hknpEaseConstraintsAction) == 0x50);

	/**
	 * A hknpEaseConstraintsAction of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpSafeEaseConstraintsAction :
		public hknpEaseConstraintsAction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSafeEaseConstraintsAction };
		static constexpr auto VTABLE{ VTABLE::hknpSafeEaseConstraintsAction };

		// members
		std::uint8_t unk50[0x8];  // 50
	};
	static_assert(sizeof(hknpSafeEaseConstraintsAction) == 0x58);

	/**
	 * A hknpUnaryAction of the engine's.
	 */
	class __declspec(novtable) hknpVehicleInstance :
		public hknpUnaryAction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpVehicleInstance };
		static constexpr auto VTABLE{ VTABLE::hknpVehicleInstance };

		struct WheelInfo
		{
		public:
			// members
			hkContactPoint contactPoint;                     // 00
			float          contactFriction;                  // 20
			std::uint32_t  contactBodyId;                    // 24
			std::uint32_t  contactShapeKey;                  // 28
			hkVector4f     hardPointWs;                      // 30
			hkVector4f     rayEndPointWs;                    // 40
			float          currentSuspensionLength;          // 50
			hkVector4f     suspensionDirectionWs;            // 60
			hkVector4f     spinAxisChassisSpace;             // 70
			hkVector4f     spinAxisWs;                       // 80
			hkQuaternionf  steeringOrientationChassisSpace;  // 90
			float          spinVelocity;                     // A0
			float          noSlipIdealSpinVelocity;          // A4
			float          spinAngle;                        // A8
			float          skidEnergyDensity;                // AC
			float          sideForce;                        // B0
			float          forwardSlipVelocity;              // B4
			float          sideSlipVelocity;                 // B8
		};
		static_assert(sizeof(WheelInfo) == 0xC0);

		// add
		virtual void  Init();                            // 0A - PDB: hknpVehicleInstance::init(void)
		virtual void  CalcCurrentPositionAndRotation();  // 0B - PDB: hknpVehicleInstance::calcCurrentPositionAndRotation(hkTransformf&,hknpVehicleSuspension*,int,hkVector4f&,hkQuaternionf&)
		virtual void  Unk_0C();                          // 0C
		virtual float CalcKMPH();                        // 0D
		virtual float CalcMPH();                         // 0E
		virtual void  Unk_0F();                          // 0F

		// members
		void*                                  world;                                 // 20
		hkRefPtr<hknpVehicleData>              data;                                  // 28
		hkRefPtr<hknpVehicleDriverInput>       driverInput;                           // 30
		hkRefPtr<hknpVehicleSteering>          steering;                              // 38
		hkRefPtr<hknpVehicleEngine>            engine;                                // 40
		hkRefPtr<hknpVehicleTransmission>      transmission;                          // 48
		hkRefPtr<hknpVehicleBrake>             brake;                                 // 50
		hkRefPtr<hknpVehicleSuspension>        suspension;                            // 58
		hkRefPtr<hknpVehicleAerodynamics>      aerodynamics;                          // 60
		hkRefPtr<hknpVehicleWheelCollide>      wheelCollide;                          // 68
		hkRefPtr<hknpTyremarksInfo>            tyreMarks;                             // 70
		hkRefPtr<hknpVehicleVelocityDamper>    velocityDamper;                        // 78
		hkArray<WheelInfo>                     wheelsInfo;                            // 80
		hkpVehicleFrictionStatus               frictionStatus;                        // 90
		hkRefPtr<hknpVehicleDriverInputStatus> deviceStatus;                          // D8
		hkArray<hkBool>                        isFixed;                               // E0
		float                                  wheelsTimeSinceMaxPedalInput;          // F0
		hkBool                                 tryingToReverse;                       // F4
		float                                  torque;                                // F8
		float                                  rpm;                                   // FC
		float                                  mainSteeringAngle;                     // 100
		float                                  mainSteeringAngleAssumingNoReduction;  // 104
		hkArray<float>                         wheelsSteeringAngle;                   // 108
		hkBool                                 isReversing;                           // 118
		std::int8_t                            currentGear;                           // 119
		hkBool                                 delayed;                               // 11A
		float                                  clutchDelayCountdown;                  // 11C
	};
	static_assert(sizeof(hknpVehicleInstance) == 0x120);

	namespace BGSMotorAction
	{
		/**
		 * A hknpUnaryAction of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Action :
			public hknpUnaryAction  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSMotorAction__Action };
			static constexpr auto VTABLE{ VTABLE::BGSMotorAction__Action };

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(Action) == 0x40);
	}
}
