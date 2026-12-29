#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IAIWorldLocation.h"
#include "RE/Bethesda/IPackageDataAIWorldLocationHandle.h"
#include "RE/Bethesda/IProcedureTreeExecState.h"
#include "RE/Bethesda/IProcedureTreeItem.h"
#include "RE/Bethesda/NavMesh.h"
#include "RE/Bethesda/TESPackages.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSPackageFlagOverrides;
	class BGSPrimitive;
	class BSActorPathingMessageQueue;
	class BSPathingSolution;
	class BSPathingRequest;
	class IProcedure;
	class PathingRequestFly;

	class Actor;
	class BGSProcedureActivateExecState;
	class BGSProcedureDialogueExecState;
	class BGSProcedureSitSleepExecState;
	class BGSProcedureTravelExecState;
	class IProcedureTreeExecState;
	class MagicItem;
	class MovementParameters;
	class NiNode;
	class PatrolActorPackageData;
	class TESBoundObject;
	class TESIdleForm;
	class TESObjectCELL;
	class TESWorldSpace;

	class TESObjectREFR;

	/**
	 * The engine's typed form of a procedure-tree item or a world location: Base's interface, with the item's own
	 * type (T) answering the type query. It adds no virtual function and no member: an instantiation is Base's size.
	 */
	template <class T, class Base>
	class __declspec(novtable) BGSTypedItem :
		public Base  // 00
	{
	public:
		using value_type = T;
	};

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSAIWorldLocationInteriorCell :
		public BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocationInteriorCell };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocationInteriorCell };

		// members
		TESObjectCELL* cell;   // 08
		NiPoint3       point;  // 10
	};
	static_assert(sizeof(BGSAIWorldLocationInteriorCell) == 0x20);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSAIWorldLocationPointRadius :
		public BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocationPointRadius };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocationPointRadius };

		// members
		NiPoint3       point;              // 08
		TESObjectCELL* parentCell;         // 18
		TESWorldSpace* worldSpace;         // 20
		float          radius;             // 28
		float          orientation;        // 2C
		bool           shouldOrient;       // 30
		bool           preferSoftPathing;  // 31
	};
	static_assert(sizeof(BGSAIWorldLocationPointRadius) == 0x38);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSAIWorldLocationPrimitive :
		public BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocationPrimitive };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocationPrimitive };

		// members
		ObjectRefHandle ref;               // 08
		BGSPrimitive*   primitive;         // 10
		NiPoint3        point;             // 18 - its middle, on the ground
		NiTransform     inverseTransform;  // 30 - from the world to the primitive's own axes
		bool            resolved;          // 70
	};
	static_assert(sizeof(BGSAIWorldLocationPrimitive) == 0x80);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSAIWorldLocationRefRadius :
		public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocationRefRadius };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocationRefRadius };

		F4_HEAP_REDEFINE_NEW(BGSAIWorldLocationRefRadius);

		/**
		 * The constructor: a place around a reference, a_height high (at least fAIMinLocationHeight).
		 */
		[[nodiscard]] BGSAIWorldLocationRefRadius* ctor(const NiPointer<TESObjectREFR>& a_ref, float a_radius, float a_height)
		{
			using func_t = decltype(&BGSAIWorldLocationRefRadius::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(964254, 2188379) };  // VR: tested
			return func(this, a_ref, a_radius, a_height);
		}

		// members
		ObjectRefHandle ref;                // 08
		float           radius;             // 0C
		float           height;             // 10
		float           angleTolerance;     // 14
		bool            preferSoftPathing;  // 18
	};
	static_assert(sizeof(BGSAIWorldLocationRefRadius) == 0x20);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureAcquireExecState :
		public BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureAcquireExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureAcquireExecState };

		// members
		std::uint32_t                  acquireCount;         // 08 - how many are still to be acquired
		ObjectRefHandle                acquireRef;           // 0C
		std::uint32_t                  acquireType;          // 10
		TESBoundObject*                acquireObject;        // 18
		BGSProcedureActivateExecState* activateExecState;    // 20
		std::uint8_t                   targetWrapper[0x20];  // 28 - a BGSPackageDataRef
	};
	static_assert(sizeof(BGSProcedureAcquireExecState) == 0x48);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureDialogueActivateExecState :
		public BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureDialogueActivateExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureDialogueActivateExecState };

		// members
		const IAIWorldLocation*           waitLocation;           // 08
		const IAIWorldLocation*           targetTriggerLocation;  // 10
		BSTSmartPointer<BSPathingRequest> pathRequest;            // 18
		ActorHandle                       actorToSpeakTo;         // 20
		float                             eventWaitTimer;         // 24
		std::uint8_t                      topicSelection[0x8];    // 28 - the topic or its subtype
		BGSProcedureDialogueExecState*    dialogueExecState;      // 30
		bool                              headTrackTarget;        // 38
		bool                              sceneRequested;         // 39
		bool                              scenePlaying;           // 3A
	};
	static_assert(sizeof(BGSProcedureDialogueActivateExecState) == 0x40);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureDialogueExecState :
		public BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureDialogueExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureDialogueExecState };

		// members
		float                eventWaitTimer;  // 08
		ObjectRefHandle      speaker;         // 0C
		ObjectRefHandle      target;          // 10
		BGSTopicSubtypeUnion topicSelection;  // 14
		bool                 completed;       // 1C
	};
	static_assert(sizeof(BGSProcedureDialogueExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. It adds no fields to BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState>.
	 */
	class __declspec(novtable) BGSProcedureDoneExecState :
		public BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureDoneExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureDoneExecState };
	};
	static_assert(sizeof(BGSProcedureDoneExecState) == 0x8);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureEatExecState :
		public BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureEatExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureEatExecState };

		// members
		TESBoundObject* foodObject;      // 08
		std::uint32_t   foodType;        // 10 - the kind of object to look for when the package names no food
		bool            ateRealFood;     // 14
		bool            createFakeFood;  // 15
	};
	static_assert(sizeof(BGSProcedureEatExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureEscortExecState :
		public BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureEscortExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureEscortExecState };

		// members
		const IAIWorldLocation*                     destination;               // 08
		std::uint8_t                                escortedActors[0x18];      // 10 - a BSTArray
		BSTSmartPointer<BSPathingRequest>           pathRequest;               // 28
		std::uint8_t                                deferredPathHelper[0x18];  // 30 - a BGSDeferredPathHelper
		BSTSmartPointer<BSPathingRequest>           escorterToGoalRequest;     // 48
		BSTSmartPointer<BSPathingRequest>           escortedToGoalRequest;     // 50
		BSTSmartPointer<BSActorPathingMessageQueue> escorterToGoalQueue;       // 58
		BSTSmartPointer<BSActorPathingMessageQueue> escortedToGoalQueue;       // 60
		float                                       startStopDelay;            // 68
		AITimeStamp                                 waitEventTime;             // 6C
		float                                       escorterToGoalDistance;    // 70
		float                                       escortedToGoalDistance;    // 74
		bool                                        initialized;               // 78
		bool                                        preferPreferredPath;       // 79
		bool                                        waitingForEscortedActors;  // 7A
		bool                                        escorterArrived;           // 7B
		bool                                        succeeded;                 // 7C
	};
	static_assert(sizeof(BGSProcedureEscortExecState) == 0x80);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureFindExecState :
		public BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFindExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFindExecState };

		// members
		IAIWorldLocation* location;           // 08
		float             repeatSearchTimer;  // 10
		std::uint32_t     unk14;              // 14
	};
	static_assert(sizeof(BGSProcedureFindExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureFleeExecState :
		public BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFleeExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFleeExecState };

		// members
		const IAIWorldLocation*           location;                // 08
		BGSProcedureTravelExecState*      travelExecState;         // 10
		BSTSmartPointer<BSPathingRequest> request;                 // 18
		NiPoint3                          fleePoint;               // 20
		float                             fleeDistance;            // 2C
		float                             fleeDestinationRadius;   // 30
		float                             avoidNodeRadius;         // 34
		float                             dialogueTimer;           // 38
		float                             maxDistanceRemaining;    // 3C
		BSTArray<ObjectRefHandle>         avoidRefs;               // 40
		ObjectRefHandle                   teleportDoor;            // 58
		ObjectRefHandle                   refFleeTo;               // 5C
		bool                              fleeSucceeded;           // 60
		bool                              useDynamicGoalLocation;  // 61
		bool                              forgetDeadThreats;       // 62
		bool                              quiet;                   // 63
		bool                              faceFleeTarget;          // 64
	};
	static_assert(sizeof(BGSProcedureFleeExecState) == 0x68);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureFlightGrabExecState :
		public BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFlightGrabExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFlightGrabExecState };

		// members
		ObjectRefHandle                    target;        // 08
		BSTSmartPointer<PathingRequestFly> pathRequest;   // 10
		bool                               initInFlight;  // 18
		bool                               grabStarted;   // 19
	};
	static_assert(sizeof(BGSProcedureFlightGrabExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureFollowExecState :
		public BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFollowExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFollowExecState };

		// members
		ObjectRefHandle                             target;                               // 08
		const IAIWorldLocation*                     endWhenFollowerAtLocation;            // 10
		const IAIWorldLocation*                     endWhenLeaderAtLocation;              // 18
		const IAIWorldLocation*                     endWhenLeaderLeavesLocation;          // 20
		BSTSmartPointer<PathingRequest>             request;                              // 28
		BSTSmartPointer<BSActorPathingMessageQueue> targetNotFollowingPathBuildingQueue;  // 30
		BSTSmartPointer<PathingRequest>             targetNotFollowingPathRequest;        // 38
		BSTSmartPointer<BSPathingSolution>          targetNotFollowingPathNextPath;       // 40
		std::uint8_t                                warpUtil[0xC];                        // 48 - when a companion that is left behind warps to the leader
		float                                       spliceParameter;                      // 54
		float                                       pursueTimer;                          // 58
		float                                       followRadiusMin;                      // 5C
		float                                       followRadiusMax;                      // 60
		float                                       delayUntilMove;                       // 64
		bool                                        needLOS;                              // 68
		bool                                        accompany;                            // 69
		bool                                        onlyNeedLOS;                          // 6A
		bool                                        warnToLeave;                          // 6B
		bool                                        protectLeader;                        // 6C
		bool                                        targetNotFollowingPath;               // 6D
	};
	static_assert(sizeof(BGSProcedureFollowExecState) == 0x70);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureHeadtrackExecState :
		public BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureHeadtrackExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureHeadtrackExecState };

		// members
		AITimeStamp timeToPickNewTarget;  // 08
		bool        initialized;          // 0C
	};
	static_assert(sizeof(BGSProcedureHeadtrackExecState) == 0x10);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureHoldPositionExecState :
		public BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureHoldPositionExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureHoldPositionExecState };

		// members
		const IAIWorldLocation* holdLocation;              // 08
		const IAIWorldLocation* holdPreferredLocation;     // 10
		const IAIWorldLocation* holdUntilEngagedLocation;  // 18
	};
	static_assert(sizeof(BGSProcedureHoldPositionExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureHoverExecState :
		public BGSTypedItem<BGSProcedureHoverExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureHoverExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureHoverExecState };

		// members
		const IAIWorldLocation*         location;           // 08
		BSTSmartPointer<PathingRequest> activeRequest;      // 10
		bool                            hasPathingRequest;  // 18
	};
	static_assert(sizeof(BGSProcedureHoverExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureKeepAnEyeOnExecState :
		public BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureKeepAnEyeOnExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureKeepAnEyeOnExecState };

		// members
		const IAIWorldLocation* observationLocation;  // 08
		const IAIWorldLocation* endPursuitLocation;   // 10
	};
	static_assert(sizeof(BGSProcedureKeepAnEyeOnExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureOrbitExecState :
		public BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureOrbitExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureOrbitExecState };

		// members
		const IAIWorldLocation*         targetLocation;     // 08
		BSTSmartPointer<PathingRequest> pathRequest;        // 10
		bool                            initInFlight;       // 18
		bool                            hasPathingRequest;  // 19
	};
	static_assert(sizeof(BGSProcedureOrbitExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedurePatrolExecState :
		public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedurePatrolExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedurePatrolExecState };

		// members
		float                                       standardPatrolPointRadius;       // 08
		PatrolActorPackageData*                     patrolData;                      // 10
		IProcedureTreeExecState*                    useIdleMarkerState;              // 18
		BGSProcedureSitSleepExecState*              sitSleepState;                   // 20
		std::uint8_t                                furnitureTarget[0x20];           // 28 - a BGSPackageDataRef
		BSTSmartPointer<PathingRequest>             pathRequest;                     // 48
		BSTSmartPointer<BSPathingRequest>           queuedRequest;                   // 50
		BSTSmartPointer<BSPathingSolution>          nextPath;                        // 58
		BSTSmartPointer<PathingRequest>             toOneAheadMarkerPathRequest;     // 60
		BSTSmartPointer<PathingRequest>             oneToTwoAheadMarkerPathRequest;  // 68
		BSTSmartPointer<BSActorPathingMessageQueue> buildingNextPathQueue;           // 70
		bool                                        pathThroughReference;            // 78
		bool                                        atRef;                           // 79
		bool                                        startFlight;                     // 7A
	};
	static_assert(sizeof(BGSProcedurePatrolExecState) == 0x80);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedurePlayIdleExecState :
		public BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<TESPickNewIdleEvent>                                      // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedurePlayIdleExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedurePlayIdleExecState };

		// members
		ObjectRefHandle    actorRef;     // 10
		const TESIdleForm* currentIdle;  // 18
		std::uint32_t      idlesPlayed;  // 20
	};
	static_assert(sizeof(BGSProcedurePlayIdleExecState) == 0x28);

	class MovementMessageUpdateRequestImmediate;

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureRangeExecState :
		public BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<MovementMessageUpdateRequestImmediate>                 // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureRangeExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureRangeExecState };

		// members
		NiPointer<NiNode>                           waypointGeometry;              // 10
		BSPathingLocation                           currentTargetLocation;         // 18
		std::uint8_t                                validWaypoints[0x18];          // 48 - a BSTArray
		std::uint8_t                                invalidWaypoints[0x18];        // 60 - a BSTArray
		BSNavmeshWaypoint                           currentWaypoint;               // 78
		std::uint8_t                                warpUtil[0xC];                 // 8C - when a companion that is left behind warps to the leader
		float                                       lastWaypointEvalTime;          // 98
		ActorHandle                                 actor;                         // 9C
		BSTSmartPointer<BSPathingRequest>           request;                       // A0
		BSTSmartPointer<MovementParameters>         parameters;                    // A8
		BSTSmartPointer<BSActorPathingMessageQueue> messageQueue;                  // B0
		BSTSmartPointer<BSPathingRequest>           requestFromLeaderToLocation;   // B8
		std::uint32_t                               state;                         // C0
		std::uint32_t                               destination;                   // C4
		BSTSmartPointer<BSPathingSolution>          solution;                      // C8
		std::int32_t                                spliceStartIndex;              // D0
		std::int32_t                                spliceEndIndex;                // D4
		AITimeStamp                                 movementTimer;                 // D8
		AITimeStamp                                 goToLeaderCooldown;            // DC
		AITimeStamp                                 sideSwitchCooldown;            // E0
		NiPoint3                                    idleWanderPoint;               // E4
		bool                                        doSplice;                      // F0
		bool                                        preferRightSide;               // F1
		bool                                        requiresDirectPathFromLeader;  // F2
		bool                                        isVisible;                     // F3
		NiPointer<TESObjectREFR>                    leaderRef;                     // F8
	};
	static_assert(sizeof(BGSProcedureRangeExecState) == 0x100);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureSandboxExecState :
		public BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSandboxExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSandboxExecState };

		// members
		std::int32_t                                state;                      // 08
		std::uint32_t                               pad0C;                      // 0C
		std::uint8_t                                potentialTargets[0x18];     // 10 - a BSTArray
		std::uint8_t                                potentialFurnitures[0x18];  // 28 - a BSTArray
		const IAIWorldLocation*                     location;                   // 40
		const PackageTarget*                        allowedTargets;             // 48
		BSTSmartPointer<BSPathingRequest>           pathRequest;                // 50
		BSTSmartPointer<BSActorPathingMessageQueue> pathToFurnitureQueue;       // 58
		std::int32_t                                numPendingPathRequests;     // 60 - paths to furniture that are being built
		std::uint32_t                               flags;                      // 64
		std::uint32_t                               procedure;                  // 68 - the one that runs now
		std::uint32_t                               pad6C;                      // 6C
		IProcedureTreeExecState*                    procedureExecState;         // 70
		std::uint8_t                                targetWrapper[0x20];        // 78 - a BGSPackageDataRef
		float                                       procedureDuration;          // 98
		float                                       lastTimeChanged;            // 9C
		AITimeStamp                                 nextTimeToChangeLocations;  // A0
		AITimeStamp                                 nextTimeToScanWorld;        // A4
		AITimeStamp                                 atLocationLongEnough;       // A8
		std::int32_t                                idleMarkers;                // AC
		float                                       heightUp;                   // B0
		float                                       heightDown;                 // B4
		ObjectRefHandle                             currentTargetObject;        // B8
		std::uint8_t                                currentTargetMarker;        // BC
		ObjectRefHandle                             prevTargetObject;           // C0
		std::uint32_t                               activityStartDay;           // C4
		float                                       activityStartHour;          // C8 - in game time
		float                                       activityDuration;           // CC - in game hours
		float                                       energy;                     // D0
		float                                       minWanderDistance;          // D4
		std::int32_t                                activity;                   // D8
		std::uint8_t                                procedureWeights[7];        // DC - how likely each procedure is picked
		bool                                        started;                    // E3
		bool                                        shouldPickNewProcedure;     // E4
		bool                                        chair;                      // E5
		bool                                        bed;                        // E6
		bool                                        wanderPreferred;            // E7
		bool                                        mightHaveNextLocation;      // E8
		bool                                        reservationWasStolen;       // E9
		bool                                        useOwnedOnly;               // EA
		bool                                        sceneFiller;                // EB
	};
	static_assert(sizeof(BGSProcedureSandboxExecState) == 0xF0);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureSayExecState :
		public BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSayExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSayExecState };

		// members
		bool started;  // 08
	};
	static_assert(sizeof(BGSProcedureSayExecState) == 0x10);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureSitSleepExecState :
		public BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSitSleepExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSitSleepExecState };

		// members
		IAITarget*                     furniture;           // 08
		BGSProcedureActivateExecState* activateExecState;   // 10
		BSPathingRequest*              pathRequest;         // 18
		bool                           sleep;               // 20
		bool                           ignoreReservations;  // 21
	};
	static_assert(sizeof(BGSProcedureSitSleepExecState) == 0x28);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureStayAwayExecState :
		public BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureStayAwayExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureStayAwayExecState };

		// members
		BSTSmartPointer<BSPathingRequest> request;            // 08
		float                             stayAwayDistance;   // 10
		float                             destinationRadius;  // 14
		float                             avoidNodeRadius;    // 18
		BSTArray<ObjectRefHandle>         avoidRefs;          // 20
		bool                              quiet;              // 38
		bool                              faceTarget;         // 39
	};
	static_assert(sizeof(BGSProcedureStayAwayExecState) == 0x40);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureTravelExecState :
		public BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTravelExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTravelExecState };

		// members
		const IAIWorldLocation*                  destination;                // 08
		const IPackageDataAIWorldLocationHandle* packageLocation;            // 10
		BSTSmartPointer<PathingRequest>          request;                    // 18
		bool                                     newPackage;                 // 20 - its package has only begun
		bool                                     doneClothesChange;          // 21
		bool                                     preferPreferredPath;        // 22
		bool                                     atDestination;              // 23
		bool                                     forceSoftRadius;            // 24
		bool                                     forceHardRadius;            // 25
		bool                                     ignoreHeading;              // 26
		bool                                     searchForLandingSite;       // 27
		bool                                     allowWarpingInDialogue;     // 28
		bool                                     triggeredLandingProcedure;  // 29
	};
	static_assert(sizeof(BGSProcedureTravelExecState) == 0x30);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureTreeRandomExecState :
		public BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeRandomExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeRandomExecState };

		// members
		std::uint32_t           permutationArrayIndex;  // 10 - which of the children comes next
		std::uint32_t           pad14;                  // 14
		BSTArray<std::uint32_t> permutationArray;       // 18 - the order the children are tried in
	};
	static_assert(sizeof(BGSProcedureTreeRandomExecState) == 0x30);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureTreeSequenceExecState :
		public BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeSequenceExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeSequenceExecState };

		// members
		std::uint32_t index;  // 10
	};
	static_assert(sizeof(BGSProcedureTreeSequenceExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureTreeSimultaneousExecState :
		public BGSTypedItem<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeSimultaneousExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeSimultaneousExecState };

		// members
		void*         children;       // 08
		std::uint32_t childCapacity;  // 10
		std::uint32_t pad14;          // 14
		std::uint32_t childCount;     // 18
	};
	static_assert(sizeof(BGSProcedureTreeSimultaneousExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeStackedExecState :
		public BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeStackedExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeStackedExecState };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BGSProcedureTreeStackedExecState) == 0x18);

	struct WeaponFiredEvent;

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureUseWeaponExecState :
		public BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<WeaponFiredEvent>                                          // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUseWeaponExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUseWeaponExecState };

		// members
		const IAIWorldLocation*      location;         // 10
		const IAIWorldLocation*      targetLocation;   // 18
		BGSProcedureTravelExecState* travelExecState;  // 20
		TESBoundObject*              weaponObject;     // 28
		std::uint32_t                weaponType;       // 30
		ObjectRefHandle              attacker;         // 34
		ObjectRefHandle              attackTarget;     // 38
		std::uint32_t                useWeaponStatus;  // 3C
		float                        useItemTimer;     // 40
		std::int16_t                 shotsToFire;      // 44 - of the volley
		std::int16_t                 shotsFired;       // 46
		std::int16_t                 volleysFired;     // 48
		std::uint8_t                 powerAttacks;     // 4A
		std::uint8_t                 normalAttacks;    // 4B
	};
	static_assert(sizeof(BGSProcedureUseWeaponExecState) == 0x50);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureWaitExecState :
		public BGSTypedItem<BGSProcedureWaitExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureWaitExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureWaitExecState };

		// members
		float remainingTime;  // 08
	};
	static_assert(sizeof(BGSProcedureWaitExecState) == 0x10);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureWanderExecState :
		public BGSTypedItem<BGSProcedureWanderExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureWanderExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureWanderExecState };

		// members
		const IAIWorldLocation*           location;                // 08
		AITimeStamp                       delayTimer;              // 10
		float                             minDistance;             // 14
		std::int32_t                      framesWaitedForSuccess;  // 18
		BSTSmartPointer<BSPathingRequest> pathRequest;             // 20
		bool                              preferredOnly;           // 28
	};
	static_assert(sizeof(BGSProcedureWanderExecState) == 0x30);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureActivateExecState :
		public BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<AttachReference::Event>,                                  // 08
		public BSTEventSink<TESFurnitureEvent>                                        // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureActivateExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureActivateExecState };

		// members
		std::uint8_t                      deferredPathHelper[0x18];         // 18 - a BGSDeferredPathHelper: the path that waits for its place to load
		IAITarget*                        activateItem;                     // 30
		TESBoundObject*                   activateObject;                   // 38
		const IAIWorldLocation*           location;                         // 40
		BSTSmartPointer<BSPathingRequest> request;                          // 48
		void*                             completionInfo;                   // 50
		std::int32_t                      numToActivate;                    // 58 - how many are still to be activated
		float                             activateAnimTimer;                // 5C
		bool                              activateAnim;                     // 60
		bool                              locationIsExactForFurniture;      // 61
		bool                              checkedIfCanMaintainSpeedAtGoal;  // 62
		bool                              walkingEnterFailed;               // 63
		bool                              failedPathingToFurniture;         // 64
	};
	static_assert(sizeof(BGSProcedureActivateExecState) == 0x68);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureTreeRandom :
		public BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeRandom };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeRandom };

		// members
		bool tryEachBeforeRepeating;  // 30
	};
	static_assert(sizeof(BGSProcedureTreeRandom) == 0x38);

	/**
	 * A BGSTypedItem of the engine's. It adds no fields to BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>.
	 */
	class __declspec(novtable) BGSProcedureTreeSequence :
		public BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeSequence };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeSequence };
	};
	static_assert(sizeof(BGSProcedureTreeSequence) == 0x30);

	/**
	 * A BGSTypedItem of the engine's. It adds no fields to BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>.
	 */
	class __declspec(novtable) BGSProcedureTreeStacked :
		public BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeStacked };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeStacked };
	};
	static_assert(sizeof(BGSProcedureTreeStacked) == 0x30);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureGuardExecState :
		public BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureGuardExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureGuardExecState };

		// members
		const IAIWorldLocation* warnOnlyArea;           // 08
		const IAIWorldLocation* warnAndAttackArea;      // 10
		const IAIWorldLocation* attackImmediatelyArea;  // 18
		const IAIWorldLocation* warnFromLocation;       // 20
		PackageTarget*          suspiciousOf;           // 28
	};
	static_assert(sizeof(BGSProcedureGuardExecState) == 0x30);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureLockUnlockExecState :
		public BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureLockUnlockExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureLockUnlockExecState };

		// members
		const IAIWorldLocation* location;           // 08
		bool                    lock;               // 10
		bool                    done;               // 11
		bool                    warnBeforeLocking;  // 12
	};
	static_assert(sizeof(BGSProcedureLockUnlockExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureUseIdleMarkerExecState :
		public BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<TESPickNewIdleEvent>                                           // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUseIdleMarkerExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUseIdleMarkerExecState };

		// members
		bool                              newPackage;            // 10
		ObjectRefHandle                   actorRef;              // 14
		ObjectRefHandle                   target;                // 18
		TESIdleForm*                      currentIdle;           // 20
		std::int32_t                      packageIdleNumber;     // 28
		BSTSmartPointer<BSPathingRequest> pathRequest;           // 30
		AITimeStamp                       allowIdleTimer;        // 38
		std::int32_t                      pathingFailedCounter;  // 3C
		bool                              skipMovement;          // 40
	};
	static_assert(sizeof(BGSProcedureUseIdleMarkerExecState) == 0x48);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureUseMagicExecState :
		public BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<TESSpellCastEvent>                                        // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUseMagicExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUseMagicExecState };

		// members
		std::uint32_t                movementState;    // 10
		std::uint32_t                castingState;     // 14
		std::uint64_t                unk18;            // 18
		const IAIWorldLocation*      location;         // 20
		const IAIWorldLocation*      targetLocation;   // 28
		BGSProcedureTravelExecState* travelExecState;  // 30
		MagicItem*                   magic;            // 38
		std::uint32_t                spellType;        // 40
		ObjectRefHandle              caster;           // 44
		ObjectRefHandle              target;           // 48
		std::uint32_t                castingSource;    // 4C
		std::int16_t                 spellsToCast;     // 50
		float                        timer;            // 54
		std::uint32_t                unk58;            // 58
	};
	static_assert(sizeof(BGSProcedureUseMagicExecState) == 0x60);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureTreeProcedure :
		public BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeProcedure };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeProcedure };

		// members
		IProcedure* procedure;  // 10
	};
	static_assert(sizeof(BGSProcedureTreeProcedure) == 0x18);

	/**
	 * A BGSTypedItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureTreeSimultaneous :
		public BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeSimultaneous };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeSimultaneous };

		// override (BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>)
		~BGSProcedureTreeSimultaneous() override;  // 00

		// members
		BGSPackageFlagOverrides* flagOverrides;                 // 30
		bool                     requireAllChildrenToComplete;  // 38
	};
	static_assert(sizeof(BGSProcedureTreeSimultaneous) == 0x40);
}
