#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkpConstraintAtom;

	class hkpConstraintData;
	class hkpConstraintMotor;

	struct hkpConstraintAtom
	{
	public:
		enum class AtomType : std::uint16_t
		{
			kTypeInvalid = 0,
			kTypeBridge = 1,
			kTypeSetLocalTransforms = 2,
			kTypeSetLocalTranslations = 3,
			kTypeSetLocalRotations = 4,
			kTypeBallSocket = 5,
			kTypeStiffSpring = 6,
			kTypeLin = 7,
			kTypeLinSoft = 8,
			kTypeLinLimit = 9,
			kTypeLinFriction = 10,
			kTypeLinMotor = 11,
			kType2DAng = 12,
			kTypeAng = 13,
			kTypeAngLimit = 14,
			kTypeTwistLimit = 15,
			kTypeConeLimit = 16,
			kTypeAngFriction = 17,
			kTypeAngMotor = 18,
			kTypeRagdollMotor = 19,
			kTypePulley = 20,
			kTypeRackAndPinion = 21,
			kTypeCogWheel = 22,
			kTypeSetupStabilization = 23,
			kType3DAng = 24,
			kTypeDeformable3DLin = 25,
			kTypeDeformable3DAng = 26,
			kTypeOverwritePivot = 27,
			kTypeWheelFriction = 28,
			kTypeContact = 29,
			kFirstModifierType = 30,
			kTypeModifierSoftContact = 30,
			kTypeModifierMassChanger = 31,
			kTypeModifierViscousSurface = 32,
			kTypeModifierMovingSurface = 33,
			kTypeModifierIgnoreConstraint = 34,
			kTypeModifierCenterOfMassChanger = 35,
			kLastModifierType = 35,
			kTypeMax = 36
		};

		enum class CallbackRequest : std::int32_t
		{
			kNone = 0,
			kNewContactPoint = 1,
			kSetupPpuOnly = 2,
			kSetupCallback = 4,
			kContactPointCallback = 8
		};

		enum class SolvingMethod : std::int32_t
		{
			kStabilized = 0,
			kOld = 1
		};

		// members
		hkEnum<AtomType, std::uint16_t> type;  // 00
	};
	static_assert(sizeof(hkpConstraintAtom) == 0x2);

	struct hknpBridgeConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::int32_t       numSolverResults;  // 04
		hkpConstraintData* constraintData;    // 08
		std::uint8_t       padding[4];        // 10
	};
	static_assert(sizeof(hknpBridgeConstraintAtom) == 0x18);

	struct hkp2dAngConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t freeRotationAxis;  // 02
		std::uint8_t padding[12];       // 03
	};
	static_assert(sizeof(hkp2dAngConstraintAtom) == 0x10);

	struct hkp3dAngConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t padding[14];  // 02
	};
	static_assert(sizeof(hkp3dAngConstraintAtom) == 0x10);

	struct hkpAngConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t firstConstrainedAxis;  // 02
		std::uint8_t numConstrainedAxes;    // 03
		std::uint8_t padding[12];           // 04
	};
	static_assert(sizeof(hkpAngConstraintAtom) == 0x10);

	struct hkpAngFrictionConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t isEnabled;          // 02
		std::uint8_t firstFrictionAxis;  // 03
		std::uint8_t numFrictionAxes;    // 04
		float        maxFrictionTorque;  // 08
		std::uint8_t padding[4];         // 0C
	};
	static_assert(sizeof(hkpAngFrictionConstraintAtom) == 0x10);

	struct hkpAngLimitConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t isEnabled;               // 02
		std::uint8_t limitAxis;               // 03
		float        minAngle;                // 04
		float        maxAngle;                // 08
		float        angularLimitsTauFactor;  // 0C - default 1
	};
	static_assert(sizeof(hkpAngLimitConstraintAtom) == 0x10);

	struct hkpAngMotorConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkBool              isEnabled;                                // 02
		std::uint8_t        motorAxis;                                // 03
		std::int16_t        initializedOffset;                        // 04
		std::int16_t        previousTargetAngleOffset;                // 06
		std::int16_t        correspondingAngLimitSolverResultOffset;  // 08
		float               targetAngle;                              // 0C
		hkpConstraintMotor* motor;                                    // 10
		std::uint8_t        padding[12];                              // 18
	};
	static_assert(sizeof(hkpAngMotorConstraintAtom) == 0x28);

	struct hkpBallSocketConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkEnum<hkpConstraintAtom::SolvingMethod, std::uint8_t> solvingMethod;                // 02
		std::uint8_t                                           bodiesToNotify;               // 03
		hkUFloat8                                              velocityStabilizationFactor;  // 04
		hkBool                                                 enableLinearImpulseLimit;     // 05
		float                                                  breachImpulse;                // 08 - default FLT_MAX
		float                                                  inertiaStabilizationFactor;   // 0C
	};
	static_assert(sizeof(hkpBallSocketConstraintAtom) == 0x10);

	struct hkpBridgeConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		void*              buildJacobianFunc;  // 08
		hkpConstraintData* constraintData;     // 10
		std::uint8_t       padding[4];         // 18
	};
	static_assert(sizeof(hkpBridgeConstraintAtom) == 0x20);

	struct hkpBridgeAtoms
	{
	public:
		// members
		alignas(0x10) hkpBridgeConstraintAtom bridgeAtom;  // 00
	};
	static_assert(sizeof(hkpBridgeAtoms) == 0x20);

	struct hkpCogWheelConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		float       cogWheelRadiusA;                // 04
		float       cogWheelRadiusB;                // 08
		hkBool      isScrew;                        // 0C
		std::int8_t memOffsetToInitialAngleOffset;  // 0D
		std::int8_t memOffsetToPrevAngle;           // 0E
		std::int8_t memOffsetToRevolutionCounter;   // 0F
	};
	static_assert(sizeof(hkpCogWheelConstraintAtom) == 0x10);

	struct hkpConeLimitConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		enum class MeasurementMode : std::uint8_t
		{
			kAligned = 0,
			kPerpendicular = 1
		};

		// members
		std::uint8_t                          isEnabled;               // 02
		std::uint8_t                          twistAxisInA;            // 03
		std::uint8_t                          refAxisInB;              // 04
		hkEnum<MeasurementMode, std::uint8_t> angleMeasurementMode;    // 05
		std::uint8_t                          memOffsetToAngleOffset;  // 06 - default 1
		float                                 minAngle;                // 08
		float                                 maxAngle;                // 0C
		float                                 angularLimitsTauFactor;  // 10 - default 1
		std::uint8_t                          padding[12];             // 14
	};
	static_assert(sizeof(hkpConeLimitConstraintAtom) == 0x20);

	struct hkpDeformableAngConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkQuaternionf offset;                   // 10 - default 0, 0, 0, 1
		hkVector4f    yieldStrengthDiag;        // 20
		hkVector4f    yieldStrengthOffDiag;     // 30
		hkVector4f    ultimateStrengthDiag;     // 40
		hkVector4f    ultimateStrengthOffDiag;  // 50
	};
	static_assert(sizeof(hkpDeformableAngConstraintAtom) == 0x60);

	struct hkpDeformableLinConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkVector4f offset;                   // 10
		hkVector4f yieldStrengthDiag;        // 20
		hkVector4f yieldStrengthOffDiag;     // 30
		hkVector4f ultimateStrengthDiag;     // 40
		hkVector4f ultimateStrengthOffDiag;  // 50
	};
	static_assert(sizeof(hkpDeformableLinConstraintAtom) == 0x60);

	struct hkpLinConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t axisIndex;    // 02
		std::uint8_t padding[12];  // 03
	};
	static_assert(sizeof(hkpLinConstraintAtom) == 0x10);

	struct hkpLinFrictionConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t isEnabled;         // 02
		std::uint8_t frictionAxis;      // 03
		float        maxFrictionForce;  // 04
		std::uint8_t padding[8];        // 08
	};
	static_assert(sizeof(hkpLinFrictionConstraintAtom) == 0x10);

	struct hkpLinLimitConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t axisIndex;   // 02
		float        min;         // 04
		float        max;         // 08
		std::uint8_t padding[4];  // 0C
	};
	static_assert(sizeof(hkpLinLimitConstraintAtom) == 0x10);

	struct hkpLinMotorConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkBool              isEnabled;                     // 02
		std::uint8_t        motorAxis;                     // 03
		std::int16_t        initializedOffset;             // 04
		std::int16_t        previousTargetPositionOffset;  // 06
		float               targetPosition;                // 08
		hkpConstraintMotor* motor;                         // 10
	};
	static_assert(sizeof(hkpLinMotorConstraintAtom) == 0x18);

	struct hkpLinSoftConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t axisIndex;   // 02
		float        tau;         // 04
		float        damping;     // 08
		std::uint8_t padding[4];  // 0C
	};
	static_assert(sizeof(hkpLinSoftConstraintAtom) == 0x10);

	struct hkpOverwritePivotConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t copyToPivotBFromPivotA;  // 02
		std::uint8_t padding[12];             // 03
	};
	static_assert(sizeof(hkpOverwritePivotConstraintAtom) == 0x10);

	struct hkpPulleyConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkVector4f fixedPivotAinWorld;  // 10
		hkVector4f fixedPivotBinWorld;  // 20
		float      ropeLength;          // 30
		float      leverageOnBodyB;     // 34
	};
	static_assert(sizeof(hkpPulleyConstraintAtom) == 0x40);

	struct hkpRackAndPinionConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		float        pinionRadiusOrScrewPitch;       // 04
		hkBool       isScrew;                        // 08
		std::int8_t  memOffsetToInitialAngleOffset;  // 09
		std::int8_t  memOffsetToPrevAngle;           // 0A
		std::int8_t  memOffsetToRevolutionCounter;   // 0B
		std::uint8_t padding[4];                     // 0C
	};
	static_assert(sizeof(hkpRackAndPinionConstraintAtom) == 0x10);

	struct hkpRagdollMotorConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkBool              isEnabled;                   // 02
		std::int16_t        initializedOffset;           // 04
		std::int16_t        previousTargetAnglesOffset;  // 06
		hkMatrix3f          target_bRca;                 // 10
		hkpConstraintMotor* motors[3];                   // 40
	};
	static_assert(sizeof(hkpRagdollMotorConstraintAtom) == 0x60);

	struct hkpSetLocalRotationsConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkRotationf rotationA;  // 10
		hkRotationf rotationB;  // 40
	};
	static_assert(sizeof(hkpSetLocalRotationsConstraintAtom) == 0x70);

	struct hkpSetLocalTransformsConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkTransformf transformA;  // 10
		hkTransformf transformB;  // 50
	};
	static_assert(sizeof(hkpSetLocalTransformsConstraintAtom) == 0x90);

	struct hkpSetLocalTranslationsConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkVector4f translationA;  // 10
		hkVector4f translationB;  // 20
	};
	static_assert(sizeof(hkpSetLocalTranslationsConstraintAtom) == 0x30);

	struct hkpSetupStabilizationAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		hkBool       enabled;        // 02
		std::uint8_t padding[1];     // 03
		float        maxLinImpulse;  // 04 - default FLT_MAX
		float        maxAngImpulse;  // 08 - default FLT_MAX
		float        maxAngle;       // 0C - default 1.8446726e+19
	};
	static_assert(sizeof(hkpSetupStabilizationAtom) == 0x10);

	struct hkpStiffSpringConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		float length;     // 04
		float maxLength;  // 08
	};
	static_assert(sizeof(hkpStiffSpringConstraintAtom) == 0xC);

	struct hkpTwistLimitConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		// members
		std::uint8_t isEnabled;               // 02
		std::uint8_t twistAxis;               // 03
		std::uint8_t refAxis;                 // 04
		float        minAngle;                // 08
		float        maxAngle;                // 0C
		float        angularLimitsTauFactor;  // 10 - default 1
		std::uint8_t padding[12];             // 14
	};
	static_assert(sizeof(hkpTwistLimitConstraintAtom) == 0x20);

	struct hkpWheelFrictionConstraintAtom :
		public hkpConstraintAtom  // 00
	{
	public:
		struct Axle
		{
		public:
			// members
			float        spinVelocity;       // 00
			float        sumVelocity;        // 04
			std::int32_t numWheels;          // 08
			std::int32_t wheelsSolved;       // 0C
			std::int32_t stepsSolved;        // 10
			float        invInertia;         // 14
			float        inertia;            // 18
			float        impulseScaling;     // 1C
			float        impulseMax;         // 20
			hkBool       isFixed;            // 24
			std::int32_t numWheelsOnGround;  // 28
		};
		static_assert(sizeof(Axle) == 0x2C);

		// members
		std::uint8_t isEnabled;           // 02
		std::uint8_t forwardAxis;         // 03
		std::uint8_t sideAxis;            // 04
		float        maxFrictionForce;    // 08
		float        torque;              // 0C
		float        radius;              // 10
		float        frictionImpulse[2];  // 14
		float        slipImpulse[2];      // 1C
		Axle*        axle;                // 28
	};
	static_assert(sizeof(hkpWheelFrictionConstraintAtom) == 0x30);

	/**
	 * Turns a constraint's atoms into what the physics solver works on. a_size counts the atoms' bytes. The last
	 * two aren't mapped.
	 */
	inline void hknpSolverBuildJacobianFromAtomsNotContact(const hkpConstraintAtom* a_atoms, std::int32_t a_size, const void* a_in, void* a_out)
	{
		using func_t = decltype(&hknpSolverBuildJacobianFromAtomsNotContact);
		static REL::Relocation<func_t> func{ REL::RelocationID(1425267, 2263389) };  // VR: checked
		return func(a_atoms, a_size, a_in, a_out);
	}
}
