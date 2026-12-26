#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * One value that a kind of story event carries. A quest that the event starts reads it by its code.
	 */
	struct BGSStoryEventMember
	{
	public:
		enum class DATA_TYPE : std::int32_t
		{
			kReference = 0,  // an ObjectRefHandle
			kForm = 1,
			kLocation = 2,
			kValue = 3,  // 32 bits
			kKeyword = 4
		};

		// members
		REX::EnumSet<DATA_TYPE, std::int32_t> type;  // 00
		std::uint32_t                         code;  // 04 - its two letters, such as R1
		BSStringT<char>                       name;  // 08
	};
	static_assert(sizeof(BGSStoryEventMember) == 0x18);

	/**
	 * A kind of story event: its four-letter code, its values in the order of the event's struct, and its name.
	 */
	class BGSRegisteredStoryEvent
	{
	public:
		// members
		std::uint32_t                  code;       // 00 - the four letters, such as KILL
		BSTArray<BGSStoryEventMember>* members;    // 08
		BSStringT<char>                name;       // 10
		bool                           immediate;  // 20
	};
	static_assert(sizeof(BGSRegisteredStoryEvent) == 0x28);

	class BGSStoryEvent
	{
	public:
		// members
		std::uint32_t id;              // 00
		std::uint32_t index;           // 04
		std::uint64_t memberArray[6];  // 08
	};
	static_assert(sizeof(BGSStoryEvent) == 0x38);

	class BGSStoryEventManager :
		public BSTSingletonImplicit<BGSStoryEventManager>
	{
	public:
		[[nodiscard]] static BGSStoryEventManager* GetSingleton()
		{
			static REL::Relocation<BGSStoryEventManager**> singleton{ REL::RelocationID(1160067, 2693504, 1160067, 4800796) };
			return *singleton;
		}

		std::uint32_t AddEvent(std::uint32_t a_index, const void* a_event)
		{
			using func_t = std::uint32_t (BGSStoryEventManager::*)(std::uint32_t, const void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(312533, 2214088) };
			return func(this, a_index, a_event);
		}

		template <class T>
		std::uint32_t AddEvent(const T& a_event)
		{
			return AddEvent(T::EVENT_INDEX(), &a_event);
		}

		// members
		BSTArray<BGSRegisteredStoryEvent>        registeredEventArray;  // 00
		BSTHashMap<std::uint32_t, std::uint32_t> registeredEventIDMap;  // 18
		BSTArray<BGSStoryEvent>                  eventArray;            // 48
		BSSpinLock                               eventArrayLock;        // 60
	};
	static_assert(sizeof(BGSStoryEventManager) == 0x68);

	struct BGSCraftItemEvent
	{
	public:
		BGSCraftItemEvent(TESObjectREFR* a_workbench, BGSLocation* a_location, TESForm* a_baseObject) :
			location(a_location), createdItemBase(a_baseObject)
		{
			if (a_workbench) {
				workbench = a_workbench->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1382765, 2663409) };
			return *eventIdx;
		}

		// members
		ObjectRefHandle workbench;        // 00
		BGSLocation*    location;         // 08
		TESForm*        createdItemBase;  // 10
	};
	static_assert(sizeof(BGSCraftItemEvent) == 0x18);

	struct BGSHackTerminal
	{
	public:
		BGSHackTerminal(TESObjectREFR* a_terminal, std::uint32_t a_success) :
			success(a_success)
		{
			if (a_terminal) {
				terminal = a_terminal->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1186942, 2663434) };
			return *eventIdx;
		}

		// members
		ObjectRefHandle terminal;  // 00
		std::uint32_t   success;   // 04
	};
	static_assert(sizeof(BGSHackTerminal) == 0x08);

	/**
	 * The story event of a pickpocket attempt: the victim and whether it succeeded.
	 */
	struct BGSPickPocketEvent
	{
	public:
		BGSPickPocketEvent(TESObjectREFR* a_target, std::uint32_t a_success) :
			success(a_success)
		{
			if (a_target) {
				target = a_target->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(505459, 2663435) };  // VR: tested
			return *eventIdx;
		}

		// members
		ObjectRefHandle target;   // 00
		std::uint32_t   success;  // 04
	};
	static_assert(sizeof(BGSPickPocketEvent) == 0x08);

	struct BGSPickLockEvent
	{
	public:
		BGSPickLockEvent(TESObjectREFR* a_actor, TESObjectREFR* a_lockRef, bool a_isCrime)
		{
			ctor(a_actor, a_lockRef, a_isCrime);
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(701969, 2663410) };
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;       // 00
		ObjectRefHandle lockObject;  // 04
		std::uint32_t   isCrime;     // 08

	private:
		BGSPickLockEvent* ctor(TESObjectREFR* a_actor, TESObjectREFR* a_lockRef, bool a_isCrime)
		{
			using func_t = decltype(&BGSPickLockEvent::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(193329, 2214021) };
			return func(this, a_actor, a_lockRef, a_isCrime);
		}
	};
	static_assert(sizeof(BGSPickLockEvent) == 0x0C);

	/**
	 * The story event of an attack on an actor (the engine's own spelling is BGSAssualtActorEvent); crime is the crime's
	 * type.
	 */
	struct BGSAssaultActorEvent
	{
	public:
		BGSAssaultActorEvent(TESObjectREFR* a_victim, TESObjectREFR* a_attacker, BGSLocation* a_location, std::uint32_t a_crime) :
			location(a_location), crime(a_crime)
		{
			if (a_victim) {
				victim = a_victim->GetHandle();
			}
			if (a_attacker) {
				attacker = a_attacker->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(355870, 2663399) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle victim;    // 00
		ObjectRefHandle attacker;  // 04
		BGSLocation*    location;  // 08
		std::uint32_t   crime;     // 10
	};
	static_assert(sizeof(BGSAssaultActorEvent) == 0x18);

	/**
	 * The story event of an actor's death by a killer; relationshipRank is the victim's rank to the killer before it.
	 */
	struct BGSKillActorEvent
	{
	public:
		BGSKillActorEvent(TESObjectREFR* a_victim, TESObjectREFR* a_killer, BGSLocation* a_location, std::uint32_t a_crimeStatus, std::uint32_t a_relationshipRank) :
			location(a_location), crimeStatus(a_crimeStatus), relationshipRank(a_relationshipRank)
		{
			if (a_victim) {
				victim = a_victim->GetHandle();
			}
			if (a_killer) {
				killer = a_killer->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1037338, 2663398) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle victim;            // 00
		ObjectRefHandle killer;            // 04
		BGSLocation*    location;          // 08
		std::uint32_t   crimeStatus;       // 10
		std::uint32_t   relationshipRank;  // 14
	};
	static_assert(sizeof(BGSKillActorEvent) == 0x18);

	/**
	 * The story event of a mine set off by the victim.
	 */
	struct BGSTriggerMineExplosionEvent
	{
	public:
		BGSTriggerMineExplosionEvent(TESObjectREFR* a_victim, TESObjectREFR* a_mine)
		{
			if (a_victim) {
				victim = a_victim->GetHandle();
			}
			if (a_mine) {
				mine = a_mine->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1256916, 2663400) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle victim;  // 00
		ObjectRefHandle mine;    // 04
	};
	static_assert(sizeof(BGSTriggerMineExplosionEvent) == 0x08);

	/**
	 * The story event of an item that went into the player's inventory.
	 */
	struct BGSAddToPlayerInventoryEvent
	{
	public:
		BGSAddToPlayerInventoryEvent(TESObjectREFR* a_ownerRef, TESObjectREFR* a_originalContainer, BGSLocation* a_location, TESForm* a_object, std::uint32_t a_acquireType, std::uint32_t a_itemValue) :
			location(a_location), object(a_object), acquireType(a_acquireType), itemValue(a_itemValue)
		{
			if (a_ownerRef) {
				ownerRef = a_ownerRef->GetHandle();
			}
			if (a_originalContainer) {
				originalContainer = a_originalContainer->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1163657, 2663407) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle ownerRef;           // 00
		ObjectRefHandle originalContainer;  // 04
		BGSLocation*    location;           // 08
		TESForm*        object;             // 10
		std::uint32_t   acquireType;        // 18
		std::uint32_t   itemValue;          // 1C
	};
	static_assert(sizeof(BGSAddToPlayerInventoryEvent) == 0x20);

	/**
	 * The story event of an arrest.
	 */
	struct BGSArrestEvent
	{
	public:
		BGSArrestEvent(TESObjectREFR* a_arrestingGuard, TESObjectREFR* a_criminal, BGSLocation* a_location, std::uint32_t a_crimeType) :
			location(a_location), crimeType(a_crimeType)
		{
			if (a_arrestingGuard) {
				arrestingGuard = a_arrestingGuard->GetHandle();
			}
			if (a_criminal) {
				criminal = a_criminal->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(309362, 2663427) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle arrestingGuard;  // 00
		ObjectRefHandle criminal;        // 04
		BGSLocation*    location;        // 08
		std::uint32_t   crimeType;       // 10
	};
	static_assert(sizeof(BGSArrestEvent) == 0x18);

	/**
	 * The story event of an actor that sees an attraction object.
	 */
	struct BGSAttractionObject
	{
	public:
		BGSAttractionObject(TESObjectREFR* a_actor, TESObjectREFR* a_object, BGSLocation* a_location, std::uint32_t a_commanded) :
			location(a_location), commanded(a_commanded)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
			if (a_object) {
				object = a_object->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(967451, 2663432) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;      // 00
		ObjectRefHandle object;     // 04
		BGSLocation*    location;   // 08
		std::uint32_t   commanded;  // 10
	};
	static_assert(sizeof(BGSAttractionObject) == 0x18);

	/**
	 * The story event of a bribe the actor took.
	 */
	struct BGSBribeNPCEvent
	{
	public:
		BGSBribeNPCEvent(TESObjectREFR* a_actor, std::uint32_t a_goldValue) :
			goldValue(a_goldValue)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(113293, 2663418) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;      // 00
		std::uint32_t   goldValue;  // 04
	};
	static_assert(sizeof(BGSBribeNPCEvent) == 0x08);

	/**
	 * The story event of a spell that was cast.
	 */
	struct BGSCastMagicEvent
	{
	public:
		BGSCastMagicEvent(TESObjectREFR* a_castingActor, TESObjectREFR* a_spellTarget, BGSLocation* a_location, TESForm* a_spell) :
			location(a_location), spell(a_spell)
		{
			if (a_castingActor) {
				castingActor = a_castingActor->GetHandle();
			}
			if (a_spellTarget) {
				spellTarget = a_spellTarget->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1210444, 2663428) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle castingActor;  // 00
		ObjectRefHandle spellTarget;   // 04
		BGSLocation*    location;      // 08
		TESForm*        spell;         // 10
	};
	static_assert(sizeof(BGSCastMagicEvent) == 0x18);

	/**
	 * The story event of an actor that moved from one location to another.
	 */
	struct BGSChangeLocationEvent
	{
	public:
		BGSChangeLocationEvent(TESObjectREFR* a_actor, BGSLocation* a_oldLocation, BGSLocation* a_newLocation) :
			oldLocation(a_oldLocation), newLocation(a_newLocation)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(528859, 2663401) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;        // 00
		BGSLocation*    oldLocation;  // 08
		BGSLocation*    newLocation;  // 10
	};
	static_assert(sizeof(BGSChangeLocationEvent) == 0x18);

	/**
	 * The story event of a location that was cleared.
	 */
	struct BGSClearLocationEvent
	{
	public:
		explicit BGSClearLocationEvent(BGSLocation* a_location) :
			location(a_location)
		{}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1406072, 2663402) };  // VR: checked
			return *eventIdx;
		}

		// members
		BGSLocation* location;  // 00
	};
	static_assert(sizeof(BGSClearLocationEvent) == 0x08);

	/**
	 * The story event of a bounty that a crime added.
	 */
	struct BGSCrimeGoldEvent
	{
	public:
		BGSCrimeGoldEvent(TESObjectREFR* a_victim, TESObjectREFR* a_criminal, TESForm* a_crimeFaction, std::uint32_t a_goldValue, std::uint32_t a_crimeType) :
			crimeFaction(a_crimeFaction), goldValue(a_goldValue), crimeType(a_crimeType)
		{
			if (a_victim) {
				victim = a_victim->GetHandle();
			}
			if (a_criminal) {
				criminal = a_criminal->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(990529, 2663426) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle victim;        // 00
		ObjectRefHandle criminal;      // 04
		TESForm*        crimeFaction;  // 08
		std::uint32_t   goldValue;     // 10
		std::uint32_t   crimeType;     // 14
	};
	static_assert(sizeof(BGSCrimeGoldEvent) == 0x18);

	/**
	 * The story event of an infection that was cured.
	 */
	struct BGSCureEvent
	{
	public:
		explicit BGSCureEvent(TESForm* a_infection) :
			infection(a_infection)
		{}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(920813, 2663412) };  // VR: checked
			return *eventIdx;
		}

		// members
		TESForm* infection;  // 00
	};
	static_assert(sizeof(BGSCureEvent) == 0x08);

	/**
	 * The story event of two actors that start a dialogue.
	 */
	struct BGSDialogueEvent
	{
	public:
		BGSDialogueEvent(BGSLocation* a_location, TESObjectREFR* a_actor1, TESObjectREFR* a_actor2) :
			location(a_location)
		{
			if (a_actor1) {
				actor1 = a_actor1->GetHandle();
			}
			if (a_actor2) {
				actor2 = a_actor2->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(43243, 2663404) };  // VR: checked
			return *eventIdx;
		}

		// members
		BGSLocation*    location;  // 00
		ObjectRefHandle actor1;    // 08
		ObjectRefHandle actor2;    // 0C
	};
	static_assert(sizeof(BGSDialogueEvent) == 0x10);

	/**
	 * The story event of an actor that finds a dead body.
	 */
	struct BGSDiscoverDeadBodyEvent
	{
	public:
		BGSDiscoverDeadBodyEvent(TESObjectREFR* a_actor, TESObjectREFR* a_deadActor, BGSLocation* a_location) :
			location(a_location)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
			if (a_deadActor) {
				deadActor = a_deadActor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1140233, 2663414) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;      // 00
		ObjectRefHandle deadActor;  // 04
		BGSLocation*    location;   // 08
	};
	static_assert(sizeof(BGSDiscoverDeadBodyEvent) == 0x10);

	/**
	 * The story event of an escape from jail.
	 */
	struct BGSEscapeJailEvent
	{
	public:
		BGSEscapeJailEvent(BGSLocation* a_location, TESForm* a_crimeGroup) :
			location(a_location), crimeGroup(a_crimeGroup)
		{}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(771655, 2663424) };  // VR: checked
			return *eventIdx;
		}

		// members
		BGSLocation* location;    // 00
		TESForm*     crimeGroup;  // 08
	};
	static_assert(sizeof(BGSEscapeJailEvent) == 0x10);

	/**
	 * The story event of the player activating an actor.
	 */
	struct BGSFavorEvent
	{
	public:
		BGSFavorEvent(BGSLocation* a_location, TESObjectREFR* a_actor) :
			location(a_location)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(262770, 2663406) };  // VR: checked
			return *eventIdx;
		}

		// members
		BGSLocation*    location;  // 00
		ObjectRefHandle actor;     // 08
	};
	static_assert(sizeof(BGSFavorEvent) == 0x10);

	/**
	 * The story event of an actor the player flattered.
	 */
	struct BGSFlatterNPCEvent
	{
	public:
		explicit BGSFlatterNPCEvent(TESObjectREFR* a_actor)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1014013, 2663419) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;  // 00
	};
	static_assert(sizeof(BGSFlatterNPCEvent) == 0x04);

	/**
	 * The story event of an actor that greets another.
	 */
	struct BGSHelloEvent
	{
	public:
		BGSHelloEvent(BGSLocation* a_location, TESObjectREFR* a_actor1, TESObjectREFR* a_actor2) :
			location(a_location)
		{
			if (a_actor1) {
				actor1 = a_actor1->GetHandle();
			}
			if (a_actor2) {
				actor2 = a_actor2->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(944155, 2663405) };  // VR: checked
			return *eventIdx;
		}

		// members
		BGSLocation*    location;  // 00
		ObjectRefHandle actor1;    // 08
		ObjectRefHandle actor2;    // 0C
	};
	static_assert(sizeof(BGSHelloEvent) == 0x10);

	/**
	 * The story event of the player's new level.
	 */
	struct BGSIncreaseLevelEvent
	{
	public:
		explicit BGSIncreaseLevelEvent(std::uint32_t a_newLevel) :
			newLevel(a_newLevel)
		{}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(575487, 2663415) };  // VR: checked
			return *eventIdx;
		}

		// members
		std::uint32_t newLevel;  // 00
	};
	static_assert(sizeof(BGSIncreaseLevelEvent) == 0x04);

	/**
	 * The story event of an infection the player caught.
	 */
	struct BGSInfectionEvent
	{
	public:
		BGSInfectionEvent(TESObjectREFR* a_transmittingActor, TESForm* a_infection) :
			infection(a_infection)
		{
			if (a_transmittingActor) {
				transmittingActor = a_transmittingActor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(19653, 2663411) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle transmittingActor;  // 00
		TESForm*        infection;          // 08
	};
	static_assert(sizeof(BGSInfectionEvent) == 0x10);

	/**
	 * The story event of an actor the player intimidated.
	 */
	struct BGSIntimidateNPCEvent
	{
	public:
		explicit BGSIntimidateNPCEvent(TESObjectREFR* a_actor)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(795005, 2663417) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;  // 00
	};
	static_assert(sizeof(BGSIntimidateNPCEvent) == 0x04);

	/**
	 * The story event of an actor that aims down the sights.
	 */
	struct BGSIronSights
	{
	public:
		BGSIronSights(TESObjectREFR* a_actor, TESForm* a_weapon) :
			weapon(a_weapon)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(285964, 2663433) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;   // 00
		TESForm*        weapon;  // 08
	};
	static_assert(sizeof(BGSIronSights) == 0x10);

	/**
	 * The story event of the player going to jail.
	 */
	struct BGSJailEvent
	{
	public:
		BGSJailEvent(TESObjectREFR* a_guard, TESForm* a_crimeGroup, BGSLocation* a_location, std::uint32_t a_crimeGold) :
			crimeGroup(a_crimeGroup), location(a_location), crimeGold(a_crimeGold)
		{
			if (a_guard) {
				guard = a_guard->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(552352, 2663422) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle guard;       // 00
		TESForm*        crimeGroup;  // 08
		BGSLocation*    location;    // 10
		std::uint32_t   crimeGold;   // 18
	};
	static_assert(sizeof(BGSJailEvent) == 0x20);

	/**
	 * The story event of a location that loaded.
	 */
	struct BGSLocationLoadedStoryEvent
	{
	public:
		explicit BGSLocationLoadedStoryEvent(BGSLocation* a_location) :
			location(a_location)
		{}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(748430, 2663430) };  // VR: checked
			return *eventIdx;
		}

		// members
		BGSLocation* location;  // 00
	};
	static_assert(sizeof(BGSLocationLoadedStoryEvent) == 0x08);

	/**
	 * The story event of an actor that learned a voice power.
	 */
	struct BGSNewVoicePowerEvent
	{
	public:
		BGSNewVoicePowerEvent(TESObjectREFR* a_actor, TESForm* a_voicePower) :
			voicePower(a_voicePower)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(239479, 2663413) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;       // 00
		TESForm*        voicePower;  // 08
	};
	static_assert(sizeof(BGSNewVoicePowerEvent) == 0x10);

	/**
	 * The story event of an actor that attached in a location.
	 */
	struct BGSOnActorAttachEvent
	{
	public:
		BGSOnActorAttachEvent(BGSLocation* a_location, TESObjectREFR* a_actor) :
			location(a_location)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(66772, 2663431) };  // VR: checked
			return *eventIdx;
		}

		// members
		BGSLocation*    location;  // 00
		ObjectRefHandle actor;     // 08
	};
	static_assert(sizeof(BGSOnActorAttachEvent) == 0x10);

	/**
	 * The story event of a fine paid to a guard.
	 */
	struct BGSPayFine
	{
	public:
		BGSPayFine(TESObjectREFR* a_criminal, TESObjectREFR* a_guard, TESForm* a_crimeGroup, std::uint32_t a_crimeGold) :
			crimeGroup(a_crimeGroup), crimeGold(a_crimeGold)
		{
			if (a_criminal) {
				criminal = a_criminal->GetHandle();
			}
			if (a_guard) {
				guard = a_guard->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1233594, 2663421) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle criminal;    // 00
		ObjectRefHandle guard;       // 04
		TESForm*        crimeGroup;  // 08
		std::uint32_t   crimeGold;   // 10
	};
	static_assert(sizeof(BGSPayFine) == 0x18);

	/**
	 * The story event of a favor the player got from an actor.
	 */
	struct BGSPlayerGetsFavorEvent
	{
	public:
		explicit BGSPlayerGetsFavorEvent(TESObjectREFR* a_actor)
		{
			if (a_actor) {
				actor = a_actor->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(332712, 2663420) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle actor;  // 00
	};
	static_assert(sizeof(BGSPlayerGetsFavorEvent) == 0x04);

	/**
	 * The story event of a relationship whose rank changed.
	 */
	struct BGSRelationshipChangeRankEvent
	{
	public:
		BGSRelationshipChangeRankEvent(TESObjectREFR* a_npc1, TESObjectREFR* a_npc2, std::uint32_t a_oldRelationship, std::uint32_t a_newRelationship) :
			oldRelationship(a_oldRelationship), newRelationship(a_newRelationship)
		{
			if (a_npc1) {
				npc1 = a_npc1->GetHandle();
			}
			if (a_npc2) {
				npc2 = a_npc2->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1476498, 2663416) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle npc1;             // 00
		ObjectRefHandle npc2;             // 04
		std::uint32_t   oldRelationship;  // 08
		std::uint32_t   newRelationship;  // 0C
	};
	static_assert(sizeof(BGSRelationshipChangeRankEvent) == 0x10);

	/**
	 * The story event of an item that left the player's inventory.
	 */
	struct BGSRemoveFromPlayerEvent
	{
	public:
		BGSRemoveFromPlayerEvent(TESObjectREFR* a_ownerRef, TESObjectREFR* a_item, BGSLocation* a_location, TESForm* a_object, std::uint32_t a_removeType, std::uint32_t a_itemValue) :
			location(a_location), object(a_object), removeType(a_removeType), itemValue(a_itemValue)
		{
			if (a_ownerRef) {
				ownerRef = a_ownerRef->GetHandle();
			}
			if (a_item) {
				item = a_item->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(482080, 2663408) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle ownerRef;    // 00
		ObjectRefHandle item;        // 04
		BGSLocation*    location;    // 08
		TESForm*        object;      // 10
		std::uint32_t   removeType;  // 18
		std::uint32_t   itemValue;   // 1C
	};
	static_assert(sizeof(BGSRemoveFromPlayerEvent) == 0x20);

	/**
	 * The story event that a script sends with Keyword.SendStoryEvent; the keyword picks the quests that may start.
	 */
	struct BGSScriptEvent
	{
	public:
		BGSScriptEvent(BGSKeyword* a_keyword, BGSLocation* a_location, TESObjectREFR* a_ref1, TESObjectREFR* a_ref2, std::uint32_t a_value1, std::uint32_t a_value2) :
			keyword(a_keyword), location(a_location), value1(a_value1), value2(a_value2)
		{
			if (a_ref1) {
				ref1 = a_ref1->GetHandle();
			}
			if (a_ref2) {
				ref2 = a_ref2->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(725199, 2663403) };  // VR: checked
			return *eventIdx;
		}

		// members
		BGSKeyword*     keyword;   // 00
		BGSLocation*    location;  // 08
		ObjectRefHandle ref1;      // 10
		ObjectRefHandle ref2;      // 14
		std::uint32_t   value1;    // 18
		std::uint32_t   value2;    // 1C
	};
	static_assert(sizeof(BGSScriptEvent) == 0x20);

	/**
	 * The story event of a sentence that was served.
	 */
	struct BGSServedTime
	{
	public:
		BGSServedTime(BGSLocation* a_location, TESForm* a_crimeGroup, std::uint32_t a_crimeGold, std::uint32_t a_daysInJail) :
			location(a_location), crimeGroup(a_crimeGroup), crimeGold(a_crimeGold), daysInJail(a_daysInJail)
		{}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1453033, 2663423) };  // VR: checked
			return *eventIdx;
		}

		// members
		BGSLocation*  location;    // 00
		TESForm*      crimeGroup;  // 08
		std::uint32_t crimeGold;   // 10
		std::uint32_t daysInJail;  // 14
	};
	static_assert(sizeof(BGSServedTime) == 0x18);

	/**
	 * The story event of a quest that starts.
	 */
	struct BGSStartQuestEvent
	{
	public:
		explicit BGSStartQuestEvent(TESForm* a_quest) :
			quest(a_quest)
		{}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(1429380, 2663429) };  // VR: checked
			return *eventIdx;
		}

		// members
		TESForm* quest;  // 00
	};
	static_assert(sizeof(BGSStartQuestEvent) == 0x08);

	/**
	 * The story event of a trespass.
	 */
	struct BGSTrespassEvent
	{
	public:
		BGSTrespassEvent(TESObjectREFR* a_victim, TESObjectREFR* a_trespasser, BGSLocation* a_location, std::uint32_t a_crime) :
			location(a_location), crime(a_crime)
		{
			if (a_victim) {
				victim = a_victim->GetHandle();
			}
			if (a_trespasser) {
				trespasser = a_trespasser->GetHandle();
			}
		}

		[[nodiscard]] static std::uint32_t EVENT_INDEX()
		{
			static REL::Relocation<std::uint32_t*> eventIdx{ REL::RelocationID(90057, 2663425) };  // VR: checked
			return *eventIdx;
		}

		// members
		ObjectRefHandle victim;      // 00
		ObjectRefHandle trespasser;  // 04
		BGSLocation*    location;    // 08
		std::uint32_t   crime;       // 10
	};
	static_assert(sizeof(BGSTrespassEvent) == 0x18);
}
