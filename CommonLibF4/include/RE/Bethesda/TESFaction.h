#pragma once

#include "RE/Bethesda/AITimeStamp.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	class PackageLocation;
	class TESCondition;

	namespace PackageNS
	{
		enum class CRIME_TYPE
		{
			kSteal = 0,
			kPickpocket = 1,
			kTrespass = 2,
			kAttack = 3,
			kMurder = 4,
			kEscape = 5,
			kUnused = 6
		};
	}

	struct FACTION_DATA
	{
	public:
		// The flags the player's standing with the faction keeps, as Papyrus Faction.IsPlayerExpelled and the engine's
		// TESFaction::GetPCAnEnemy read them.
		enum Flag : std::uint32_t
		{
			kPlayerExpelled = 1 << 2,
			kPlayerEnemy = 1 << 3
		};

		// members
		std::uint32_t flags;  // 0
	};
	static_assert(sizeof(FACTION_DATA) == 0x4);

	struct FACTION_CRIME_DATA_VALUES
	{
	public:
		// members
		bool          arrest;               // 00
		bool          attackOnSight;        // 01
		std::uint16_t murderCrimeGold;      // 02
		std::uint16_t assaultCrimeGold;     // 04
		std::uint16_t trespassCrimeGold;    // 06
		std::uint16_t pickpocketCrimeGold;  // 08
		float         stealCrimeGoldMult;   // 0C
		std::uint16_t escapeCrimeGold;      // 10
		std::uint16_t unused;               // 12
	};
	static_assert(sizeof(FACTION_CRIME_DATA_VALUES) == 0x14);

	struct FACTION_CRIME_DATA
	{
	public:
		// members
		TESObjectREFR*            factionJailMarker;                // 00
		TESObjectREFR*            factionWaitMarker;                // 08
		TESObjectREFR*            factionStolenContainer;           // 10
		TESObjectREFR*            factionPlayerInventoryContainer;  // 18
		BGSListForm*              crimeGroup;                       // 20
		BGSOutfit*                jailOutfit;                       // 28
		FACTION_CRIME_DATA_VALUES crimevalues;                      // 30
	};
	static_assert(sizeof(FACTION_CRIME_DATA) == 0x48);

	struct FACTION_VENDOR_DATA_VALUES
	{
	public:
		// members
		std::uint16_t startHour;       // 0
		std::uint16_t endHour;         // 2
		std::uint32_t locationRadius;  // 4
		bool          buysStolen;      // 8
		bool          notBuySell;      // 9
		bool          buysNonStolen;   // A
	};
	static_assert(sizeof(FACTION_VENDOR_DATA_VALUES) == 0xC);

	struct FACTION_VENDOR_DATA
	{
	public:
		// members
		FACTION_VENDOR_DATA_VALUES vendorValues;       // 00
		PackageLocation*           vendorLocation;     // 10
		TESCondition*              vendorConditions;   // 18
		BGSListForm*               vendorSellBuyList;  // 20
		TESObjectREFR*             merchantContainer;  // 28
		std::uint32_t              lastDayReset;       // 30
	};
	static_assert(sizeof(FACTION_VENDOR_DATA) == 0x38);

	struct RANK_DATA
	{
	public:
		F4_HEAP_REDEFINE_NEW(RANK_DATA);

		// members
		BGSLocalizedString maleRankTitle;    // 00
		BGSLocalizedString femaleRankTitle;  // 08
		TESTexture         textureInsignia;  // 10
	};
	static_assert(sizeof(RANK_DATA) == 0x20);

	class __declspec(novtable) TESFaction :
		public TESForm,         // 000
		public TESFullName,     // 020
		public TESReactionForm  // 030
	{
	public:
		static constexpr auto RTTI{ RTTI::TESFaction };
		static constexpr auto VTABLE{ VTABLE::TESFaction };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kFACT };

		// Whether the player is an enemy of the faction, as Papyrus Faction.IsPlayerEnemy answers: kPlayerEnemy, which this
		// clears (and answers false) once the time it was set for (enemyFlagTimeStamp) has passed.
		[[nodiscard]] bool GetPCAnEnemy()
		{
			using func_t = decltype(&TESFaction::GetPCAnEnemy);
			static REL::Relocation<func_t> func{ REL::RelocationID(586385, 2207180) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool IsPlayerExpelled() const noexcept { return (data.flags & FACTION_DATA::kPlayerExpelled) != 0; }

		// Makes the player an enemy of the faction or not, as Papyrus Faction.SetPlayerEnemy does, which passes a_arg true.
		void SetPCAnEnemy(bool a_enemy, bool a_arg)
		{
			using func_t = decltype(&TESFaction::SetPCAnEnemy);
			static REL::Relocation<func_t> func{ REL::RelocationID(665891, 2207181) };  // VR: tested
			return func(this, a_enemy, a_arg);
		}

		// Sets or clears a FACTION_DATA flag and marks the form changed for the save; Papyrus Faction.SetPlayerExpelled
		// is SetFlag(kPlayerExpelled, a_expelled).
		void SetFlag(std::uint32_t a_flag, bool a_set)
		{
			using func_t = decltype(&TESFaction::SetFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(1046372, 2207201) };  // VR: tested
			return func(this, a_flag, a_set);
		}

		// Sets this faction's fight reaction toward another and marks it changed for the save (one way only). Papyrus
		// Faction.SetAlly and SetEnemy call it both ways (kAlly or kFriend, kEnemy or kNeutral), then
		// ProcessLists::ClearCachedFactionFightReactions.
		void SetFactionFightReaction(TESFaction* a_faction, FIGHT_REACTION a_reaction)
		{
			using func_t = decltype(&TESFaction::SetFactionFightReaction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1408390, 2207190) };  // VR: tested
			return func(this, a_faction, a_reaction);
		}

		/**
		 * Marks the player as resisting the faction's arrest from now on, and alerts its guards.
		 */
		void SetUpResistArrestTimeStamp()
		{
			using func_t = decltype(&TESFaction::SetUpResistArrestTimeStamp);
			static REL::Relocation<func_t> func{ REL::RelocationID(182804, 2207197) };  // VR: tested
			return func(this);
		}

		/**
		 * Restocks the faction's vendor chest when its days are over (iDaysToRespawnVendor); false when they aren't.
		 */
		bool TryResetVendorContainer()
		{
			using func_t = decltype(&TESFaction::TryResetVendorContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(707394, 2207175) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets the bounty this faction has on an NPC. 0 takes the NPC off the list.
		 */
		void SetCrimeGoldValue(TESNPC* a_npc, std::uint32_t a_amount)
		{
			using func_t = decltype(&TESFaction::SetCrimeGoldValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1021765, 2207194) };  // VR: tested
			return func(this, a_npc, a_amount);
		}

		// members
		BSTHashMap<const TESNPC*, std::uint32_t>* crimeGoldMap;           // 50
		FACTION_DATA                              data;                   // 58
		FACTION_CRIME_DATA                        crimeData;              // 60
		FACTION_VENDOR_DATA                       vendorData;             // A8
		BSSimpleList<RANK_DATA*>                  rankDataList;           // E0
		std::int32_t                              majorCrime;             // F0
		std::int32_t                              minorCrime;             // F4
		AITimeStamp                               resistArrestTimeStamp;  // F8
		float                                     enemyFlagTimeStamp;     // FC
	};
	static_assert(sizeof(TESFaction) == 0x100);
}
