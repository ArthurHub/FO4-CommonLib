#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/Actor.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/Detection.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/Movement.h"
#include "RE/Bethesda/Projectiles.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	enum class PLAYER_ACTION : std::int32_t;

	class ActorKnowledge;
	class BGSActionData;
	class BSNavmesh;
	class Crime;
	class DialogueItem;
	class IAIWorldLocation;
	class NiBillboardNode;
	class PathingRequest;
	class QueuedDialogueType;
	class StandardDetectionListener;

	struct GunStateData
	{
	public:
		// members
		bhkCollisionQueryResultHandle collisionRequest;          // 00
		AITimer                       updateTimer;               // 08
		AITimeStamp                   gunStateChangedTimeStamp;  // 10
	};
	static_assert(sizeof(GunStateData) == 0x18);

	class BGSAnimationSequencer
	{
	public:
		// members
		std::uint32_t                             numSequences;  // 00
		BSTHashMap<BSFixedString, BGSActionData*> actions;       // 08
	};
	static_assert(sizeof(BGSAnimationSequencer) == 0x38);

	struct ActorMovementData
	{
	public:
		// members
		MovementData              handlerData;  // 00
		MovementTweenerOutputData tweenerData;  // 30
	};
	static_assert(sizeof(ActorMovementData) == 0x50);

	struct ReanimateData
	{
	public:
		// members
		ActorHandle caster;          // 00
		MagicItem*  reanimateSpell;  // 08
	};
	static_assert(sizeof(ReanimateData) == 0x10);

	// What an AIProcess has only for a nearby actor, whose AI runs in full (AIProcess::high). The same on VR and every
	// flat version. The engine makes and destroys it: read it through AIProcess, and don't keep the pointer.
	struct HighProcessData
	{
	public:
		using FADE_STATE = AIProcess::FADE_STATE;

		enum class VOICE_STATE : std::uint32_t
		{
			kNone = 0,
			kRequest = 1,
			kStart = 2,
			kContinue = 3,
			kPrecast = 4,
			kPostcast = 5,
			kFail = 6
		};

		enum class BUMP_TYPE : std::int32_t
		{
			kNone = -1,
			kSmall = 0,
			kBig = 1
		};

		// members
		void*                                                              nonMorphChannelsInstance;       // 000 - NonMorphFaceManagement::InstanceData
		GunStateData                                                       gunState;                       // 008
		BSTSmallArray<IDLE_REPLAY_DELAY, 1>                                replayDelay;                    // 020
		VOICE_STATE                                                        voiceState;                     // 040
		TESShout*                                                          currentShout;                   // 048
		std::int32_t                                                       currentShoutVariation;          // 050
		float                                                              voiceTimeElapsed;               // 054
		float                                                              voiceRecoveryTime;              // 058
		float                                                              healthRegenDelay;               // 05C
		float                                                              conditionRegenDelay;            // 060
		float                                                              staminaRegenDelay;              // 064
		float                                                              apRegenDelay;                   // 068
		float                                                              radsRegenDelay;                 // 06C
		const IAIWorldLocation*                                            sandBoxLocation;                // 070
		BSTArray<ActorHandle>                                              lastSpokenToArray;              // 078
		BGSAnimationSequencer                                              animSequencer;                  // 090
		NiPoint3                                                           pathingCurrentMovementSpeed;    // 0C8
		NiPoint3                                                           pathingCurrentRotationSpeed;    // 0D4
		NiPoint3                                                           pathingDesiredPosition;         // 0E0
		NiPoint3                                                           pathingDesiredOrientation;      // 0EC
		NiPoint3                                                           pathingDesiredMovementSpeed;    // 0F8
		NiPoint3                                                           pathingDesiredRotationSpeed;    // 104
		MovementLargeDelta::IdleSelectionData                              pathingIdleSelectionEnums;      // 110
		ActorMovementData                                                  movementOutput;                 // 120
		float                                                              motionFeedbackTimer;            // 170
		float                                                              lastBumpDirection;              // 174
		ObjectRefHandle                                                    lastExtDoorActivated;           // 178
		float                                                              activationHeight;               // 17C
		ReanimateData                                                      myReanimateData;                // 180
		std::uint32_t                                                      CRCA[3];                        // 190
		Movement::TypeData                                                 currentMovementType;            // 1A0
		FADE_STATE                                                         fadeState;                      // 220
		float                                                              fadeAlpha;                      // 224
		TESObjectREFR*                                                     teleportFadeRef;                // 228
		float                                                              elevatorFadeTimer;              // 230
		ObjectRefHandle                                                    headTrackingTargets[6];         // 234 - by AIProcess::HEAD_TRACK_TYPE
		bool                                                               headTrackingTargetFlags[6];     // 24C - the highest one set is in force
		float                                                              headTrackTargetTimer;           // 254
		NiPoint3                                                           headTrackTargetOffset;          // 258
		float                                                              headTrackHoldOffsetHoldTimer;   // 264
		float                                                              headTrackTargetOffsetTimer;     // 268
		std::uint32_t                                                      eyeTrackHandle;                 // 26C
		ObjectRefHandle                                                    lastTarget;                     // 270
		ObjectRefHandle                                                    pathLookAtTarget;               // 274
		BSPathingLocation                                                  cachedPathingLocation;          // 278
		BSNavmesh*                                                         cachedPathingLocationNavmesh;   // 2A8
		BSSpinLock                                                         cachedPathingLocationLock;      // 2B0
		float                                                              prevTailPitchChange;            // 2B8
		float                                                              cachedActorHeight;              // 2BC
		AITimeStamp                                                        bumpTimer;                      // 2C0
		AITimeStamp                                                        bumpReactionTimer;              // 2C4
		BUMP_TYPE                                                          bumped;                         // 2C8
		float                                                              takeBackTimer;                  // 2CC
		AvoidAreaStruct*                                                   avoidAreas;                     // 2D0
		float                                                              avoidWaitTimer;                 // 2D8
		PLAYER_ACTION                                                      playerActionReactionType;       // 2DC
		BSFixedStringCS                                                    strVoiceSubtitle;               // 2E0
		BSTArray<BSTTuple<std::uint32_t, NiPointer<ActorKnowledge>>>       knowledgeArray;                 // 2E8 - what it knows of other actors, sorted by their form ID
		BSReadWriteLock                                                    knowledgeLock;                  // 300
		BSTArray<QueuedDialogueType*>                                      queueofGreetingsArray;          // 308
		NiPointer<BGSAttackData>                                           attackData;                     // 320
		NiPoint3                                                           locationOffsetByWaterPoint;     // 328
		BGSSoundOutput*                                                    outputModel;                    // 338
		std::uint32_t                                                      activateTopicID;                // 340
		float                                                              distanceSqFromPlayer;           // 344
		NiPoint3                                                           deathForceDirection;            // 348
		float                                                              deathForce;                     // 354
		float                                                              staggerDirection;               // 358
		float                                                              staggerMagnitude;               // 35C
		float                                                              lastAngleToCamera;              // 360
		float                                                              talkTimer;                      // 364
		float                                                              detectListTimer;                // 368
		float                                                              idleChatterTimer;               // 36C
		float                                                              clearTalkToListTimer;           // 370
		float                                                              maxAlpha;                       // 374
		float                                                              packageEvalTimer;               // 378
		float                                                              useItemTimer;                   // 37C
		float                                                              procedureEvalTimer;             // 380
		float                                                              checkToTalkTimer;               // 384
		std::uint32_t                                                      randomEventID;                  // 388
		NiNode*                                                            node;                           // 390
		float                                                              delayTimer;                     // 398
		float                                                              distanceMoved;                  // 39C
		float                                                              turnTime;                       // 3A0
		float                                                              evaluateAcquireTimer;           // 3A4
		std::int16_t                                                       lastDetection;                  // 3A8
		NiPoint3                                                           leftWeaponLastPos;              // 3AC
		NiPoint3                                                           rightWeaponLastPos;             // 3B8
		ObjectRefHandle                                                    greetActor;                     // 3C4
		float                                                              soundDelay;                     // 3C8
		BSSoundHandle                                                      soundHandle[2];                 // 3CC
		float                                                              greetingTimer;                  // 3DC
		float                                                              exclusiveTimer;                 // 3E0
		float                                                              idleTimer;                      // 3E4
		float                                                              detectGreetTimer;               // 3E8
		float                                                              breathTimer;                    // 3EC
		float                                                              voiceTimer;                     // 3F0
		float                                                              dyingTimer;                     // 3F4
		float                                                              awarePlayerTimer;               // 3F8
		float                                                              helloTimer;                     // 3FC
		TESTopicInfo*                                                      lastGreeting;                   // 400
		TESTopicInfo*                                                      nextGreeting;                   // 408
		TESIdleForm*                                                       idleToPlay;                     // 410
		TESIdleForm*                                                       talkIdle;                       // 418
		BSFixedString                                                      loadingDynamicIdleFilename;     // 420
		ObjectRefHandle                                                    idleTarget;                     // 428
		TESPackage*                                                        commandPackage;                 // 430
		DialogueItem*                                                      greetTopic;                     // 438
		ActorHandle                                                        dialogTarget;                   // 440
		void*                                                              faceGenGeomHandle;              // 448
		float                                                              scriptPackageEndTime;           // 450
		const ActorValueInfo*                                              lastCrippleValue;               // 458
		float                                                              healthBarAlphaValue;            // 460
		NiPointer<NiBillboardNode>                                         healthBarNode;                  // 468
		float                                                              actorHealthPercentage;          // 470
		float                                                              healthBarEmittanceValue;        // 474
		std::int32_t                                                       numberGuardsPursuing;           // 478
		float                                                              reEquipArmorTimer;              // 47C
		BSSimpleList<SpellItem*>*                                          leveledSpellList;               // 480
		float                                                              detectionModifier;              // 488 - nothing but the save reads it, on VR and flat
		float                                                              detectionModifierTimer;         // 48C
		float                                                              lightLevel;                     // 490 - AIProcess::GetActorLightLevel
		float                                                              sceneHeadTrackTimer;            // 494
		float                                                              pCapVoiceFailsafeTimer;         // 498
		AITimeStamp                                                        lightLevelTimeStamp;            // 49C
		void*                                                              lipSynchAnim;                   // 4A0
		float                                                              lipTime;                        // 4A8
		float                                                              activateDoorFailedTimer;        // 4AC
		std::uint32_t                                                      detectionCounter;               // 4B0
		DetectionEvent*                                                    actorsGeneratedDetectionEvent;  // 4B8 - AIProcess::GetActorsDetectionEvent
		NiPointer<StandardDetectionListener>                               detectionListener;              // 4C0
		AITimer                                                            updateDetectionTimer;           // 4C8
		BSTSmartPointer<PathingRequest>                                    pathingRequest;                 // 4D0
		BSTSmallArray<DEFAULT_OBJECT, 2>                                   queuedActions;                  // 4D8
		BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment> queuedAdjustments;              // 4F0
		BSTArray<AnimationSpeedInformationTypes::AnimationStateAdjustment> lastQueuedAdjustments;          // 508
		NiPoint3                                                           animationDelta;                 // 520
		NiPoint3                                                           animationAngleMod;              // 52C
		float                                                              animationUpdateDeltaTime;       // 538
		float                                                              absorbVisualTimer;              // 53C
		float                                                              hitReactionTimer;               // 540
		float                                                              holdFaceTimer;                  // 544
		float                                                              tryTalkIdleTimer;               // 548
		std::uint16_t                                                      tryTalk;                        // 54C
		Crime*                                                             crimeToReactTo;                 // 550
		std::uint8_t                                                       lastTurnDir;                    // 558
		std::uint8_t                                                       lastTurn;                       // 559
		std::uint8_t                                                       tracerCounter;                  // 55A
		COMMAND_TYPE                                                       commandType;                    // 55C
		TESForm*                                                           retrieveTarget;                 // 560
		ActorHandle                                                        queuedDialogueTarget;           // 568
		bool                                                               processGreetSayTo;              // 56C
		bool                                                               checkDeadTalk;                  // 56D
		bool                                                               skippedUpdate;                  // 56E
		bool                                                               automaticFireAtLeastOne;        // 56F
		bool                                                               greetingFlag;                   // 570
		bool                                                               pickNewIdle;                    // 571
		bool                                                               skipVoiceEndIdleStop;           // 572
		bool                                                               weaponAlertDrawn;               // 573
		bool                                                               dialoguewithPlayer;             // 574
		bool                                                               inCommandState;                 // 575
		bool                                                               inWorkShopCommandState;         // 576
		bool                                                               continuingPackageforPC;         // 577
		bool                                                               activateAnim;                   // 578
		bool                                                               stop;                           // 579
		bool                                                               unequippedArmorToSwim;          // 57A
		bool                                                               allowForceReadyWeapon;          // 57B
		bool                                                               activateReady;                  // 57C
		bool                                                               dualCasting;                    // 57D
		bool                                                               plantedExplosive;               // 57E
		bool                                                               approachingAutoTeleportDoor;    // 57F
		bool                                                               allowDeathForce;                // 580
		bool                                                               arrested;                       // 581
		bool                                                               forceGreeting;                  // 582
		bool                                                               queuedActivation;               // 583
		bool                                                               isDoingSayTo;                   // 584
		bool                                                               hiding;                         // 585
		bool                                                               stopShoutAudioManually;         // 586
		bool                                                               farGeometry;                    // 587
		bool                                                               procedureDoesEquip;             // 588
		bool                                                               forceRotate;                    // 589
		bool                                                               speakingDeathLine;              // 58A
		bool                                                               fistsDrawn;                     // 58B
		bool                                                               freezeGraphLocomotionChannels;  // 58C
		bool                                                               freezeGraphLocomotionEvents;    // 58D
		bool                                                               lastGraphAllowRotation;         // 58E
		bool                                                               lastGraphDriven;                // 58F
		bool                                                               activateDoor;                   // 590
		bool                                                               startedDialogue;                // 591
		bool                                                               startingAggroRadius;            // 592
		bool                                                               playerActivated;                // 593
		bool                                                               itemEquipQueued;                // 594
		bool                                                               doingCommand;                   // 595
		bool                                                               pCapLineFired;                  // 596
		bool                                                               updateMovementTypeCacheQueued;  // 597
		bool                                                               hasGreetingIdleChatterTicket;   // 598
		bool                                                               processingForceEquip;           // 599
		bool                                                               pCapLinePlaying;                // 59A
		bool                                                               faceGenLoadPending;             // 59B
		bool                                                               donotInterruptAnimation;        // 59C
		bool                                                               dialogueInterruptQueued;        // 59D
		bool                                                               pCapLineFailed;                 // 59E
		bool                                                               pathingRequestQuickTurn;        // 59F
	};
	static_assert(offsetof(HighProcessData, cachedPathingLocation) == 0x278);
	static_assert(offsetof(HighProcessData, staggerDirection) == 0x358);
	static_assert(offsetof(HighProcessData, lightLevel) == 0x490);
	static_assert(offsetof(HighProcessData, actorsGeneratedDetectionEvent) == 0x4B8);
	static_assert(offsetof(HighProcessData, commandType) == 0x55C);
	static_assert(sizeof(HighProcessData) == 0x5A0);

	// The eyes of the faces the game animates, each by a handle its actor's HighProcessData holds.
	namespace EyeTrackingService
	{

		/**
		 * Has the eyes of a tracked face look at a_target; null for nothing in particular. a_handle is HighProcessData's
		 * eyeTrackHandle. Any thread may call it.
		 */
		inline void ChangeEyeTarget(std::uint32_t a_handle, const NiPointer<NiAVObject>& a_target)
		{
			using func_t = decltype(&ChangeEyeTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(740637, 2219238) };  // VR: checked
			return func(a_handle, a_target);
		}

		/**
		 * Keeps the eyes on their target for a_seconds, as while the actor speaks. Any thread may call it.
		 */
		inline void TrackTargetFor(std::uint32_t a_handle, float a_seconds)
		{
			using func_t = decltype(&TrackTargetFor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1137752, 2219240) };  // VR: checked
			return func(a_handle, a_seconds);
		}

		/**
		 * One frame of every tracked face's eyes. The game calls it; hook it to turn the eyes after it.
		 */
		inline void UpdateEyeTracking(float a_delta)
		{
			using func_t = decltype(&UpdateEyeTracking);
			static REL::Relocation<func_t> func{ REL::RelocationID(1217611, 2219241) };  // VR: checked
			return func(a_delta);
		}
	}
}
