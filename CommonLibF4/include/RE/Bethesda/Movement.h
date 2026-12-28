#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE::Movement
{
	// The first index of MaxSpeeds::speeds.
	enum class SPEED_DIRECTION
	{
		kLeft = 0,
		kRight = 1,
		kForward = 2,
		kBack = 3,
		kPitch = 4,
		kRoll = 5,
		kYaw = 6,
		kCount = 7,

		kTranslation = kLeft,
		kRotations = kPitch
	};

	struct MaxSpeeds
	{
	public:
		// members
		float speeds[7][4];  // 00
	};
	static_assert(sizeof(MaxSpeeds) == 0x70);

	struct TypeData
	{
	public:
		// members
		BSFixedString typeName;         // 00
		MaxSpeeds     defaultData;      // 08
		float         floatHeight;      // 78
		float         flightAngleGain;  // 7C
	};
	static_assert(sizeof(TypeData) == 0x80);
}

// How an actor moves and is to move, which picks the animation its path starts or turns with.
namespace RE::MovementLargeDelta
{
	// How fast the actor moves now, or will on its path.
	enum class SPEED
	{
		kStanding = 0,
		kWalking = 1,
		kRunning = 2,
		kTotal = 3,
	};

	enum class FROM_DIRECTION
	{
		kFacingForward = 0,
		kStrafingRight = 1,
		kStrafingBackward = 2,
		kStrafingLeft = 3,
		kTotal = 4
	};

	enum class TO_DIRECTION
	{
		kFacingForward = 0,
		kStrafingRight = 1,
		kStrafingBackward = 2,
		kStrafingLeft = 3,
		kFacingRight = 4,
		kFacingBackward = 5,
		kFacingLeft = 6,
		kTotal = 7
	};

	struct CurrentState
	{
	public:
		// members
		SPEED          fromSpeed;      // 0
		FROM_DIRECTION fromDirection;  // 4
	};
	static_assert(sizeof(CurrentState) == 0x8);

	struct DesiredState
	{
	public:
		// members
		SPEED        toSpeed;      // 0
		TO_DIRECTION toDirection;  // 4
	};
	static_assert(sizeof(DesiredState) == 0x8);

	struct IdleSelectionData
	{
	public:
		// members
		CurrentState fromState;  // 00
		DesiredState toState;    // 08
	};
	static_assert(sizeof(IdleSelectionData) == 0x10);
}

namespace RE::AnimationSpeedInformationTypes
{
	// A variable of the animation graph that an actor's movement sets.
	struct AnimationStateAdjustment
	{
	public:
		union Variable
		{
			float        variableFloatValue;
			std::int32_t variableIntValue;
		};

		// members
		BSFixedString adjustmentName;      // 00
		Variable      adjustmentVariable;  // 08
		bool          useFloat;            // 0C
		bool          isVariable;          // 0D
	};
	static_assert(sizeof(AnimationStateAdjustment) == 0x10);

	struct RequestedSpeed
	{
	public:
		// members
		float speed;  // 0
	};
	static_assert(sizeof(RequestedSpeed) == 0x4);

	struct GraphSpeedInput
	{
	public:
		// members
		float speed;  // 0 - what the graph's speed variable is set to
	};
	static_assert(sizeof(GraphSpeedInput) == 0x4);
}

namespace RE
{
	// What bhkCharacterController::Move goes by.
	class MoveData
	{
	public:
		// members
		NiPoint3A angle;                   // 00
		NiPoint3A displacement;            // 10
		float     time;                    // 20
		float     currMoveSpeed;           // 24
		bool      visible;                 // 28
		bool      deferMove;               // 29
		bool      forceAllowZTranslation;  // 2A
	};
	static_assert(sizeof(MoveData) == 0x30);

	struct DesiredMovementData
	{
	public:
		// members
		NiPoint3A position;       // 00
		NiPoint3A orientation;    // 10
		NiPoint3A movementSpeed;  // 20
		NiPoint3A rotationSpeed;  // 30
	};
	static_assert(sizeof(DesiredMovementData) == 0x40);

	// How an animation moves its actor.
	struct IdleMovementData
	{
	public:
		// members
		NiPoint3A translation;                    // 00
		NiPoint3A rotation;                       // 10
		NiPoint3A startVelocity;                  // 20
		NiPoint3A endVelocity;                    // 30
		NiPoint3A startRotSpeed;                  // 40
		NiPoint3A endRotSpeed;                    // 50
		NiPoint3A averageRotSpeed;                // 60
		NiPoint3A translationUntilAllowRotation;  // 70
		NiPoint3A velocityAtAllowRotation;        // 80
		NiPoint3A rotSpeedAtAllowRotation;        // 90
		float     duration;                       // A0
		float     tweenStart;                     // A4
		float     tweenEnd;                       // A8
		float     rotationTweenStart;             // AC
		float     rotationTweenEnd;               // B0
		float     syncAnimTimes[4];               // B4
		bool      usesAllowRotation;              // C4
	};
	static_assert(sizeof(IdleMovementData) == 0xD0);

	class MovementCorrection
	{
	public:
		enum class CORRECTION_TYPE : std::uint32_t
		{
			kNone = 0,
			kTargetPosVelAndIdle = 1,
			kFixedDelta = 2,
			kUpdateToFaceTarget = 3
		};

		// members
		CORRECTION_TYPE correctionType;             // 00
		NiPoint3        parameters[10];             // 04
		float           correctionStartTime;        // 7C
		float           correctionEndTime;          // 80
		float           correctionStartRotateTime;  // 84
		float           correctionEndRotateTime;    // 88
		float           totalTime;                  // 8C
	};
	static_assert(sizeof(MovementCorrection) == 0x90);

	struct MovementCorrectionData
	{
	public:
		// members
		NiPoint3 targetLocation;             // 00
		NiPoint3 targetRotation;             // 0C
		NiPoint3 translationCorrection;      // 18
		NiPoint3 rotationCorrection;         // 24
		NiPoint3 startVelocity;              // 30
		NiPoint3 endVelocity;                // 3C
		NiPoint3 startRotSpeed;              // 48
		NiPoint3 endRotSpeed;                // 54
		float    correctionStartTime;        // 60
		float    correctionEndTime;          // 64
		float    correctionStartRotateTime;  // 68
		float    correctionEndRotateTime;    // 6C
		float    totalTime;                  // 70
	};
	static_assert(sizeof(MovementCorrectionData) == 0x74);

	struct MovementTweenerOutputData
	{
	public:
		// members
		NiPoint3 velocity;       // 00
		NiPoint3 rotationSpeed;  // 0C
	};
	static_assert(sizeof(MovementTweenerOutputData) == 0x18);

	struct MovementVector
	{
	public:
		// members
		NiPoint3A eulerAngles;  // 00
		float     speed;        // 10
	};
	static_assert(sizeof(MovementVector) == 0x20);
}
