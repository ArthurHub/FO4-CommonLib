#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/TESCondition.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	enum class PTYPE : std::int32_t;

	enum class PACK_EVENT_ACTION_TYPE
	{
		kBegin = 0,
		kEnd = 1,
		kChange = 2,
		kPatrol = 3,
		kTotal = 4
	};

	// The kinds of object a package looks for.
	enum class PACKAGE_OBJECT_TYPE
	{
		kNone = 0x0,
		kActi = 0x1,
		kArmo = 0x2,
		kBook = 0x3,
		kCont = 0x4,
		kDoor = 0x5,
		kIngr = 0x6,
		kLigh = 0x7,
		kMisc = 0x8,
		kFlor = 0x9,
		kFurn = 0xA,
		kWeap = 0xB,
		kAmmo = 0xC,
		kKeym = 0xD,
		kAlch = 0xE,
		kFood = 0xF,
		kClot = 0x10,
		kWear = 0x11,
		kWeapNone = 0x12,
		kWeapMelee = 0x13,
		kWeapRanged = 0x14,
		kSpell = 0x15,
		kSpellRanged = 0x16,
		kSpellTouch = 0x17,
		kSpellSelf = 0x18,
		kActor = 0x19,
		kFurnBed = 0x1A,
		kFurnChair = 0x1B,
		kShout = 0x1C,
		kHeadtrack = 0x1D
	};

	// The kinds of package by the procedures they run: the index into TESPackage::GetProcedureLists. 33, 48, 49 and 50 run a custom
	// procedure as 46 does, and what tells them apart isn't known.
	enum class PACKAGE_PROCEDURE_TYPE
	{
		kNone = -1,
		kExploreTravel = 0,
		kExploreWander = 1,
		kExploreActivate = 2,
		kExploreAcquire = 3,
		kSleep = 4,
		kEat = 5,
		kFollowWithEscort = 6,
		kAmbushFollow = 7,
		kEscortActor = 8,
		kEscortObject = 9,
		kDialogue = 10,
		kAlarm = 11,
		kActivate = 12,
		kGreet = 13,
		kObserveCombat = 14,
		kObserveDialogue = 15,
		kTalkToDead = 16,
		kFlee = 17,
		kTrespass = 18,
		kGetUp = 19,
		kExploreNPC = 20,
		kMount = 21,
		kDismount = 22,
		kDoNothing = 23,
		kExploreAcquireGeneric = 24,
		kAccompany = 25,
		kUseItemAt = 26,
		kVampireFeed = 27,
		kAmbush = 28,
		kSurface = 29,
		kFleeNonCombat = 30,
		kSearch = 31,
		kClearMountPosition = 32,
		kAvoidReference = 34,
		kSandbox = 35,
		kPatrol = 36,
		kBumpReaction = 37,
		kGrenadeMineReaction = 38,
		kGuard = 39,
		kStealWarn = 40,
		kPickpocketWarn = 41,
		kUseWeapon = 42,
		kFollowWithoutEscort = 43,
		kMovementBlocked = 44,
		kCannibal = 45,
		kCustom = 46,
		kLanding = 47,
		kClearPowerArmorExit = 51,
		kTotal = 52,
	};

	// One step of a package, as TESPackage::GetProcedureLists has them.
	enum class PACKAGE_PROCEDURE : std::int32_t
	{
		kTravel = 0,
		kWander = 1,
		kActivate = 2,
		kAcquire = 3,
		kSleep = 4,
		kEat = 5,
		kFollow = 6,
		kEscort = 7,
		kAlarm = 8,
		kFlee = 9,
		kYield = 10,
		kDialogue = 11,
		kWait = 12,
		kTravelTarget = 13,
		kPursue = 14,
		kGreet = 15,
		kCreateFollow = 16,
		kObserveCombat = 17,
		kObserveDialogue = 18,
		kGreetDead = 19,
		kWarn = 20,
		kGetUp = 21,
		kMountHorse = 22,
		kDismountHorse = 23,
		kDoNothing = 24,
		kNotify = 25,
		kAccompany = 26,
		kUseItemAt = 27,
		kFeed = 28,
		kAmbushWait = 29,
		kSurface = 30,
		kWaitForSpell = 31,
		kChooseCast = 32,
		kFleeNonCombat = 33,
		kRemoveWornItems = 34,
		kSearch = 35,
		kClearMountPosition = 36,
		kAvoidReference = 38,
		kUnequipArmor = 39,
		kTakeBackItem = 40,
		kSandbox = 41,
		kUseIdleMarker = 42,
		kPatrol = 43,
		kBumpReaction = 44,
		kGrenadeMinePickupThrow = 45,
		kGuard = 46,
		kAlertSearch = 47,
		kDialogueActivate = 48,
		kUseWeapon = 49,
		kMovementBlocked = 50,
		kCannibalFeed = 51,
		kCustom = 52,
		kLand = 53,
		kClearPowerArmorExit = 54,
		kDone = 55  // ends a list
	};

	enum class TOPIC_MODE;

	class Crime;
	class NiAVObject;
	class PackageLocation;
	class PackageTarget;

	struct PACKAGE_DATA
	{
	public:
		// members
		std::uint32_t packFlags;              // 0
		std::int8_t   packType;               // 4
		std::int8_t   interruptOverrideType;  // 5
		std::int8_t   maxSpeed;               // 6
		std::uint16_t foBehaviorFlags;        // 8
		std::uint16_t packageSpecificFlags;   // A
	};
	static_assert(sizeof(PACKAGE_DATA) == 0xC);

	struct PACK_SCHED_DATA
	{
	public:
		// members
		std::int8_t  month;      // 0
		std::int8_t  dayOfWeek;  // 1
		std::int8_t  date;       // 2
		std::int8_t  hour;       // 3
		std::int8_t  min;        // 4
		std::int32_t duration;   // 8
	};
	static_assert(sizeof(PACK_SCHED_DATA) == 0xC);

	class PackageSchedule
	{
	public:
		// psData.hour plus psData.min times a constant (1/60).
		[[nodiscard]] float GetPackageStartTime() const
		{
			using func_t = decltype(&PackageSchedule::GetPackageStartTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(969687, 2211945) };  // VR: tested
			return func(this);
		}

		/**
		 * Takes over another schedule. Nothing happens for null.
		 */
		void Copy(PackageSchedule* a_other)
		{
			using func_t = decltype(&PackageSchedule::Copy);
			static REL::Relocation<func_t> func{ REL::RelocationID(704311, 2211946) };  // VR: tested
			return func(this, a_other);
		}

		// members
		PACK_SCHED_DATA psData;  // 0
	};
	static_assert(sizeof(PackageSchedule) == 0xC);

	class BGSTopicSubtypeUnion
	{
	public:
		enum class TOPIC_MODE;

		// members
		REX::EnumSet<TOPIC_MODE, std::int32_t> mode;  // 0
		union
		{
			DIALOGUE_SUBTYPE generalTopicSubtype;
			std::uint32_t    specificTopicID;
		};  // 4
	};
	static_assert(sizeof(BGSTopicSubtypeUnion) == 0x8);

	class PackageEventAction
	{
	public:
		// members
		TESIdleForm*                                       idle;               // 00
		REX::EnumSet<PACK_EVENT_ACTION_TYPE, std::int32_t> type;               // 08
		BGSTopicSubtypeUnion                               topicSubtypeUnion;  // 0C
	};
	static_assert(sizeof(PackageEventAction) == 0x18);

	class __declspec(novtable) TESPackage :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESPackage };
		static constexpr auto VTABLE{ VTABLE::TESPackage };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPACK };

		// add
		virtual bool IsActorAtLocation(Actor* a_ctor, bool a_ignoredistance, float a_extraRadius, bool a_infurniture);                                      // 4A
		virtual bool IsActorAtSecondLocation(Actor* a_mobileObject, Actor* a_packageowner, bool a_ignoredistance, float a_otherRadius, bool bInfurniture);  // 4B
		virtual bool IsActorAtRefTarget(Actor* a_mobileObject, std::int32_t a_extraRadius);                                                                 // 4C
		virtual bool IsTargetAtLocation(Actor* a_actor, std::int32_t a_extraRadius);                                                                        // 4D
		virtual bool IsPackageOwner(Actor*) { return true; }                                                                                                // 4E

		/**
		 * Where the package has the actor be. For one with no location the place a_actor's package started at, and the world's origin
		 * without an actor.
		 */
		[[nodiscard]] NiPoint3 GetLocationCoord(Actor* a_actor)
		{
			using func_t = decltype(&TESPackage::GetLocationCoord);
			static REL::Relocation<func_t> func{ REL::RelocationID(479761, 2211712) };  // VR: checked
			return func(this, a_actor);
		}

		// How near to its location, or to its second one, the actor has to be.
		[[nodiscard]] float GetPackageRadiusActorToLocation(Actor* a_actor, bool a_secondLocation)
		{
			using func_t = decltype(&TESPackage::GetPackageRadiusActorToLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(479983, 2211752) };  // VR: checked
			return func(this, a_actor, a_secondLocation);
		}

		static constexpr std::size_t PROCEDURE_LIST_COUNT{ 52 };

		/**
		* PROCEDURE_LIST_COUNT lists, one per procedureType: the procedures a package of that type runs, in order, ended
		* by PACKAGE_PROCEDURE::kDone. The running procedure is the running package's list at AIProcess::GetProcedureIndexRunning.
		*/
		[[nodiscard]] static const std::int32_t* const* GetProcedureLists()
		{
			static REL::Relocation<const std::int32_t* const*> lists{ REL::RelocationID(476717, 2664288) };  // VR: tested
			return lists.get();
		}

		/**
		 * Makes a package of the type's own class on the game's heap, without a form ID.
		 */
		[[nodiscard]] static TESPackage* CreatePackage(PTYPE a_type)
		{
			using func_t = decltype(&TESPackage::CreatePackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(884776, 2211661) };  // VR: tested
			return func(a_type);
		}

		/**
		 * Changes the package's type, drops the data, location and target the new type has no use for and makes those it needs.
		 * kFind is taken as kExplore. Nothing for the type it has.
		 */
		void SetPackType(PTYPE a_type)
		{
			using func_t = decltype(&TESPackage::SetPackType);
			static REL::Relocation<func_t> func{ REL::RelocationID(308433, 2211680) };  // VR: verified
			return func(this, a_type);
		}

		/**
		 * Copies a_location into the package; null removes the package's.
		 */
		void SetPackageLocation(PackageLocation* a_location)
		{
			using func_t = decltype(&TESPackage::SetPackageLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1210699, 2211681) };  // VR: verified
			return func(this, a_location);
		}

		/**
		 * Copies a_target into the package; null removes the package's.
		 */
		void SetPackageTarget(PackageTarget* a_target)
		{
			using func_t = decltype(&TESPackage::SetPackageTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(464110, 2211683) };  // VR: tested
			return func(this, a_target);
		}

		/**
		 * Whether the actor may run the package now.
		 */
		[[nodiscard]] bool QualifyAsCurrentPackage(Actor* a_actor)
		{
			using func_t = decltype(&TESPackage::QualifyAsCurrentPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(337771, 2211747) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * Works out the package's procedure from its type, target and location for a_ref, which runs it. Needed once for a package a
		 * mod makes, before an actor gets it.
		 */
		void CalculateProcedureType(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESPackage::CalculateProcedureType);
			static REL::Relocation<func_t> func{ REL::RelocationID(851375, 2211735) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Whether the package is of a type that interrupts another one.
		 */
		[[nodiscard]] bool IsInterruptPackage()
		{
			using func_t = decltype(&TESPackage::IsInterruptPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1383213, 2211734) };  // VR: checked
			return func(this);
		}

		/**
		 * The reference a package's location is near to: the one it names, the actor's linked one, or the actor itself, which a package
		 * without a location gives too. Null when the location's reference isn't there.
		 */
		[[nodiscard]] TESObjectREFR* GetLocationReference(Actor* a_actor)
		{
			using func_t = decltype(&TESPackage::GetLocationReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(691139, 2211715) };  // VR: tested
			return func(this, a_actor);
		}

		// members
		PACKAGE_DATA                                       data;            // 20
		TESPackageData*                                    packData;        // 30
		PackageLocation*                                   packLoc;         // 38
		PackageTarget*                                     packTarg;        // 40
		BGSIdleCollection*                                 idleCollection;  // 48
		PackageSchedule                                    packSched;       // 50
		TESCondition                                       packConditions;  // 60
		TESCombatStyle*                                    combatStyle;     // 68
		TESQuest*                                          ownerQuest;      // 70
		PackageEventAction                                 onBegin;         // 78
		PackageEventAction                                 onEnd;           // 90
		PackageEventAction                                 onChange;        // A8
		REX::EnumSet<PACKAGE_PROCEDURE_TYPE, std::int32_t> procedureType;   // C0
		std::uint32_t                                      refCount;        // C4
	};
	static_assert(sizeof(TESPackage) == 0xC8);

	class __declspec(novtable) AlarmPackage :
		public TESPackage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AlarmPackage };
		static constexpr auto VTABLE{ VTABLE::AlarmPackage };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPACK };

		// members
		BSSimpleList<Crime*> crimes;      // C8
		bool                 forceGreet;  // D8
	};
	static_assert(sizeof(AlarmPackage) == 0xE0);

	class __declspec(novtable) DialoguePackage :
		public TESPackage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DialoguePackage };
		static constexpr auto VTABLE{ VTABLE::DialoguePackage };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPACK };

		// members
		ActorHandle     talkingActor;      // C8
		ObjectRefHandle genericSecondLoc;  // CC
		ActorHandle     actor;             // D0
		ActorHandle     targetActor;       // D4
		bool            actorHeadTrack;    // D8
		bool            createdPack;       // D9
		float           eventWaitTimer;    // DC
		float           listenTimer;       // E0
		bool            sceneGenerated;    // E4
	};
	static_assert(sizeof(DialoguePackage) == 0xE8);

	class __declspec(novtable) FleePackage :
		public TESPackage  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::FleePackage };
		static constexpr auto VTABLE{ VTABLE::FleePackage };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPACK };

		// members
		BSTArray<ObjectRefHandle> avoidRefs;      // 0C8
		NiPoint3                  fleePoint;      // 0E0
		float                     fleeTimer;      // 0EC
		ObjectRefHandle           teleportDoor;   // 0F0
		ObjectRefHandle           refFleeTo;      // 0F4
		bool                      evaluatePoint;  // 0F8
		bool                      combatMode;     // 0F9
		bool                      fleeSucceeded;  // 0FA
		bool                      knowstarget;    // 0FB
		bool                      usehorse;       // 0FC
	};
	static_assert(sizeof(FleePackage) == 0x100);

	class SpectatorThreatInfo
	{
	public:
		enum class THREAT_LEVEL
		{
			kNone = 0,
			kMeleeWeapons = 1,
			kProjectileWeapons = 2,
			kExplosion = 3,
			kInsane = 4
		};

		// members
		ActorHandle                              source;              // 00
		ActorHandle                              target;              // 04
		REX::EnumSet<THREAT_LEVEL, std::int32_t> threatLevel;         // 08
		std::time_t                              lastPerceivedTime;   // 10
		float                                    radius;              // 18
		NiPoint3                                 lastKnownPosSource;  // 1C
		NiPoint3                                 lastKnownPosTarget;  // 28
		bool                                     hasSource;           // 34
		bool                                     hasTarget;           // 35
		NiPointer<NiAVObject>                    debugGeometry;       // 38
	};
	static_assert(sizeof(SpectatorThreatInfo) == 0x40);

	class __declspec(novtable) SpectatorPackage :
		public TESPackage  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::SpectatorPackage };
		static constexpr auto VTABLE{ VTABLE::SpectatorPackage };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPACK };

		// members
		std::time_t                   lastPathRequestTime;  // 0C8
		float                         timer;                // 0D0
		float                         conversationTimer;    // 0D4
		float                         eventRadius;          // 0D8
		bool                          flagCompleted;        // 0DC
		NiPoint3                      eventCenter;          // 0E0
		BSTArray<SpectatorThreatInfo> threatInfoList;       // 0F0
		NiPointer<NiAVObject>         debugGeometry;        // 108
	};
	static_assert(sizeof(SpectatorPackage) == 0x110);

	class __declspec(novtable) TrespassPackage :
		public TESPackage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TrespassPackage };
		static constexpr auto VTABLE{ VTABLE::TrespassPackage };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPACK };

		// members
		float        warningtimer;  // C8
		std::int32_t warning;       // CC
		TESForm*     owner;         // D0
		std::int32_t crimeNumber;   // D9
		std::int32_t warninglevel;  // DC
		std::int32_t numberActors;  // E0
	};
	static_assert(sizeof(TrespassPackage) == 0xE8);
}
