#pragma once

#include "RE/Havok/BSLookAtModifierBoneData.h"
#include "RE/Havok/BSSpringState.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbCharacterControllerModifierControlData.h"
#include "RE/Havok/hkbEventBase.h"
#include "RE/Havok/hkbFootIkControlData.h"
#include "RE/Havok/hkbHandIkControlData.h"
#include "RE/Havok/hkbHandle.h"
#include "RE/Havok/hkbNode.h"
#include "RE/Havok/hkbRagdollControlData.h"
#include "RE/Havok/hkbRagdollDriver.h"
#include "RE/Havok/hkbStateListener.h"
#include "RE/Havok/hkbWorldEnums.h"

namespace RE
{
	class hkbAttachmentSetup;
	class hkbBoneIndexArray;
	class hkbBoneWeightArray;
	class hkbBoolVariableSequencedData;
	class hkbEventRangeDataArray;
	class hkbEventSequencedData;
	class hkbExpressionDataArray;
	class hkbGenerator;
	class hkbHandle;
	class hkbIntVariableSequencedData;
	class hkbJigglerGroup;
	class hkbModifier;
	class hkbRealVariableSequencedData;
	class hkbSequenceStringData;
	class hkbStateMachine;
	struct BSLookAtModifierBoneData;

	/**
	 * A hkbNode of the engine's.
	 */
	class __declspec(novtable) hkbModifier :
		public hkbNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbModifier };
		static constexpr auto VTABLE{ VTABLE::hkbModifier };

		// add
		virtual void Modify();                                                                          // 17 - PDB: hkbCharacterControllerModifier::modify(hkbContext&,hkbGeneratorOutput&)
		virtual void PredictiveModify();                                                                // 18 - PDB: hkbJigglerModifier::predictiveModify(hkbContext&,hkbGeneratorOutput&,float)
		virtual void ModifySyncInfo(hkbContext& a_context, hkbGeneratorSyncInfo& a_generatorSyncInfo);  // 19
		virtual void ModifyPartitionInfo();                                                             // 1A - PDB: hkbMirrorModifier::modifyPartitionInfo(hkbContext&,hkbGeneratorPartitionInfo&)

		// members
		hkBool enable;          // 50 - default true
		hkBool padModifier[3];  // 51
	};
	static_assert(sizeof(hkbModifier) == 0x58);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSComputeAddBoneAnimModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSComputeAddBoneAnimModifier };
		static constexpr auto VTABLE{ VTABLE::BSComputeAddBoneAnimModifier };

		// members
		std::int16_t  boneIndex;         // 58 - default -1
		hkVector4f    translationLSOut;  // 60
		hkQuaternionf rotationLSOut;     // 70 - default 0, 0, 0, 1
		hkVector4f    scaleLSOut;        // 80 - default 1, 1, 1, 0
		void*         pSkeletonMemory;   // 90
	};
	static_assert(sizeof(BSComputeAddBoneAnimModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSDecomposeVectorModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDecomposeVectorModifier };
		static constexpr auto VTABLE{ VTABLE::BSDecomposeVectorModifier };

		// members
		hkVector4f vector;  // 60
		float      x;       // 70
		float      y;       // 74
		float      z;       // 78
		float      w;       // 7C
	};
	static_assert(sizeof(BSDecomposeVectorModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSDirectAtModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDirectAtModifier };
		static constexpr auto VTABLE{ VTABLE::BSDirectAtModifier };

		enum class Target : std::int8_t
		{
			kAppSupplied = 0,
			kCamera = 1
		};

		enum class Context : std::int8_t
		{
			kNone = 0,
			kBlockAnticipate = 1,
			kBowAttack = 2,
			kGunAttack = 3,
			kMagicAttack = 4
		};

		// members
		hkBool                       directAtOn;                           // 58 - default true
		hkEnum<Target, std::int8_t>  target;                               // 59
		hkEnum<Context, std::int8_t> context;                              // 5A
		std::int16_t                 sourceBoneIndex;                      // 5C - default -1
		hkBool                       offsetsCharacterRelative;             // 5E - default true
		std::int16_t                 startBoneIndex;                       // 60 - default -1
		std::int16_t                 endBoneIndex;                         // 62 - default -1
		float                        limitHeadingDegreesCCW;               // 64 - default 90
		float                        limitHeadingDegreesCW;                // 68 - default 90
		float                        limitPitchDegreesUp;                  // 6C - default 90
		float                        limitPitchDegreesDown;                // 70 - default 90
		float                        onGain;                               // 74 - default 0.05
		float                        offGain;                              // 78 - default 0.05
		float                        onLeadIn;                             // 7C - default 1
		float                        offLeadIn;                            // 80 - default 1
		float                        initialHeadingOffset;                 // 84
		float                        initialPitchOffset;                   // 88
		float                        initialGain;                          // 8C
		hkBool                       allowSourceBonePoseCapture;           // 90 - default true
		float                        sourceBonePoseCaptureBlendGain;       // 94 - default 0.05
		std::int32_t                 useCurrentSourceBonePoseEventId;      // 98 - default -1
		hkBool                       counteractSourceBoneWorldSpaceDelta;  // 9C
		std::int32_t                 snapToTargetEventId;                  // A0 - default -1
		float                        directAtCameraX;                      // A4
		float                        directAtCameraY;                      // A8
		float                        directAtCameraZ;                      // AC
		hkBool                       drawDebugInfo;                        // B0
		hkBool                       active;                               // B1
		float                        currentHeadingOffset;                 // B4
		float                        currentPitchOffset;                   // B8
		float                        currentGain;                          // BC
		hkBool                       firstModify;                          // C0
		float                        headingOffset;                        // C4
		float                        pitchOffset;                          // C8
		hkBool                       buseSourceBonePoseCapture;            // CC
		float                        sourceBonePoseGain;                   // D0
		hkQsTransformf               sourceBonePoseCapture;                // E0
		hkQsTransformf               sourceBonePose;                       // 110
		hkVector4f                   sourceBoneDirWS;                      // 140
		hkBool                       snapToTarget;                         // 150
		float                        timeStep;                             // 154
		hkBool                       directAtTarget;                       // 158
		hkVector4f                   targetLocation;                       // 160
		hkQsTransformf               worldTransform;                       // 170
		hkArray<std::byte>           boneChainIndices;                     // 1A0 - of what is not reflected
	};
	static_assert(sizeof(BSDirectAtModifier) == 0x1B0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSDistTriggerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDistTriggerModifier };
		static constexpr auto VTABLE{ VTABLE::BSDistTriggerModifier };

		// members
		hkVector4f       targetPosition;   // 60
		float            distance;         // 70
		float            distanceTrigger;  // 74
		hkbEventProperty triggerEvent;     // 78
	};
	static_assert(sizeof(BSDistTriggerModifier) == 0x90);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSEventEveryNEventsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEventEveryNEventsModifier };
		static constexpr auto VTABLE{ VTABLE::BSEventEveryNEventsModifier };

		// members
		hkbEventProperty eventToCheckFor;                     // 58
		hkbEventProperty eventToSend;                         // 68
		std::int8_t      numberOfEventsBeforeSend;            // 78 - default 1
		std::int8_t      minimumNumberOfEventsBeforeSend;     // 79 - default 1
		hkBool           randomizeNumberOfEvents;             // 7A
		std::int32_t     numberOfEventsSeen;                  // 7C
		std::int8_t      calculatedNumberOfEventsBeforeSend;  // 80
	};
	static_assert(sizeof(BSEventEveryNEventsModifier) == 0x88);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSEventOnDeactivateModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEventOnDeactivateModifier };
		static constexpr auto VTABLE{ VTABLE::BSEventOnDeactivateModifier };

		// members
		hkbEventProperty event;  // 58
	};
	static_assert(sizeof(BSEventOnDeactivateModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSEventOnFalseToTrueModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEventOnFalseToTrueModifier };
		static constexpr auto VTABLE{ VTABLE::BSEventOnFalseToTrueModifier };

		// members
		hkBool           bEnableEvent1;             // 58
		hkBool           bVariableToTest1;          // 59
		hkbEventProperty eventToSend1;              // 60
		hkBool           bEnableEvent2;             // 70
		hkBool           bVariableToTest2;          // 71
		hkbEventProperty eventToSend2;              // 78
		hkBool           bEnableEvent3;             // 88
		hkBool           bVariableToTest3;          // 89
		hkbEventProperty eventToSend3;              // 90
		hkBool           bSlot1ActivatedLastFrame;  // A0
		hkBool           bSlot2ActivatedLastFrame;  // A1
		hkBool           bSlot3ActivatedLastFrame;  // A2
	};
	static_assert(sizeof(BSEventOnFalseToTrueModifier) == 0xA8);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSGetTimeStepModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGetTimeStepModifier };
		static constexpr auto VTABLE{ VTABLE::BSGetTimeStepModifier };

		// members
		float timeStep;  // 58
	};
	static_assert(sizeof(BSGetTimeStepModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSIStateManagerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIStateManagerModifier };
		static constexpr auto VTABLE{ VTABLE::BSIStateManagerModifier };

		struct BSiStateData
		{
		public:
			// members
			hkbGenerator* pStateMachine;  // 00
			std::int32_t  stateID;        // 08
			std::int32_t  iStateToSetAs;  // 0C
		};
		static_assert(sizeof(BSiStateData) == 0x10);

		class BSIStateManagerStateListener;

		// members
		std::int32_t          iStateVar;              // 58
		hkArray<BSiStateData> stateData;              // 60
		std::uint8_t          myStateListener[0x18];  // 70 - a BSIStateManagerStateListener
	};
	static_assert(sizeof(BSIStateManagerModifier) == 0x88);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSInterpValueModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSInterpValueModifier };
		static constexpr auto VTABLE{ VTABLE::BSInterpValueModifier };

		// members
		float source;    // 58
		float target;    // 5C
		float result;    // 60
		float gain;      // 64
		float timeStep;  // 68
	};
	static_assert(sizeof(BSInterpValueModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSIsActiveModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIsActiveModifier };
		static constexpr auto VTABLE{ VTABLE::BSIsActiveModifier };

		// members
		hkBool bIsActive0;      // 58
		hkBool bInvertActive0;  // 59
		hkBool bIsActive1;      // 5A
		hkBool bInvertActive1;  // 5B
		hkBool bIsActive2;      // 5C
		hkBool bInvertActive2;  // 5D
		hkBool bIsActive3;      // 5E
		hkBool bInvertActive3;  // 5F
		hkBool bIsActive4;      // 60
		hkBool bInvertActive4;  // 61
	};
	static_assert(sizeof(BSIsActiveModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSLookAtModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLookAtModifier };
		static constexpr auto VTABLE{ VTABLE::BSLookAtModifier };

		enum class Target : std::int8_t
		{
			kDefault = 0,
			kAppSupplied = 1,
			kCamera = 2
		};

		enum class CharacterType : std::int8_t
		{
			kGeneric = 0,
			kBiped = 1
		};

		// members
		hkBool                             additive;                     // 58
		hkBool                             clampAdditive;                // 59
		hkEnum<Target, std::int8_t>        target;                       // 5A
		hkBool                             headTrackingOn1;              // 5B - default true
		hkBool                             headTrackingOn2;              // 5C - default true
		hkEnum<CharacterType, std::int8_t> characterType;                // 5D
		BSLookAtModifierBoneData           rootBone;                     // 60
		hkArray<BSLookAtModifierBoneData>  bones;                        // 270
		hkArray<BSLookAtModifierBoneData>  eyeBones;                     // 280
		hkBool                             useIndividualLimitAngles;     // 290
		float                              limitAngleThresholdDegrees;   // 294
		hkBool                             continueLookOutsideOfLimit;   // 298
		float                              onGain;                       // 29C - default 0.05
		float                              offGain;                      // 2A0 - default 0.05
		float                              onLeadIn;                     // 2A4 - default 1
		float                              offLeadIn;                    // 2A8 - default 1
		hkBool                             useBoneGains;                 // 2AC - default true
		float                              refPoseBlendGain;             // 2B0 - default 0.05
		std::int32_t                       restoreDefaultRefPosEventId;  // 2B4 - default -1
		hkVector4f                         targetLocation;               // 2C0
		hkBool                             targetOutsideLimits;          // 2D0
		hkbEventProperty                   targetOutOfLimitEvent;        // 2D8
		std::int32_t                       snapToTargetEventId;          // 2E8 - default -1
		hkBool                             lookActive;                   // 2EC
		hkBool                             modificationActive;           // 2ED
		float                              lookAtCameraX;                // 2F0
		float                              lookAtCameraY;                // 2F4
		float                              lookAtCameraZ;                // 2F8
		hkBool                             drawDebugInfo;                // 2FC
		hkBool                             prevLookAtTarget;             // 2FD
		hkBool                             targetOutsideLimitsPrev;      // 2FE
		hkBool                             buseCustomRefPose;            // 2FF
		float                              refPoseGain;                  // 300
		hkBool                             snapToTarget;                 // 304
		float                              timeStep;                     // 308
		hkBool                             curLookAtTarget;              // 30C
		hkVector4f                         curTargetLocation;            // 310
		hkBool                             ballBonesValid;               // 320
	};
	static_assert(sizeof(BSLookAtModifier) == 0x330);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSModifyOnceModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSModifyOnceModifier };
		static constexpr auto VTABLE{ VTABLE::BSModifyOnceModifier };

		// members
		alignas(0x10) hkbModifier* pOnActivateModifier;    // 60
		alignas(0x10) hkbModifier* pOnDeactivateModifier;  // 70
	};
	static_assert(sizeof(BSModifyOnceModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSPassByTargetTriggerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPassByTargetTriggerModifier };
		static constexpr auto VTABLE{ VTABLE::BSPassByTargetTriggerModifier };

		// members
		hkVector4f       targetPosition;     // 60
		float            radius;             // 70
		hkVector4f       movementDirection;  // 80
		hkbEventProperty triggerEvent;       // 90
		hkBool           targetPassed;       // A0
	};
	static_assert(sizeof(BSPassByTargetTriggerModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSRagdollContactListenerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRagdollContactListenerModifier };
		static constexpr auto VTABLE{ VTABLE::BSRagdollContactListenerModifier };

		// members
		hkbEventProperty            contactEvent;  // 58
		hkRefPtr<hkbBoneIndexArray> bones;         // 68
		hkBool                      throwEvent;    // 70
	};
	static_assert(sizeof(BSRagdollContactListenerModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSSpeedSamplerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSpeedSamplerModifier };
		static constexpr auto VTABLE{ VTABLE::BSSpeedSamplerModifier };

		// members
		std::int32_t state;      // 58 - default -1
		float        direction;  // 5C
		float        goalSpeed;  // 60
		float        speedOut;   // 64
	};
	static_assert(sizeof(BSSpeedSamplerModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSTimerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTimerModifier };
		static constexpr auto VTABLE{ VTABLE::BSTimerModifier };

		// members
		float            alarmTimeSeconds;  // 58
		hkbEventProperty alarmEvent;        // 60
		hkBool           resetAlarm;        // 70
		float            secondsElapsed;    // 74
	};
	static_assert(sizeof(BSTimerModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSTweenerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTweenerModifier };
		static constexpr auto VTABLE{ VTABLE::BSTweenerModifier };

		// members
		hkBool         tweenPosition;     // 58 - default true
		hkBool         tweenRotation;     // 59 - default true
		hkBool         useTweenDuration;  // 5A
		float          tweenDuration;     // 5C
		hkVector4f     targetPosition;    // 60
		hkQuaternionf  targetRotation;    // 70 - default 0, 0, 0, 1
		float          duration;          // 80
		hkQsTransformf startTransform;    // 90
		float          time;              // C0
	};
	static_assert(sizeof(BSTweenerModifier) == 0xD0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbAlignBoneModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAlignBoneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbAlignBoneModifier };

		enum class AlignModeABAM : std::int8_t
		{
			kCharacterWorldFromModel = 0,
			kAnimationSkeletonBone = 1
		};

		enum class AlignTargetMode : std::int8_t
		{
			kCharacterWorldFromModel = 0,
			kRagdollSkeletonBone = 1,
			kAnimationSkeletonBone = 2,
			kUserSpecifiedFrameOfReference = 3
		};

		// members
		hkEnum<AlignModeABAM, std::int8_t>   alignMode;             // 58
		hkEnum<AlignTargetMode, std::int8_t> alignTargetMode;       // 59
		hkBool                               alignSingleAxis;       // 5A
		hkVector4f                           alignAxis;             // 60
		hkVector4f                           alignTargetAxis;       // 70
		hkQuaternionf                        frameOfReference;      // 80
		float                                duration;              // 90
		std::int32_t                         alignModeIndex;        // 94
		std::int32_t                         alignTargetModeIndex;  // 98
		float                                time;                  // 9C
		float                                timeSinceLastModify;   // A0
	};
	static_assert(sizeof(hkbAlignBoneModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbAttachmentModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAttachmentModifier };
		static constexpr auto VTABLE{ VTABLE::hkbAttachmentModifier };

		// members
		hkbEventProperty             sendToAttacherOnAttach;  // 58
		hkbEventProperty             sendToAttacheeOnAttach;  // 68
		hkbEventProperty             sendToAttacherOnDetach;  // 78
		hkbEventProperty             sendToAttacheeOnDetach;  // 88
		hkRefPtr<hkbAttachmentSetup> attachmentSetup;         // 98
		hkbHandle*                   attacherHandle;          // A0
		hkbHandle*                   attacheeHandle;          // A8
		std::int32_t                 attacheeLayer;           // B0 - default -1
		void*                        attacheeRB;              // B8
		std::uint8_t                 oldMotionType;           // C0
		std::int32_t                 oldFilterInfo;           // C4
		void*                        attachment;              // C8
	};
	static_assert(sizeof(hkbAttachmentModifier) == 0xD0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbAttributeModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAttributeModifier };
		static constexpr auto VTABLE{ VTABLE::hkbAttributeModifier };

		struct Assignment
		{
		public:
			// members
			std::int32_t attributeIndex;  // 00 - default -1
			float        attributeValue;  // 04
		};
		static_assert(sizeof(Assignment) == 0x8);

		// members
		hkArray<Assignment> assignments;  // 58
	};
	static_assert(sizeof(hkbAttributeModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbCharacterControllerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterControllerModifier };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterControllerModifier };

		enum class InitialVelocityCoordinates : std::int8_t
		{
			kWorldCoordinates = 0,
			kModelCoordinates = 1
		};

		enum class MotionMode : std::int8_t
		{
			kFollowAnimation = 0,
			kDynamic = 1
		};

		// members
		hkbCharacterControllerModifierControlData       controlData;                 // 58
		hkVector4f                                      initialVelocity;             // 70
		hkEnum<InitialVelocityCoordinates, std::int8_t> initialVelocityCoordinates;  // 80
		hkEnum<MotionMode, std::int8_t>                 motionMode;                  // 81
		hkBool                                          forceDownwardMomentum;       // 82 - default true
		hkBool                                          applyGravity;                // 83 - default true
		hkBool                                          setInitialVelocity;          // 84
		hkBool                                          isTouchingGround;            // 85 - default true
		hkVector4f                                      gravity;                     // 90
		hkBool                                          isInitialVelocityAdded;      // A0
	};
	static_assert(sizeof(hkbCharacterControllerModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbCombineTransformsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCombineTransformsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbCombineTransformsModifier };

		// members
		hkVector4f    translationOut;        // 60
		hkQuaternionf rotationOut;           // 70 - default 0, 0, 0, 1
		hkVector4f    leftTranslation;       // 80
		hkQuaternionf leftRotation;          // 90
		hkVector4f    rightTranslation;      // A0
		hkQuaternionf rightRotation;         // B0
		hkBool        invertLeftTransform;   // C0
		hkBool        invertRightTransform;  // C1
		hkBool        invertResult;          // C2
	};
	static_assert(sizeof(hkbCombineTransformsModifier) == 0xD0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbComputeDirectionModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeDirectionModifier };
		static constexpr auto VTABLE{ VTABLE::hkbComputeDirectionModifier };

		// members
		hkVector4f pointIn;             // 60
		hkVector4f pointOut;            // 70
		float      groundAngleOut;      // 80
		float      upAngleOut;          // 84
		float      verticalOffset;      // 88
		hkBool     reverseGroundAngle;  // 8C
		hkBool     reverseUpAngle;      // 8D
		hkBool     projectPoint;        // 8E
		hkBool     normalizePoint;      // 8F
		hkBool     computeOnlyOnce;     // 90
		hkBool     computedOutput;      // 91
	};
	static_assert(sizeof(hkbComputeDirectionModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbComputeRotationFromAxisAngleModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeRotationFromAxisAngleModifier };
		static constexpr auto VTABLE{ VTABLE::hkbComputeRotationFromAxisAngleModifier };

		// members
		hkQuaternionf rotationOut;   // 60 - default 0, 0, 0, 1
		hkVector4f    axis;          // 70 - default 1, 0, 0, 0
		float         angleDegrees;  // 80
	};
	static_assert(sizeof(hkbComputeRotationFromAxisAngleModifier) == 0x90);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbComputeRotationToTargetModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeRotationToTargetModifier };
		static constexpr auto VTABLE{ VTABLE::hkbComputeRotationToTargetModifier };

		// members
		hkQuaternionf rotationOut;           // 60 - default 0, 0, 0, 1
		hkVector4f    targetPosition;        // 70
		hkVector4f    currentPosition;       // 80
		hkQuaternionf currentRotation;       // 90
		hkVector4f    localAxisOfRotation;   // A0 - default 0, 0, 1, 0
		hkVector4f    localFacingDirection;  // B0 - default 1, 0, 0, 0
		hkBool        resultIsDelta;         // C0
	};
	static_assert(sizeof(hkbComputeRotationToTargetModifier) == 0xD0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbComputeWorldFromModelModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbComputeWorldFromModelModifier };
		static constexpr auto VTABLE{ VTABLE::hkbComputeWorldFromModelModifier };

		// members
		std::int16_t poseMatchingRootBoneIndex;     // 58 - default -1
		std::int16_t poseMatchingOtherBoneIndex;    // 5A - default -1
		std::int16_t poseMatchingAnotherBoneIndex;  // 5C - default -1
	};
	static_assert(sizeof(hkbComputeWorldFromModelModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbDampingModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDampingModifier };
		static constexpr auto VTABLE{ VTABLE::hkbDampingModifier };

		// members
		float      kP;                   // 58 - default 0.2
		float      kI;                   // 5C - default 0.015
		float      kD;                   // 60 - default -0.1
		hkBool     enableScalarDamping;  // 64 - default true
		hkBool     enableVectorDamping;  // 65
		float      rawValue;             // 68
		float      dampedValue;          // 6C
		hkVector4f rawVector;            // 70
		hkVector4f dampedVector;         // 80
		hkVector4f vecErrorSum;          // 90
		hkVector4f vecPreviousError;     // A0
		float      errorSum;             // B0
		float      previousError;        // B4
	};
	static_assert(sizeof(hkbDampingModifier) == 0xC0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbModifierWrapper :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbModifierWrapper };
		static constexpr auto VTABLE{ VTABLE::hkbModifierWrapper };

		// members
		hkRefPtr<hkbModifier> modifier;  // 58
	};
	static_assert(sizeof(hkbModifierWrapper) == 0x60);

	/**
	 * A hkbModifierWrapper of the engine's.
	 */
	class __declspec(novtable) hkbDelayedModifier :
		public hkbModifierWrapper  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDelayedModifier };
		static constexpr auto VTABLE{ VTABLE::hkbDelayedModifier };

		// members
		float  delaySeconds;     // 60
		float  durationSeconds;  // 64
		float  secondsElapsed;   // 68
		hkBool isActive;         // 6C
	};
	static_assert(sizeof(hkbDelayedModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbDetectCloseToGroundModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDetectCloseToGroundModifier };
		static constexpr auto VTABLE{ VTABLE::hkbDetectCloseToGroundModifier };

		// members
		hkbEventProperty closeToGroundEvent;   // 58
		float            closeToGroundHeight;  // 68 - default 0.5
		float            raycastDistanceDown;  // 6C - default 0.8
		std::uint32_t    collisionFilterInfo;  // 70 - default 3
		std::int16_t     boneIndex;            // 74 - default -1
		std::int16_t     animBoneIndex;        // 76 - default -1
		hkBool           isCloseToGround;      // 78
	};
	static_assert(sizeof(hkbDetectCloseToGroundModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbEvaluateExpressionModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEvaluateExpressionModifier };
		static constexpr auto VTABLE{ VTABLE::hkbEvaluateExpressionModifier };

		struct InternalExpressionData
		{
		public:
			// members
			hkBool raisedEvent;             // 00
			hkBool wasTrueInPreviousFrame;  // 01
		};
		static_assert(sizeof(InternalExpressionData) == 0x2);

		// members
		hkRefPtr<hkbExpressionDataArray> expressions;              // 58
		void*                            compiledExpressionSet;    // 60
		hkArray<InternalExpressionData>  internalExpressionsData;  // 68
	};
	static_assert(sizeof(hkbEvaluateExpressionModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbEvaluateHandleModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEvaluateHandleModifier };
		static constexpr auto VTABLE{ VTABLE::hkbEvaluateHandleModifier };

		enum class HandleChangeMode : std::int8_t
		{
			kAbrupt = 0,
			kConstantVelocity = 1
		};

		// members
		hkRefPtr<hkbHandle>                   handle;                   // 58
		hkVector4f                            handlePositionOut;        // 60
		hkQuaternionf                         handleRotationOut;        // 70 - default 0, 0, 0, 1
		hkBool                                isValidOut;               // 80
		float                                 extrapolationTimeStep;    // 84
		float                                 handleChangeSpeed;        // 88 - default 1
		hkEnum<HandleChangeMode, std::int8_t> handleChangeMode;         // 8C
		hkbHandle                             oldHandle;                // 90
		hkVector4f                            oldHandlePosition;        // C0
		hkQuaternionf                         oldHandleRotation;        // D0
		float                                 timeSinceLastModify;      // E0
		hkBool                                smoothlyChangingHandles;  // E4
	};
	static_assert(sizeof(hkbEvaluateHandleModifier) == 0xF0);

	/**
	 * A hkbModifierWrapper of the engine's.
	 */
	class __declspec(novtable) hkbEventDrivenModifier :
		public hkbModifierWrapper  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventDrivenModifier };
		static constexpr auto VTABLE{ VTABLE::hkbEventDrivenModifier };

		// members
		std::int32_t activateEventId;    // 60 - default -1
		std::int32_t deactivateEventId;  // 64 - default -1
		hkBool       activeByDefault;    // 68
		hkBool       isActive;           // 69
	};
	static_assert(sizeof(hkbEventDrivenModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbEventsFromRangeModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventsFromRangeModifier };
		static constexpr auto VTABLE{ VTABLE::hkbEventsFromRangeModifier };

		// members
		float                            inputValue;                // 58
		float                            lowerBound;                // 5C
		hkRefPtr<hkbEventRangeDataArray> eventRanges;               // 60
		hkArray<std::byte>               wasActiveInPreviousFrame;  // 68 - of what is not reflected
	};
	static_assert(sizeof(hkbEventsFromRangeModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbExtractRagdollPoseModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbExtractRagdollPoseModifier };
		static constexpr auto VTABLE{ VTABLE::hkbExtractRagdollPoseModifier };

		// members
		std::int16_t poseMatchingBone0;            // 58 - default -1
		std::int16_t poseMatchingBone1;            // 5A - default -1
		std::int16_t poseMatchingBone2;            // 5C - default -1
		hkBool       enableComputeWorldFromModel;  // 5E
	};
	static_assert(sizeof(hkbExtractRagdollPoseModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbFootIkControlsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbFootIkControlsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbFootIkControlsModifier };

		struct Leg
		{
		public:
			// members
			hkVector4f       groundPosition;   // 00
			hkbEventProperty ungroundedEvent;  // 10
			float            verticalError;    // 20
			hkBool           hitSomething;     // 24
			hkBool           isPlantedMS;      // 25
			hkBool           enabled;          // 26 - default true
		};
		static_assert(sizeof(Leg) == 0x30);

		// members
		hkbFootIkControlData controlData;              // 60
		hkArray<Leg>         legs;                     // B0
		hkVector4f           errorOutTranslation;      // C0
		hkQuaternionf        alignWithGroundRotation;  // D0 - default 0, 0, 0, 1
	};
	static_assert(sizeof(hkbFootIkControlsModifier) == 0xE0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbFootIkModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbFootIkModifier };
		static constexpr auto VTABLE{ VTABLE::hkbFootIkModifier };

		enum class AlignMode : std::int8_t
		{
			kForwardRight = 0,
			kForward = 1
		};

		struct InternalLegData
		{
		public:
			// members
			hkVector4f groundPosition;  // 00
			void*      footIkSolver;    // 10
		};
		static_assert(sizeof(InternalLegData) == 0x20);

		struct Leg
		{
		public:
			// members
			hkQsTransformf   originalAnkleTransformMS;       // 00
			hkVector4f       kneeAxisLS;                     // 30 - default 1, 0, 0, 0
			hkVector4f       footEndLS;                      // 40
			hkbEventProperty ungroundedEvent;                // 50
			float            footPlantedAnkleHeightMS;       // 60
			float            footRaisedAnkleHeightMS;        // 64 - default 0.5
			float            maxAnkleHeightMS;               // 68 - default 0.7
			float            minAnkleHeightMS;               // 6C - default -0.1
			float            maxKneeAngleDegrees;            // 70 - default 180
			float            minKneeAngleDegrees;            // 74
			float            verticalError;                  // 78
			std::int16_t     hipIndex;                       // 7C - default -1
			std::int16_t     kneeIndex;                      // 7E - default -1
			std::int16_t     ankleIndex;                     // 80 - default -1
			hkBool           hitSomething;                   // 82
			hkBool           isPlantedMS;                    // 83
			hkBool           isOriginalAnkleTransformMSSet;  // 84
		};
		static_assert(sizeof(Leg) == 0x90);

		// members
		hkbFootIkGains                 gains;                         // 58
		hkArray<Leg>                   legs;                          // 88
		float                          raycastDistanceUp;             // 98 - default 0.5
		float                          raycastDistanceDown;           // 9C - default 0.8
		float                          originalGroundHeightMS;        // A0
		float                          errorOut;                      // A4
		float                          verticalOffset;                // A8
		std::uint32_t                  collisionFilterInfo;           // AC - default 3
		float                          forwardAlignFraction;          // B0 - default 1
		float                          sidewaysAlignFraction;         // B4
		float                          sidewaysSampleWidth;           // B8 - default 0.2
		hkBool                         useTrackData;                  // BC
		hkBool                         lockFeetWhenPlanted;           // BD
		hkBool                         useCharacterUpVector;          // BE
		hkBool                         keepSourceFootEndAboveGround;  // BF - default true
		hkEnum<AlignMode, std::int8_t> alignMode;                     // C0
		hkArray<InternalLegData>       internalLegData;               // C8
		float                          prevIsFootIkEnabled;           // D8
		hkBool                         isSetUp;                       // DC
		hkBool                         isGroundPositionValid;         // DD
	};
	static_assert(sizeof(hkbFootIkModifier) == 0xE0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbGetHandleOnBoneModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGetHandleOnBoneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbGetHandleOnBoneModifier };

		// members
		hkRefPtr<hkbHandle> handleOut;           // 58
		hkStringPtr         localFrameName;      // 60
		std::int16_t        ragdollBoneIndex;    // 68 - default -1
		std::int16_t        animationBoneIndex;  // 6A - default -1
	};
	static_assert(sizeof(hkbGetHandleOnBoneModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbGetUpModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGetUpModifier };
		static constexpr auto VTABLE{ VTABLE::hkbGetUpModifier };

		// members
		hkVector4f   groundNormal;             // 60
		float        duration;                 // 70 - default 1
		float        alignWithGroundDuration;  // 74
		std::int16_t rootBoneIndex;            // 78 - default -1
		std::int16_t otherBoneIndex;           // 7A - default -1
		std::int16_t anotherBoneIndex;         // 7C - default -1
		float        timeSinceBegin;           // 80
		float        timeStep;                 // 84
		hkBool       initNextModify;           // 88
	};
	static_assert(sizeof(hkbGetUpModifier) == 0x90);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbGetWorldFromModelModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGetWorldFromModelModifier };
		static constexpr auto VTABLE{ VTABLE::hkbGetWorldFromModelModifier };

		// members
		hkVector4f    translationOut;  // 60
		hkQuaternionf rotationOut;     // 70 - default 0, 0, 0, 1
	};
	static_assert(sizeof(hkbGetWorldFromModelModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbGravityModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGravityModifier };
		static constexpr auto VTABLE{ VTABLE::hkbGravityModifier };

		// members
		hkVector4f initialVelocityInMS;  // 60
		float      gravityConstant;      // 70 - default 9.8
		hkVector4f currentVelocityInMS;  // 80
		float      secondsElapsed;       // 90
	};
	static_assert(sizeof(hkbGravityModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbHandIkControlsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandIkControlsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbHandIkControlsModifier };

		struct Hand
		{
		public:
			// members
			hkbHandIkControlData controlData;  // 00
			std::int32_t         handIndex;    // 60
			hkBool               enable;       // 64
		};
		static_assert(sizeof(Hand) == 0x70);

		// members
		hkArray<Hand> hands;  // 58
	};
	static_assert(sizeof(hkbHandIkControlsModifier) == 0x68);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbHandIkModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandIkModifier };
		static constexpr auto VTABLE{ VTABLE::hkbHandIkModifier };

		struct Hand
		{
		public:
			// members
			hkVector4f    elbowAxisLS;              // 00 - default 0, 1, 0, 0
			hkVector4f    backHandNormalLS;         // 10 - default 0, 1, 0, 0
			hkVector4f    handOffsetLS;             // 20
			hkQuaternionf handOrientationOffsetLS;  // 30 - default 0, 0, 0, 1
			float         maxElbowAngleDegrees;     // 40 - default 180
			float         minElbowAngleDegrees;     // 44
			std::int16_t  shoulderIndex;            // 48 - default -1
			std::int16_t  shoulderSiblingIndex;     // 4A - default -1
			std::int16_t  elbowIndex;               // 4C - default -1
			std::int16_t  elbowSiblingIndex;        // 4E - default -1
			std::int16_t  wristIndex;               // 50 - default -1
			hkBool        enforceEndPosition;       // 52 - default true
			hkBool        enforceEndRotation;       // 53
			hkStringPtr   localFrameName;           // 58
		};
		static_assert(sizeof(Hand) == 0x60);

		// members
		hkArray<Hand>                                       hands;             // 58
		hkEnum<hkbBlendCurveUtils::BlendCurve, std::int8_t> fadeInOutCurve;    // 68
		hkArray<std::byte>                                  internalHandData;  // 70 - of what is not reflected
	};
	static_assert(sizeof(hkbHandIkModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbJigglerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbJigglerModifier };
		static constexpr auto VTABLE{ VTABLE::hkbJigglerModifier };

		enum class JiggleCoordinates : std::int8_t
		{
			kWorldCoordinates = 0,
			kModelCoordinates = 1
		};

		// members
		hkArray<hkbJigglerGroup*>              jigglerGroups;        // 58
		hkEnum<JiggleCoordinates, std::int8_t> jiggleCoordinates;    // 68
		hkArray<std::byte>                     currentVelocitiesWS;  // 70 - of what is not reflected
		hkArray<std::byte>                     currentPositions;     // 80 - of what is not reflected
		float                                  timeStep;             // 90
		hkBool                                 initNextModify;       // 94
	};
	static_assert(sizeof(hkbJigglerModifier) == 0x98);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbKeyframeBonesModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbKeyframeBonesModifier };
		static constexpr auto VTABLE{ VTABLE::hkbKeyframeBonesModifier };

		struct KeyframeInfo
		{
		public:
			// members
			hkVector4f    keyframedPosition;  // 00
			hkQuaternionf keyframedRotation;  // 10 - default 0, 0, 0, 1
			std::int16_t  boneIndex;          // 20 - default -1
			hkBool        isValid;            // 22
		};
		static_assert(sizeof(KeyframeInfo) == 0x30);

		// members
		hkArray<KeyframeInfo>       keyframeInfo;        // 58
		hkRefPtr<hkbBoneIndexArray> keyframedBonesList;  // 68
	};
	static_assert(sizeof(hkbKeyframeBonesModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbLookAtModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbLookAtModifier };
		static constexpr auto VTABLE{ VTABLE::hkbLookAtModifier };

		// members
		hkVector4f   targetWS;                 // 60
		hkVector4f   headForwardLS;            // 70 - default 0, 1, 0, 0
		hkVector4f   neckForwardLS;            // 80 - default 0, 1, 0, 0
		hkVector4f   neckRightLS;              // 90 - default 1, 0, 0, 0
		hkVector4f   eyePositionHS;            // A0
		float        newTargetGain;            // B0 - default 0.2
		float        onGain;                   // B4 - default 0.05
		float        offGain;                  // B8 - default 0.05
		float        limitAngleDegrees;        // BC - default 45
		float        limitAngleLeft;           // C0 - default 90
		float        limitAngleRight;          // C4 - default -90
		float        limitAngleUp;             // C8 - default 30
		float        limitAngleDown;           // CC - default -30
		std::int16_t headIndex;                // D0 - default -1
		std::int16_t neckIndex;                // D2 - default -1
		hkBool       isOn;                     // D4 - default true
		hkBool       individualLimitsOn;       // D5
		hkBool       isTargetInsideLimitCone;  // D6
		hkVector4f   lookAtLastTargetWS;       // E0
		float        lookAtWeight;             // F0
	};
	static_assert(sizeof(hkbLookAtModifier) == 0x100);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbMirrorModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbMirrorModifier };
		static constexpr auto VTABLE{ VTABLE::hkbMirrorModifier };

		// members
		hkBool isAdditive;  // 58
	};
	static_assert(sizeof(hkbMirrorModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbModifierList :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbModifierList };
		static constexpr auto VTABLE{ VTABLE::hkbModifierList };

		// members
		hkArray<hkbModifier*> modifiers;  // 58
	};
	static_assert(sizeof(hkbModifierList) == 0x68);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbMoveBoneAttachmentModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbMoveBoneAttachmentModifier };
		static constexpr auto VTABLE{ VTABLE::hkbMoveBoneAttachmentModifier };

		// members
		std::int32_t activateEventId;  // 58 - default -1
		hkStringPtr  attachment;       // 60
		hkStringPtr  localFrame;       // 68
	};
	static_assert(sizeof(hkbMoveBoneAttachmentModifier) == 0x70);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbMoveCharacterModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbMoveCharacterModifier };
		static constexpr auto VTABLE{ VTABLE::hkbMoveCharacterModifier };

		// members
		hkVector4f offsetPerSecondMS;    // 60
		float      timeSinceLastModify;  // 70
	};
	static_assert(sizeof(hkbMoveCharacterModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbPoweredRagdollControlsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPoweredRagdollControlsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbPoweredRagdollControlsModifier };

		// members
		hkbPoweredRagdollControlData controlData;             // 60
		hkRefPtr<hkbBoneIndexArray>  bones;                   // 80
		hkbWorldFromModelModeData    worldFromModelModeData;  // 88
		hkRefPtr<hkbBoneWeightArray> boneWeights;             // 90
		float                        animationBlendFraction;  // 98
	};
	static_assert(sizeof(hkbPoweredRagdollControlsModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbRigidBodyRagdollControlsModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRigidBodyRagdollControlsModifier };
		static constexpr auto VTABLE{ VTABLE::hkbRigidBodyRagdollControlsModifier };

		// members
		hkbRigidBodyRagdollControlData controlData;             // 60
		hkRefPtr<hkbBoneIndexArray>    bones;                   // A0
		float                          animationBlendFraction;  // A8
	};
	static_assert(sizeof(hkbRigidBodyRagdollControlsModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbRotateCharacterModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRotateCharacterModifier };
		static constexpr auto VTABLE{ VTABLE::hkbRotateCharacterModifier };

		// members
		float      degreesPerSecond;  // 58 - default 1
		float      speedMultiplier;   // 5C - default 1
		hkVector4f axisOfRotation;    // 60 - default 1, 0, 0, 0
		float      angle;             // 70
	};
	static_assert(sizeof(hkbRotateCharacterModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbSenseHandleModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSenseHandleModifier };
		static constexpr auto VTABLE{ VTABLE::hkbSenseHandleModifier };

		enum class SensingMode : std::int8_t
		{
			kNearbyRigidBodies = 0,
			kRigidBodiesOutsideThisCharacter = 1,
			kOtherCharacterRigidBodies = 2,
			kThisCharacterRigidBodies = 3,
			kGivenCharacterRigidBodies = 4,
			kGivenRigidBody = 5,
			kOtherCharacterSkeleton = 6,
			kThisCharacterSkeleton = 7,
			kGivenCharacterSkeleton = 8,
			kGivenLocalFrameGroup = 9
		};

		struct Range
		{
		public:
			// members
			hkbEventProperty event;         // 00
			float            minDistance;   // 10
			float            maxDistance;   // 14 - default 1
			hkBool           ignoreHandle;  // 18
		};
		static_assert(sizeof(Range) == 0x20);

		// members
		hkbHandle                        handle;                              // 58
		hkVector4f                       sensorLocalOffset;                   // 90
		hkArray<Range>                   ranges;                              // A0
		hkRefPtr<hkbHandle>              handleOut;                           // B0
		hkRefPtr<hkbHandle>              handleIn;                            // B8
		hkStringPtr                      localFrameName;                      // C0
		hkStringPtr                      sensorLocalFrameName;                // C8
		float                            minDistance;                         // D0
		float                            maxDistance;                         // D4 - default 1
		float                            distanceOut;                         // D8
		std::uint32_t                    collisionFilterInfo;                 // DC
		std::int16_t                     sensorRagdollBoneIndex;              // E0 - default -1
		std::int16_t                     sensorAnimationBoneIndex;            // E2 - default -1
		hkEnum<SensingMode, std::int8_t> sensingMode;                         // E4
		hkBool                           extrapolateSensorPosition;           // E5
		hkBool                           keepFirstSensedHandle;               // E6
		hkBool                           foundHandleOut;                      // E7
		float                            timeSinceLastModify;                 // E8
		std::int32_t                     rangeIndexForEventToSendNextUpdate;  // EC
	};
	static_assert(sizeof(hkbSenseHandleModifier) == 0xF0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbSequence :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSequence };
		static constexpr auto VTABLE{ VTABLE::hkbSequence };

		// members
		hkArray<hkbEventSequencedData*>        eventSequencedData;         // 58
		hkArray<hkbRealVariableSequencedData*> realVariableSequencedData;  // 68
		hkArray<hkbBoolVariableSequencedData*> boolVariableSequencedData;  // 78
		hkArray<hkbIntVariableSequencedData*>  intVariableSequencedData;   // 88
		std::int32_t                           enableEventId;              // 98 - default -1
		std::int32_t                           disableEventId;             // 9C - default -1
		hkRefPtr<hkbSequenceStringData>        stringData;                 // A0
		void*                                  variableIdMap;              // A8
		void*                                  eventIdMap;                 // B0
		hkArray<std::byte>                     nextSampleEvents;           // B8 - of what is not reflected
		hkArray<std::byte>                     nextSampleReals;            // C8 - of what is not reflected
		hkArray<std::byte>                     nextSampleBools;            // D8 - of what is not reflected
		hkArray<std::byte>                     nextSampleInts;             // E8 - of what is not reflected
		float                                  time;                       // F8
		hkBool                                 isEnabled;                  // FC
	};
	static_assert(sizeof(hkbSequence) == 0x100);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbSetWorldFromModelModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSetWorldFromModelModifier };
		static constexpr auto VTABLE{ VTABLE::hkbSetWorldFromModelModifier };

		// members
		hkVector4f    translation;     // 60
		hkQuaternionf rotation;        // 70 - default 0, 0, 0, 1
		hkBool        setTranslation;  // 80 - default true
		hkBool        setRotation;     // 81 - default true
	};
	static_assert(sizeof(hkbSetWorldFromModelModifier) == 0x90);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbStateDependentModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateDependentModifier };
		static constexpr auto VTABLE{ VTABLE::hkbStateDependentModifier };

		// members
		hkBool                applyModifierDuringTransition;  // 58
		hkArray<std::int32_t> stateIds;                       // 60
		hkRefPtr<hkbModifier> modifier;                       // 70
		hkBool                isActive;                       // 78
		hkbStateMachine*      stateMachine;                   // 80
	};
	static_assert(sizeof(hkbStateDependentModifier) == 0x88);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbTimerModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTimerModifier };
		static constexpr auto VTABLE{ VTABLE::hkbTimerModifier };

		// members
		float            alarmTimeSeconds;  // 58
		hkbEventProperty alarmEvent;        // 60
		float            secondsElapsed;    // 70
	};
	static_assert(sizeof(hkbTimerModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbTransformVectorModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTransformVectorModifier };
		static constexpr auto VTABLE{ VTABLE::hkbTransformVectorModifier };

		// members
		hkQuaternionf rotation;           // 60 - default 0, 0, 0, 1
		hkVector4f    translation;        // 70
		hkVector4f    vectorIn;           // 80
		hkVector4f    vectorOut;          // 90
		hkBool        rotateOnly;         // A0
		hkBool        inverse;            // A1
		hkBool        computeOnActivate;  // A2 - default true
		hkBool        computeOnModify;    // A3
	};
	static_assert(sizeof(hkbTransformVectorModifier) == 0xB0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) hkbTwistModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTwistModifier };
		static constexpr auto VTABLE{ VTABLE::hkbTwistModifier };

		enum class SetAngleMethod : std::int8_t
		{
			kLinear = 0,
			kRamped = 1
		};

		enum class RotationAxisCoordinates : std::int8_t
		{
			kModelCoordinates = 0,
			kParentCoordinates = 1,
			kLocalCoordinates = 2
		};

		// members
		hkVector4f                                   axisOfRotation;           // 60 - default 1, 0, 0, 0
		float                                        twistAngle;               // 70
		std::int16_t                                 startBoneIndex;           // 74 - default -1
		std::int16_t                                 endBoneIndex;             // 76 - default -1
		hkEnum<SetAngleMethod, std::int8_t>          setAngleMethod;           // 78
		hkEnum<RotationAxisCoordinates, std::int8_t> rotationAxisCoordinates;  // 79
		hkBool                                       isAdditive;               // 7A - default true
		hkArray<std::byte>                           boneChainIndices;         // 80 - of what is not reflected
		hkArray<std::byte>                           parentBoneIndices;        // 90 - of what is not reflected
	};
	static_assert(sizeof(hkbTwistModifier) == 0xA0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSAlignBoneModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAlignBoneModifier };
		static constexpr auto VTABLE{ VTABLE::BSAlignBoneModifier };

		enum class Context : std::int8_t
		{
			kNone = 0,
			kWeaponGrip = 1
		};

		// members
		hkEnum<Context, std::int8_t> context;                  // 58
		std::int16_t                 boneIndex;                // 5A - default -1
		hkStringPtr                  targetName;               // 60
		hkBool                       rotation;                 // 68 - default true
		hkBool                       translation;              // 69 - default true
		hkBool                       mirrored;                 // 6A
		std::int16_t                 weaponBoneIndex;          // 6C - default -1
		std::int16_t                 weaponMirroredBoneIndex;  // 6E - default -1
		hkBool                       debugVisuals;             // 70
		hkBool                       debugMode;                // 71
		hkVector4f                   debugTargetLocation;      // 80
		hkQuaternionf                debugTargetRotation;      // 90
		hkBool                       hasTarget;                // A0
		hkQsTransformf               targetMS;                 // B0
	};
	static_assert(sizeof(BSAlignBoneModifier) == 0xE0);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSAssignVariablesModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAssignVariablesModifier };
		static constexpr auto VTABLE{ VTABLE::BSAssignVariablesModifier };

		// members
		float        floatVariable1;   // 58
		float        floatValue1;      // 5C
		float        floatVariable2;   // 60
		float        floatValue2;      // 64
		float        floatVariable3;   // 68
		float        floatValue3;      // 6C
		float        floatVariable4;   // 70
		float        floatValue4;      // 74
		float        floatVariable5;   // 78
		float        floatValue5;      // 7C
		float        floatVariable6;   // 80
		float        floatValue6;      // 84
		float        floatVariable7;   // 88
		float        floatValue7;      // 8C
		float        floatVariable8;   // 90
		float        floatValue8;      // 94
		float        floatVariable9;   // 98
		float        floatValue9;      // 9C
		float        floatVariable10;  // A0
		float        floatValue10;     // A4
		float        floatVariable11;  // A8
		float        floatValue11;     // AC
		float        floatVariable12;  // B0
		float        floatValue12;     // B4
		float        floatVariable13;  // B8
		float        floatValue13;     // BC
		float        floatVariable14;  // C0
		float        floatValue14;     // C4
		float        floatVariable15;  // C8
		float        floatValue15;     // CC
		float        floatVariable16;  // D0
		float        floatValue16;     // D4
		float        floatVariable17;  // D8
		float        floatValue17;     // DC
		float        floatVariable18;  // E0
		float        floatValue18;     // E4
		float        floatVariable19;  // E8
		float        floatValue19;     // EC
		float        floatVariable20;  // F0
		float        floatValue20;     // F4
		std::int32_t intVariable1;     // F8
		std::int32_t intValue1;        // FC
		std::int32_t intVariable2;     // 100
		std::int32_t intValue2;        // 104
		std::int32_t intVariable3;     // 108
		std::int32_t intValue3;        // 10C
		std::int32_t intVariable4;     // 110
		std::int32_t intValue4;        // 114
	};
	static_assert(sizeof(BSAssignVariablesModifier) == 0x118);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSDirectAtCapturePoseModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDirectAtCapturePoseModifier };
		static constexpr auto VTABLE{ VTABLE::BSDirectAtCapturePoseModifier };

		// members
		std::int32_t capturePoseEventId;     // 58 - default -1
		hkBool       capturePoseOnActivate;  // 5C
		hkBool       capturePose;            // 5D
	};
	static_assert(sizeof(BSDirectAtCapturePoseModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSLimbCycleModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLimbCycleModifier };
		static constexpr auto VTABLE{ VTABLE::BSLimbCycleModifier };

		// members
		hkRefPtr<hkbBoneIndexArray> limbBoneIndexA;   // 58
		hkbEventProperty            eventCycleLeft;   // 60
		hkbEventProperty            eventCycleRight;  // 70
		hkbEventProperty            eventCycleReset;  // 80
		hkArray<std::byte>          boneChainIndexA;  // 90 - of what is not reflected
		std::int16_t                iFrontIndex;      // A0
	};
	static_assert(sizeof(BSLimbCycleModifier) == 0xA8);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSLimbIKModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLimbIKModifier };
		static constexpr auto VTABLE{ VTABLE::BSLimbIKModifier };

		// members
		float        limitAngleDegrees;  // 58 - default 90
		float        currentAngle;       // 5C
		std::int16_t startBoneIndex;     // 60 - default -1
		std::int16_t endBoneIndex;       // 62 - default -1
		float        gain;               // 64 - default 0.5
		float        boneRadius;         // 68 - default 0.8
		float        castOffset;         // 6C - default 3
		float        timeStep;           // 70
		void*        pSkeletonMemory;    // 78
	};
	static_assert(sizeof(BSLimbIKModifier) == 0x80);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSLookAtCapturePoseModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLookAtCapturePoseModifier };
		static constexpr auto VTABLE{ VTABLE::BSLookAtCapturePoseModifier };

		// members
		std::int32_t capturePoseEventId;     // 58 - default -1
		hkBool       capturePoseOnActivate;  // 5C
		hkBool       capturePose;            // 5D
	};
	static_assert(sizeof(BSLookAtCapturePoseModifier) == 0x60);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSRandomAlarmModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRandomAlarmModifier };
		static constexpr auto VTABLE{ VTABLE::BSRandomAlarmModifier };

		// members
		float            alarmTimeSecondsMin;  // 58
		float            alarmTimeSecondsMax;  // 5C - default 1
		hkbEventProperty alarmEvent;           // 60
		hkBool           resetAlarm;           // 70
		float            secondsRemaining;     // 74
	};
	static_assert(sizeof(BSRandomAlarmModifier) == 0x78);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSReverseSpineTwistModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSReverseSpineTwistModifier };
		static constexpr auto VTABLE{ VTABLE::BSReverseSpineTwistModifier };

		// members
		hkBool             isAdditive;                 // 58 - default true
		std::int16_t       COMIndex;                   // 5A - default -1
		std::int16_t       bone0Index;                 // 5C - default -1
		hkVector4f         bone0Translate;             // 60
		hkQuaternionf      bone0Rotate;                // 70 - default 0, 0, 0, 1
		std::int16_t       bone1Index;                 // 80 - default -1
		hkVector4f         bone1Translate;             // 90
		hkQuaternionf      bone1Rotate;                // A0 - default 0, 0, 0, 1
		std::int16_t       bone2Index;                 // B0 - default -1
		float              runSpeed;                   // B4 - default 400
		float              walkSpeed;                  // B8 - default 80
		float              maxZRotationRun;            // BC - default 30
		float              maxZRotationWalk;           // C0 - default 30
		float              maxTurnDeltaRun;            // C4 - default 90
		float              maxTurnDeltaWalk;           // C8 - default 90
		float              IN_Speed;                   // CC
		BSSpringState      springZ;                    // D0
		hkArray<std::byte> parentOfBone0ToCOMIndices;  // E8 - of what is not reflected
	};
	static_assert(sizeof(BSReverseSpineTwistModifier) == 0x100);

	/**
	 * A hkbModifier of the engine's.
	 */
	class __declspec(novtable) BSRootTwistModifier :
		public hkbModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRootTwistModifier };
		static constexpr auto VTABLE{ VTABLE::BSRootTwistModifier };

		enum class SetTwistMethod : std::int8_t
		{
			kAngleDegrees = 0,
			kDirection = 1
		};

		// members
		float                               rootTwistAngle;      // 58
		hkEnum<SetTwistMethod, std::int8_t> twistType;           // 5C
		hkQsTransformf                      calculatedRotation;  // 60
	};
	static_assert(sizeof(BSRootTwistModifier) == 0x90);

	/**
	 * A hkbStateListener of the engine's.
	 */
	class __declspec(novtable) BSIStateManagerModifier::BSIStateManagerStateListener :
		public hkbStateListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIStateManagerModifier__BSIStateManagerStateListener };
		static constexpr auto VTABLE{ VTABLE::BSIStateManagerModifier__BSIStateManagerStateListener };

		// members
		void* pStateManager;  // 10
	};
	static_assert(sizeof(BSIStateManagerModifier::BSIStateManagerStateListener) == 0x18);
}
