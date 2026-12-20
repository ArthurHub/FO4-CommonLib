#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class bhkWorld;
	class BSNavmeshInfo;
	class BSPathingDoor;
	class BSPathingNumericIDVisitor;
	class BSPathingSpace;
	class BSPathingStreamRead;
	class BSPathingStreamWrite;
	class ICheckEndReachedFunctorMapper;
	class IDebugText;
	class IMovementParameters;
	class IPathFollowerAction;
	class MovementPlannerAgentReturnDataSmallDelta;
	class MovementTweenerAgentOutputData;
	class PathFollowerStateUpdateData;
	class TESObjectCELL;
	class TESObjectREFR;
	class TESWorldSpace;

	enum class PATHING_MESSAGE_TYPE : std::int32_t
	{
		kUndefined = -1,
		kOK = 0,
		kError = 1
	};

	// The cell or worldspace a pathing location is in.
	class __declspec(novtable) BSPathingCell :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingCell };
		static constexpr auto VTABLE{ VTABLE::BSPathingCell };

		virtual ~BSPathingCell();  // 00

		// add
		virtual std::uint32_t GetType() const;                                                     // 01
		virtual void          Write(BSPathingStreamWrite& a_dst) const;                            // 02
		virtual void          Read(BSPathingStreamRead& a_src);                                    // 03
		virtual void          FixupNumericID(BSPathingNumericIDVisitor& a_visitor);                // 04
		virtual bool          IsEqual(const BSTSmartPointer<BSPathingCell>& a_other) const;        // 05
		virtual void          GetSpace(BSTSmartPointer<BSPathingSpace>& a_spaceOut) const;         // 06
		virtual bhkWorld*     GetBhkWorld() const;                                                 // 07
		virtual bool          QValid() const;                                                      // 08
		virtual bool          QAttached() const;                                                   // 09
		virtual bool          QLoaded() const;                                                     // 0A
		virtual bool          IsInSameSpace(const BSTSmartPointer<BSPathingCell>& a_other) const;  // 0B
	};
	static_assert(sizeof(BSPathingCell) == 0x10);

	// A point with where it is on the navmesh.
	class BSPathingLocation
	{
	public:
		// members
		NiPoint3                              location;              // 00
		const BSNavmeshInfo*                  navMesh{ nullptr };    // 10
		const BSTArray<const BSNavmeshInfo*>* navMeshes{ nullptr };  // 18
		BSTSmartPointer<BSPathingCell>        cell;                  // 20
		std::uint16_t                         triangle{ 0xFFFF };    // 28
		std::uint8_t                          flags{ 0 };            // 2A
		std::uint8_t                          clientData{ 0 };       // 2B
	};
	static_assert(sizeof(BSPathingLocation) == 0x30);

	// What an actor needs to open the locked doors on its way.
	class __declspec(novtable) BSPathingLockData :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingLockData };
		static constexpr auto VTABLE{ VTABLE::BSPathingLockData };

		virtual ~BSPathingLockData();  // 00

		// add
		virtual std::uint32_t GetType() const;  // 01
		// MSVC lays overloads out in the reverse of their order here, which is the game's
		virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& a_door) const;                               // 04
		virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& a_door, float& a_cost) const;                // 03
		virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& a_door, float& a_cost, bool& a_arg3) const;  // 02
		virtual void Write(BSPathingStreamWrite& a_dst) const;                                                      // 05
		virtual void Read(BSPathingStreamRead& a_src);                                                              // 06
	};
	static_assert(sizeof(BSPathingLockData) == 0x10);

	class BSPathingActorAttributes
	{
	public:
		// the low bits of data
		enum class ACTOR_SHAPE_TYPE : std::uint32_t
		{
			kPoint = 0x0,
			kBiped = 0x1,
			kQuadruped = 0x2
		};

		// bits 2 and 3 of data
		enum class LOCK_HANDLING_TYPE : std::uint32_t
		{
			kIgnore = 0x4,
			kCantOpen = 0x8,
			kUseLockData = 0xC
		};

		// the other bits of data
		enum class ATTRIBUTE : std::uint32_t
		{
			kWaitIfPlayerWaits = 0x80
		};

		enum class TRAVERSAL_TYPE : std::uint8_t
		{
			kCanWalk = 1 << 0,
			kCanSwim = 1 << 1,
			kCanFly = 1 << 2,
			kCanFloat = 1 << 3,
			kIsLarge = 1 << 4,
			kCanJump = 1 << 5
		};

		// members
		float                                      radius;          // 00
		float                                      height;          // 04
		float                                      floatHeight;     // 08
		BSTSmartPointer<BSPathingLockData>         lockData;        // 10
		std::uint32_t                              data;            // 18
		REX::EnumSet<TRAVERSAL_TYPE, std::uint8_t> traversalFlags;  // 1C
	};
	static_assert(sizeof(BSPathingActorAttributes) == 0x20);

	// A place a path keeps away from.
	class BSPathingAvoidNode
	{
	public:
		enum class AVOID_NODE_TYPE : std::uint32_t
		{
			kSphere = 0,
			kCylinder = 1,
			kSphereActor = 2,
			kSphereTarget = 3,
			kSphereThreat = 4,
			kSphereObstacle = 5
		};

		// members
		NiPoint3        point1;  // 00
		NiPoint3        point2;  // 0C
		float           radius;  // 18
		float           cost;    // 1C
		AVOID_NODE_TYPE type;    // 20
	};
	static_assert(sizeof(BSPathingAvoidNode) == 0x24);

	class BSPathingAvoidNodeArray :
		public BSTArray<BSPathingAvoidNode>,  // 00
		public BSIntrusiveRefCounted          // 18
	{
	public:
		F4_HEAP_REDEFINE_NEW(BSPathingAvoidNodeArray);
	};
	static_assert(sizeof(BSPathingAvoidNodeArray) == 0x20);

	// An area an actor keeps out of for a time, in the list HighProcessData::avoidAreas heads.
	class AvoidAreaStruct
	{
	public:
		// members
		BSPathingAvoidNode avoidNode;   // 00
		float              timeExpire;  // 24
		TESObjectREFR*     refObj;      // 28
		AvoidAreaStruct*   next;        // 30
	};
	static_assert(sizeof(AvoidAreaStruct) == 0x38);

	class BSPathingFaceTarget
	{
	public:
		enum class FACE_TARGET_TYPE : std::uint32_t
		{
			kNone = 0,
			kAngle = 1,
			kPoint = 2,
			kPointHeading = 3
		};

		// members
		FACE_TARGET_TYPE type;               // 00
		NiPoint3         point;              // 04
		float            angle;              // 10
		float            angleToleranceCCW;  // 14
		float            angleToleranceCW;   // 18
	};
	static_assert(sizeof(BSPathingFaceTarget) == 0x1C);

	class BSPathingStart
	{
	public:
		enum class START_TANGENT_TYPE
		{
			kNone = 0,
			kSet = 1,
			kKeep = 2,
			kMask = 3
		};

		enum class FLAGS
		{
			kSelected = 0,
			kStartsMoving = 1
		};

		// members
		BSPathingLocation location;  // 00
		float             tangent;   // 30
	};
	static_assert(sizeof(BSPathingStart) == 0x38);

	class BSPathingGoal
	{
	public:
		enum class GOAL_RADIUS_TYPE
		{
			kNone = 0x0,
			kSoft = 0x1,
			kHard = 0x2,
			kMask = 0x3
		};

		enum class GOAL_HEIGHT_TYPE
		{
			kNone = 0x0,
			kFixed = 0x10,
			kMask = 0x10
		};

		// members
		NiPoint3          targetPoint;            // 00
		float             targetAngleTolerance;   // 0C
		BSPathingLocation location;               // 10
		float             zDelta;                 // 40
		float             goalRadius;             // 44
		float             normalizedSpeedAtGoal;  // 48
	};
	static_assert(sizeof(BSPathingGoal) == 0x50);

	class BSPathingSearchAreaRestrictions
	{
	public:
		// members
		NiPoint3 center;  // 00
		float    radius;  // 0C
	};
	static_assert(sizeof(BSPathingSearchAreaRestrictions) == 0x10);

	class BSPathingRestrictions
	{
	public:
		// members
		BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodeArray;    // 00
		BSPathingSearchAreaRestrictions          areaRestrictions;  // 08
	};
	static_assert(sizeof(BSPathingRestrictions) == 0x18);

	class BSPathingSearchParameters
	{
	public:
		enum class Flags : std::uint16_t
		{
			kAllowIncompletePath = 1 << 0,
			kGoDirectIfPathingFails = 1 << 1,
			kIgnoreSmoothingIfFails = 1 << 2,
			kUsePreferredPath = 1 << 3,
			kRequiresHavok = 1 << 4,
			kAvoidPreferredPath = 1 << 5,
			kMustQueue = 1 << 6,
			kCanShortcut = 1 << 7,
			kAllowUnattachedCell = 1 << 8,
			kProcessSynchronously = 1 << 9,
			kResolveGoalToClosest = 1 << 10
		};

		// members
		float                              preferredCostFactor;     // 00
		float                              tangentSmoothingFactor;  // 04
		std::uint16_t                      retryCount;              // 08
		REX::EnumSet<Flags, std::uint16_t> flags;                   // 0A
	};
	static_assert(sizeof(BSPathingSearchParameters) == 0xC);

	class MovementActorAvoidanceParameters
	{
	public:
		// members
		BSTSmallArray<std::uint32_t, 1> actors;  // 00 - numeric IDs
		std::uint32_t                   flags;   // 18 - the low two bits are how it avoids actors
	};
	static_assert(sizeof(MovementActorAvoidanceParameters) == 0x20);

	// How a path winds around the straight line.
	class MeanderSettingsData
	{
	public:
		enum class MeanderType : std::uint32_t
		{
			kNone = 0,
			kStartLeft = 1,
			kStartRight = 2
		};

		// members
		MeanderType type;             // 00
		NiPoint2    amplitudeRange;   // 04
		NiPoint2    wavelengthRange;  // 0C
	};
	static_assert(sizeof(MeanderSettingsData) == 0x14);

	// A path to find. BGSDeferredPathHelper::BuildDeferredPath and Actor's own pathing hand one to the pathing threads.
	class __declspec(novtable) BSPathingRequest :
		public BSIntrusiveRefCounted  // 008
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingRequest };
		static constexpr auto VTABLE{ VTABLE::BSPathingRequest };

		virtual ~BSPathingRequest();  // 00

		// add
		virtual std::uint32_t GetType() const;                                // 01
		virtual void          CopyTo(BSPathingRequest* a_dst) const;          // 02
		virtual void          Write(BSPathingStreamWrite& a_dst) const;       // 03
		virtual void          Read(BSPathingStreamRead& a_src);               // 04
		virtual void          CheckValid() const;                             // 05
		virtual void          PrintDebugText(IDebugText* a_debugText) const;  // 06
		virtual bool          UpdateRequest();                                // 07

		// members
		BSPathingStart                       start;                         // 010
		BSPathingGoal                        goal;                          // 048
		BSPathingRestrictions                restrictions;                  // 098
		BSPathingSearchParameters            searchParameters;              // 0B0
		BSPathingActorAttributes             actorAttributes;               // 0C0
		MovementActorAvoidanceParameters     avoidanceParameters;           // 0E0
		BSTSmartPointer<IMovementParameters> defaultParameters;             // 100
		MeanderSettingsData                  meanderSettings;               // 108
		BSTArray<BSPathingStart>             optionalStartArray;            // 120
		bool                                 shouldMotionCorrectStartIdle;  // 138
		bool                                 requiresPathStartIdle;         // 139
		bool                                 disablePathEndIdle;            // 13A
	};
	static_assert(sizeof(BSPathingRequest) == 0x140);

	// An order to what moves an actor, such as a new path, or an action at a path's node.
	class __declspec(novtable) MovementMessage :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementMessage };
		static constexpr auto VTABLE{ VTABLE::MovementMessage };

		virtual ~MovementMessage();  // 00

		// add
		virtual std::uint32_t        GetMessageType() const;                                // 01
		virtual std::uint32_t        GetType() const;                                       // 02
		virtual void                 Write(BSPathingStreamWrite& a_dst) const;              // 03
		virtual void                 Read(BSPathingStreamRead& a_src);                      // 04
		virtual void                 FixupNumericID(BSPathingNumericIDVisitor& a_visitor);  // 05
		virtual IPathFollowerAction* GetPathFollowerActionInterface();                      // 06
	};
	static_assert(sizeof(MovementMessage) == 0x10);

	class BSPathingNode
	{
	public:
		// members
		BSPathingLocation                location;      // 00
		BSTSmartPointer<MovementMessage> actionAtNode;  // 30
		NiPoint3                         tangent;       // 38
	};
	static_assert(sizeof(BSPathingNode) == 0x48);

	class BSVirtualPathingNode
	{
	public:
		// members
		BSPathingLocation                location;      // 00
		BSTSmartPointer<MovementMessage> actionAtNode;  // 30
	};
	static_assert(sizeof(BSVirtualPathingNode) == 0x38);

	// A path found: coarse over navmeshes that aren't loaded, node by node over those that are.
	class BSPathingSolution :
		public BSIntrusiveRefCounted  // 00
	{
	public:
		F4_HEAP_REDEFINE_NEW(BSPathingSolution);

		// members
		BSTSmallArray<BSVirtualPathingNode, 2> virtualPathingNodes;                // 08
		std::int32_t                           firstLoadedVirtualNodeIndex{ -1 };  // 88
		std::int32_t                           lastLoadedVirtualNodeIndex{ -1 };   // 8C
		BSTArray<BSPathingNode>                currentPathingNodes;                // 90
		float                                  goalRadius{ 0.0F };                 // A8
		bool                                   incompletePath{ false };            // AC
		bool                                   requestGoalUnused{ false };         // AD
	};
	static_assert(sizeof(BSPathingSolution) == 0xB0);

	// What the pathing threads answer a request with.
	class BSActorPathingMessage
	{
	public:
		// members
		PATHING_MESSAGE_TYPE               type{ PATHING_MESSAGE_TYPE::kUndefined };  // 00
		BSTSmartPointer<BSPathingRequest>  request;                                   // 08
		BSTSmartPointer<BSPathingSolution> solution;                                  // 10
	};
	static_assert(sizeof(BSActorPathingMessage) == 0x18);

	class BSActorPathingMessageQueue :
		public BSIntrusiveRefCounted  // 00
	{
	public:
		F4_HEAP_REDEFINE_NEW(BSActorPathingMessageQueue);

		// members
		BSTSmallArray<BSActorPathingMessage, 1> messages;      // 08
		BSSpinLock                              messagesLock;  // 30
	};
	static_assert(sizeof(BSActorPathingMessageQueue) == 0x38);

	class __declspec(novtable) IPathFollowerState
	{
	public:
		static constexpr auto RTTI{ RTTI::IPathFollowerState };
		static constexpr auto VTABLE{ VTABLE::IPathFollowerState };

		enum class PATH_FOLLOWER_STATE_RESULT : std::uint32_t
		{
			kContinue = 0,
			kDone = 1
		};

		virtual ~IPathFollowerState();  // 00

		// add
		virtual PATH_FOLLOWER_STATE_RESULT Update(const PathFollowerStateUpdateData& a_data, MovementPlannerAgentReturnDataSmallDelta& a_planner, MovementTweenerAgentOutputData& a_tweener) = 0;  // 01
		virtual void                       SaveGame(BSPathingStreamWrite& a_dst, const ICheckEndReachedFunctorMapper& a_mapper) const = 0;                                                         // 02
		virtual void                       LoadGame(BSPathingStreamRead& a_src, const ICheckEndReachedFunctorMapper& a_mapper) = 0;                                                                // 03
	};
	static_assert(sizeof(IPathFollowerState) == 0x8);

	// A worldspace or an interior on a way through doors.
	struct ParentSpaceNode
	{
	public:
		// members
		bool           isWorldSpace;  // 00
		TESWorldSpace* worldSpace;    // 08
		TESObjectCELL* interiorCell;  // 10
	};
	static_assert(sizeof(ParentSpaceNode) == 0x18);

	struct TeleportLink
	{
	public:
		// members
		TESObjectREFR* door;                  // 00
		NiPoint3       doorTeleportLocation;  // 08
	};
	static_assert(sizeof(TeleportLink) == 0x18);

	// The way between two places through load doors: the spaces it crosses and the doors between them.
	struct TeleportPath
	{
	public:
		// members
		BSTArray<ParentSpaceNode> spaces;                 // 00
		BSTArray<TeleportLink>    doors;                  // 18
		NiPoint3                  start;                  // 30
		NiPoint3                  end;                    // 3C
		bool                      worldMapOnly{ false };  // 48
	};
	static_assert(sizeof(TeleportPath) == 0x50);
}
