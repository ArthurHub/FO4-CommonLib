#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/IPipelineStageInterface.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSPathingLockData;
	class BSPathingRequest;
	class BSPathingSolution;

	class Actor;
	class BSActorPathingMessageQueue;
	class IMovementControllerRegisterInterface;
	struct IMovementState;
	class NiAVObject;

	/**
	 * A BSIntrusiveRefCounted of the engine's.
	 */
	class __declspec(novtable) MovementAgent :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementAgent };
		static constexpr auto VTABLE{ VTABLE::MovementAgent };

		// add
		virtual ~MovementAgent();                 // 00
		virtual void GetAgentType();              // 01 - PDB: MovementHandlerAgentAnimationDriven::GetAgentType(void)
		virtual void Unk_02();                    // 02
		virtual void Unk_03();                    // 03
		virtual void RegisterWithController();    // 04 - PDB: MovementHandlerAgentPlayerControls::RegisterWithController(IMovementControllerRegisterInterface&)
		virtual void Unk_05();                    // 05
		virtual void Activate();                  // 06 - PDB: MovementHandlerAgentAnimationDriven::Activate(void)
		virtual void Init();                      // 07 - PDB: MovementHandlerAgentPlayerControls::Init(BSPathingStreamRead&)
		virtual void Unk_08();                    // 08
		virtual void Deactivate();                // 09 - PDB: MovementHandlerAgentAnimationDriven::Deactivate(void)
		virtual void UnregisterWithController();  // 0A - PDB: MovementHandlerAgentPlayerControls::UnregisterWithController(void)
		virtual void SaveGame();                  // 0B - PDB: MovementHandlerAgentAnimationDriven::SaveGame(BSPathingStreamWrite&)
		virtual void LoadGame();                  // 0C - PDB: MovementHandlerAgentAnimationDriven::LoadGame(BSPathingStreamRead&)
		virtual void FinishLoadGame();            // 0D

		// members
		std::uint32_t   pad0C;          // 0C
		IMovementState* movementState;  // 10 - its controller
	};
	static_assert(sizeof(MovementAgent) == 0x18);

	/**
	 * A MovementAgent of the engine's. It adds no fields to MovementAgent.
	 */
	class __declspec(novtable) MovementHandlerAgent :
		public MovementAgent,         // 00
		public IMovementHandlerAgent  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgent };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgent };
	};
	static_assert(sizeof(MovementHandlerAgent) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentAngleGain :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentAngleGain };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentAngleGain };
	};
	static_assert(sizeof(MovementHandlerAgentAngleGain) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentAnglePassThrough :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentAnglePassThrough };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentAnglePassThrough };
	};
	static_assert(sizeof(MovementHandlerAgentAnglePassThrough) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's.
	 */
	class __declspec(novtable) MovementHandlerAgentAnimationDriven :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentAnimationDriven };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentAnimationDriven };

		// members
		std::uint8_t                          state[0x38];        // 20 - what the animation asked for
		IMovementControllerRegisterInterface* registerInterface;  // 58
		ObjectRefHandle                       ref;                // 60
	};
	static_assert(sizeof(MovementHandlerAgentAnimationDriven) == 0x68);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentDirectionPassThrough :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentDirectionPassThrough };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentDirectionPassThrough };
	};
	static_assert(sizeof(MovementHandlerAgentDirectionPassThrough) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's.
	 */
	class __declspec(novtable) MovementHandlerAgentGraphDrivenAnimationDriven :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentGraphDrivenAnimationDriven };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentGraphDrivenAnimationDriven };

		// members
		std::uint64_t                         unk20;              // 20
		IMovementControllerRegisterInterface* registerInterface;  // 28
		ObjectRefHandle                       ref;                // 30
	};
	static_assert(sizeof(MovementHandlerAgentGraphDrivenAnimationDriven) == 0x38);

	/**
	 * A MovementHandlerAgent of the engine's.
	 */
	class __declspec(novtable) MovementHandlerAgentPlayerControls :
		public MovementHandlerAgent,         // 00
		public IMovementSetPlayerControls,   // 20
		public IMovementQueryDesiredDeltas,  // 28
		public IMovementTweenerAgent         // 30
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentPlayerControls };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentPlayerControls };

		// members
		std::uint8_t                          lastIdleSelection[0x10];       // 38
		float                                 lastSelectedIdleToDirection;   // 48
		float                                 currentFrameToDirection;       // 4C
		float                                 newIdleSelectionDelay;         // 50
		float                                 disableLargeDeltaTimer;        // 54
		IMovementControllerRegisterInterface* registerInterface;             // 58
		BSReadWriteLock                       lock;                          // 60
		std::uint32_t                         inputType;                     // 68
		std::uint32_t                         unk6C;                         // 6C
		bool                                  dampenOutput;                  // 70
		float                                 dampenAccelerationMultiplier;  // 74
		std::uint32_t                         unk78;                         // 78
		float                                 dampenTimeReducedTime;         // 7C
		std::uint32_t                         unk80;                         // 80
		float                                 timeUntilRun;                  // 84
		float                                 timeSinceRun;                  // 88
		bool                                  waitingForAnimation;           // 8C
		bool                                  largeDeltaAnimationFailed;     // 8D
	};
	static_assert(sizeof(MovementHandlerAgentPlayerControls) == 0x90);

	/**
	 * A MovementHandlerAgent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) MovementHandlerAgentPlayerControlsActionTrigger :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentPlayerControlsActionTrigger };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentPlayerControlsActionTrigger };

		// members
		std::uint8_t unk20[0x8];  // 20
	};
	static_assert(sizeof(MovementHandlerAgentPlayerControlsActionTrigger) == 0x28);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentSpeedPassThrough :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentSpeedPassThrough };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentSpeedPassThrough };
	};
	static_assert(sizeof(MovementHandlerAgentSpeedPassThrough) == 0x20);

	/**
	 * A MovementHandlerAgent of the engine's.
	 */
	class __declspec(novtable) MovementHandlerAgentSprintActionTrigger :
		public MovementHandlerAgent,  // 00
		public IMovementSetSprinting  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentSprintActionTrigger };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentSprintActionTrigger };

		// members
		std::uint32_t                         myID;               // 28
		ActorHandle                           actor;              // 2C
		IMovementControllerRegisterInterface* registerInterface;  // 30
		std::uint32_t                         state;              // 38 - 1: active
		bool                                  wantSprinting;      // 3C
		bool                                  crippled;           // 3D
	};
	static_assert(sizeof(MovementHandlerAgentSprintActionTrigger) == 0x40);

	/**
	 * A MovementHandlerAgent of the engine's.
	 */
	class __declspec(novtable) MovementHandlerAgentStairsHelper :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentStairsHelper };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentStairsHelper };

		// members
		std::uint64_t                         unk20;              // 20
		IMovementControllerRegisterInterface* registerInterface;  // 28
	};
	static_assert(sizeof(MovementHandlerAgentStairsHelper) == 0x30);

	/**
	 * A MovementAgent of the engine's.
	 */
	class __declspec(novtable) MovementHandlerAgentStandard :
		public MovementAgent,          // 00
		public IMovementHandlerAgent,  // 18
		public IMovementTweenerAgent   // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentStandard };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentStandard };

		// members
		std::uint64_t                         unk28;                  // 28
		std::uint8_t                          idleSelection[0x10];    // 30
		NiPoint3A                             lastPositionDelta;      // 40
		NiPoint3A                             lastRotationDelta;      // 50
		NiPoint3A                             lastRequestedVelocity;  // 60
		std::uint32_t                         state;                  // 70
		bool                                  useRequestedMovement;   // 74
		std::uint64_t                         unk78;                  // 78
		IMovementControllerRegisterInterface* registerInterface;      // 80
		std::uint64_t                         unk88;                  // 88
	};
	static_assert(sizeof(MovementHandlerAgentStandard) == 0x90);

	/**
	 * A MovementHandlerAgent of the engine's. It adds no fields to MovementHandlerAgent.
	 */
	class __declspec(novtable) MovementHandlerAgentStrafing :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentStrafing };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentStrafing };
	};
	static_assert(sizeof(MovementHandlerAgentStrafing) == 0x20);

	/**
	 * A MovementAgent of the engine's. It adds no fields to MovementAgent.
	 */
	class __declspec(novtable) MovementPathManagerAgent :
		public MovementAgent,             // 00
		public IMovementPathManagerAgent  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerAgent };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerAgent };
	};
	static_assert(sizeof(MovementPathManagerAgent) == 0x20);

	/**
	 * A MovementPathManagerAgent of the engine's.
	 */
	class __declspec(novtable) MovementPathManagerAgentAvoidBox :
		public MovementPathManagerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerAgentAvoidBox };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerAgentAvoidBox };

		// members
		std::uint32_t                         myID;                    // 20
		IMovementControllerRegisterInterface* registerInterface;       // 28
		std::uint32_t                         state;                   // 30
		float                                 normalizedDeceleration;  // 34
		std::uint8_t                          avoidBoxQuery[0x40];     // 38 - the place, the direction and the size of the box
		std::uint8_t                          avoidBoxResult[0x18];    // 78
		BSReadWriteLock                       lock;                    // 90
		BSTSmartPointer<BSPathingDoor>        lastDoor;                // 98
		BSTSmartPointer<BSPathingLockData>    lockData;                // A0
		BSTSmartPointer<BSPathingSolution>    path;                    // A8
		bool                                  canOpenDoors;            // B0
	};
	static_assert(sizeof(MovementPathManagerAgentAvoidBox) == 0xB8);

	/**
	 * A MovementPathManagerAgent of the engine's.
	 */
	class __declspec(novtable) MovementPathManagerAgentLoadedAreaMonitor :
		public MovementPathManagerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerAgentLoadedAreaMonitor };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerAgentLoadedAreaMonitor };

		// members
		std::uint32_t                      myID;     // 20
		BSTSmartPointer<BSPathingRequest>  request;  // 28
		BSTSmartPointer<BSPathingSolution> path;     // 30
	};
	static_assert(sizeof(MovementPathManagerAgentLoadedAreaMonitor) == 0x38);

	/**
	 * A MovementPathManagerAgent of the engine's.
	 */
	class __declspec(novtable) MovementPathManagerAgentStaticAvoider :
		public MovementPathManagerAgent,     // 00
		public IMovementQueryStaticAvoider,  // 20
		public IMovementSetStaticAvoider     // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPathManagerAgentStaticAvoider };
		static constexpr auto VTABLE{ VTABLE::MovementPathManagerAgentStaticAvoider };

		/**
		 * How far the actor stays behind what was asked of it, over the last few seconds.
		 */
		struct ErrorTracker
		{
		public:
			struct Frame
			{
			public:
				// members
				NiPoint3 predictedLocation;      // 00
				NiPoint3 actualLocation;         // 0C
				NiPoint3 predictedDisplacement;  // 18
				NiPoint3 actualDisplacement;     // 24
				float    frameDelta;             // 30
			};
			static_assert(sizeof(Frame) == 0x34);

			// members
			BSTArray<Frame> frames;                      // 00 - a ring
			float           timeWindow;                  // 18 - in seconds, at least 2
			float           totalTime;                   // 1C
			float           totalError;                  // 20
			float           totalErrorXY;                // 24
			float           totalPredictedDisplacement;  // 28
			float           totalActualDisplacement;     // 2C
			std::uint16_t   frameCount;                  // 30
			std::uint16_t   currentIndex;                // 32
			bool            hasWrapped;                  // 34
		};
		static_assert(sizeof(ErrorTracker) == 0x38);

		// members
		std::uint32_t                         myID;                    // 30
		IMovementControllerRegisterInterface* registerInterface;       // 38
		ErrorTracker                          errorTracker;            // 40
		std::uint8_t                          avoidNodes[0x38];        // 78
		BSTSmartPointer<BSPathingRequest>     request;                 // B0
		float                                 errorDistanceThreshold;  // B8
		float                                 errorTimeThreshold;      // BC
		std::int32_t                          state;                   // C0
	};
	static_assert(sizeof(MovementPathManagerAgentStaticAvoider) == 0xC8);

	/**
	 * A MovementAgent of the engine's. It adds no fields to MovementAgent.
	 */
	class __declspec(novtable) MovementPlannerAgent :
		public MovementAgent,         // 00
		public IMovementPlannerAgent  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerAgent };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerAgent };
	};
	static_assert(sizeof(MovementPlannerAgent) == 0x20);

	/**
	 * A MovementPlannerAgent of the engine's.
	 */
	class __declspec(novtable) MovementPlannerAgentDirectControl :
		public MovementPlannerAgent,  // 00
		public IMovementQueryState    // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerAgentDirectControl };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerAgentDirectControl };

		// members
		IMovementControllerRegisterInterface* registerInterface;   // 28
		BSReadWriteLock                       lock;                // 30
		std::uint8_t                          unk38[8];            // 38
		std::uint8_t                          targetVector[0x20];  // 40
		std::uint8_t                          faceTarget[0x20];    // 60 - a BSPathingFaceTarget
	};
	static_assert(sizeof(MovementPlannerAgentDirectControl) == 0x80);

	/**
	 * A MovementAgent of the engine's.
	 */
	class __declspec(novtable) MovementPlannerAgentNavmeshBounds :
		public MovementAgent,             // 00
		public IMovementPlannerAgent,     // 18
		public IMovementPathManagerAgent  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerAgentNavmeshBounds };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerAgentNavmeshBounds };

		// members
		std::uint32_t                         myID;                 // 28
		IMovementControllerRegisterInterface* registerInterface;    // 30
		BSReadWriteLock                       lock;                 // 38
		std::uint32_t                         state;                // 40
		std::uint8_t                          unk44[0x2C4];         // 44
		BSTSmartPointer<BSPathingSolution>    path;                 // 308
		float                                 normalizedPathSpeed;  // 310
	};
	static_assert(sizeof(MovementPlannerAgentNavmeshBounds) == 0x318);

	/**
	 * A MovementPlannerAgent of the engine's.
	 */
	class __declspec(novtable) MovementPlannerAgentWarp :
		public MovementPlannerAgent,  // 00
		public IMovementSetWarp       // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementPlannerAgentWarp };
		static constexpr auto VTABLE{ VTABLE::MovementPlannerAgentWarp };

		// members
		std::uint8_t                                lastFailureLocation[0x30];  // 28 - a BSPathingLocation
		std::uint8_t                                warpLocation[0x30];         // 58 - a BSPathingLocation
		float                                       warpTimer;                  // 88
		Actor*                                      actor;                      // 90
		BSTSmartPointer<BSActorPathingMessageQueue> backwardPathQueue;          // 98
		BSTSmartPointer<BSActorPathingMessageQueue> forwardPathQueue;           // A0
		IMovementControllerRegisterInterface*       registerInterface;          // A8
		std::uint32_t                               state;                      // B0
		std::uint32_t                               pathFailureCount;           // B4
		BSSpinLock                                  lock;                       // B8
		bool                                        forceWarpBehavior;          // C0
		bool                                        disableWarping;             // C1
	};
	static_assert(sizeof(MovementPlannerAgentWarp) == 0xC8);

	/**
	 * A MovementAgent of the engine's.
	 */
	class __declspec(novtable) MovementStateFollowPath :
		public MovementAgent,                  // 00
		public MovementStateTransformOverride  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementStateFollowPath };
		static constexpr auto VTABLE{ VTABLE::MovementStateFollowPath };

		// members
		IMovementControllerRegisterInterface* registerInterface;  // 20
	};
	static_assert(sizeof(MovementStateFollowPath) == 0x28);

	/**
	 * A MovementAgent of the engine's.
	 */
	class __declspec(novtable) MovementStateTweener :
		public MovementAgent,                  // 00
		public MovementStateTransformOverride  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementStateTweener };
		static constexpr auto VTABLE{ VTABLE::MovementStateTweener };

		// members
		IMovementControllerRegisterInterface* registerInterface;  // 20
	};
	static_assert(sizeof(MovementStateTweener) == 0x28);

	/**
	 * A MovementAgent of the engine's. It adds no fields to MovementAgent.
	 */
	class __declspec(novtable) MovementTweenerAgent :
		public MovementAgent,         // 00
		public IMovementTweenerAgent  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerAgent };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerAgent };
	};
	static_assert(sizeof(MovementTweenerAgent) == 0x20);

	/**
	 * A MovementTweenerAgent of the engine's.
	 */
	class __declspec(novtable) MovementTweenerAgentFixedDelta :
		public MovementTweenerAgent,        // 00
		public IMovementSetCorrectionData,  // 20
		public IMovementQueryTweenerState   // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerAgentFixedDelta };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerAgentFixedDelta };

		// members
		std::uint32_t                         state;                  // 30
		std::uint32_t                         myID;                   // 34 - as the controller knows it
		NiPoint3                              normalizedTranslation;  // 38
		NiPoint3                              startVelocity;          // 44
		NiPoint3                              endVelocity;            // 50
		NiPoint3                              normalizedRotation;     // 5C
		NiPoint3                              startRotationSpeed;     // 68
		NiPoint3                              endRotationSpeed;       // 74
		float                                 startTime;              // 80
		float                                 endTime;                // 84
		float                                 startRotateTime;        // 88
		float                                 endRotateTime;          // 8C
		float                                 clipTime;               // 90
		IMovementControllerRegisterInterface* registerInterface;      // 98
	};
	static_assert(sizeof(MovementTweenerAgentFixedDelta) == 0xA0);

	/**
	 * A MovementTweenerAgent of the engine's.
	 */
	class __declspec(novtable) MovementTweenerAgentNodeFollower :
		public MovementTweenerAgent,      // 00
		public ITweenerNodeFollowerSetup  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerAgentNodeFollower };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerAgentNodeFollower };

		// members
		IMovementControllerRegisterInterface* registerInterface;  // 28
		std::uint32_t                         myID;               // 30 - as the controller knows it
		ActorHandle                           actor;              // 34
		NiPointer<NiAVObject>                 nodeToFollow;       // 38
		BSReadWriteLock                       lock;               // 40
	};
	static_assert(sizeof(MovementTweenerAgentNodeFollower) == 0x48);

	/**
	 * A MovementTweenerAgent of the engine's.
	 */
	class __declspec(novtable) MovementTweenerAgentTargetPosAndVel :
		public MovementTweenerAgent,        // 00
		public IMovementSetCorrectionData,  // 20
		public IMovementQueryTweenerState   // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementTweenerAgentTargetPosAndVel };
		static constexpr auto VTABLE{ VTABLE::MovementTweenerAgentTargetPosAndVel };

		// members
		std::uint8_t                          state[0x1C];         // 30
		NiPoint3                              goalLocation;        // 4C
		NiPoint3                              endVelocity;         // 58
		NiPoint3                              goalRotation;        // 64
		NiPoint3                              endRotationSpeed;    // 70
		std::uint32_t                         myID;                // 7C - as the controller knows it
		float                                 startTime;           // 80
		float                                 endTime;             // 84
		float                                 startRotateTime;     // 88
		float                                 endRotateTime;       // 8C
		float                                 clipTime;            // 90
		bool                                  updateToFaceTarget;  // 94
		IMovementControllerRegisterInterface* registerInterface;   // 98
	};
	static_assert(sizeof(MovementTweenerAgentTargetPosAndVel) == 0xA0);

	/**
	 * A MovementHandlerAgent of the engine's.
	 */
	class __declspec(novtable) MovementHandlerAgentDirectControl :
		public MovementHandlerAgent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentDirectControl };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentDirectControl };

		// members
		NiPoint3                              direction;                // 20 - what it hands out now, on the way to the three targets below
		float                                 speedMult;                // 2C
		NiPoint3                              rotationSpeedMult;        // 30
		float                                 directionTimeLeft;        // 3C
		float                                 speedTimeLeft;            // 40
		float                                 rotationTimeLeft;         // 44
		IMovementControllerRegisterInterface* registerInterface;        // 48
		BSReadWriteLock                       lock;                     // 50
		NiPoint3                              targetDirection;          // 58
		float                                 targetSpeedMult;          // 64
		NiPoint3                              targetRotationSpeedMult;  // 68
	};
	static_assert(sizeof(MovementHandlerAgentDirectControl) == 0x78);

	/**
	 * A MovementHandlerAgent of the engine's.
	 */
	class __declspec(novtable) MovementHandlerAgentStorePlannerOutput :
		public MovementHandlerAgent,        // 00
		public IMovementQueryDesiredDeltas  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandlerAgentStorePlannerOutput };
		static constexpr auto VTABLE{ VTABLE::MovementHandlerAgentStorePlannerOutput };

		// override (MovementHandlerAgent)
		~MovementHandlerAgentStorePlannerOutput() override;  // 00
		void GetAgentType() override;                        // 01
		void UpdateSmallDelta() override;                    // 02 - PDB: MovementHandlerAgentAngleGain::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta &)
		void RegisterWithController() override;              // 04
		void UnregisterWithController() override;            // 0A
		void SaveGame() override;                            // 0B
		void LoadGame() override;                            // 0C

		// members
		std::uint64_t                         unk28;              // 28
		NiPoint3A                             movementAngle;      // 30 - what the planner asked for last, relative to where the actor looks
		float                                 movementSpeed;      // 40
		NiPoint3A                             angle;              // 50
		IMovementControllerRegisterInterface* registerInterface;  // 60
		std::uint64_t                         unk68;              // 68
	};
	static_assert(sizeof(MovementHandlerAgentStorePlannerOutput) == 0x70);
}
