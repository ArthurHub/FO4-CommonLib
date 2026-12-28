#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	// The player's misc stats, the Pip-Boy's General statistics ("Locations Discovered") and the game's own counters
	// ("Survival Denied", which the game raises as a save leaves Survival and the difficulty menu reads).
	class MiscStatManager
	{
	public:
		class FindStatByCRC;
		struct IMiscStatVisitor;
		// A misc stat's value by its name, as Papyrus Game.QueryStat reads it; false where the game has no stat of that
		// name.
		[[nodiscard]] static bool QueryStat(const BSFixedString& a_name, std::int32_t& a_value)
		{
			using func_t = decltype(&MiscStatManager::QueryStat);
			static REL::Relocation<func_t> func{ REL::RelocationID(1315743, 2194723) };  // VR: tested
			return func(a_name, a_value);
		}

		// Adds a_delta to a misc stat, as Papyrus Game.IncrementStat does, which passes a_notify true.
		static void ModVal(const BSFixedString& a_name, std::int32_t a_delta, bool a_notify)
		{
			using func_t = decltype(&MiscStatManager::ModVal);
			static REL::Relocation<func_t> func{ REL::RelocationID(811495, 2194720) };  // VR: tested
			return func(a_name, a_delta, a_notify);
		}

		/**
		 * A stat's page: the Pip-Boy's statistics, a settlement's (kWorkshop), or none (kHidden: counters and flags).
		 */
		enum class MISC_STAT_TYPE : std::uint32_t
		{
			kGeneral = 0,
			kQuest = 1,
			kCombat = 2,
			kCrafting = 3,
			kCrime = 4,
			kWorkshop = 5,
			kHidden = 7
		};

		/**
		 * Adds a stat, shown as a_text; one of that name stays as it is. ModVal and QueryStat work on names added.
		 */
		static void AddStat(MISC_STAT_TYPE a_type, const BSFixedString& a_name, const char* a_text, std::int32_t a_value, bool a_arg5)
		{
			using func_t = decltype(&MiscStatManager::AddStat);
			static REL::Relocation<func_t> func{ REL::RelocationID(784054, 2194724) };  // VR: tested
			return func(a_type, a_name, a_text, a_value, a_arg5);
		}

		/**
		 * AddStat, but a stat of that name gets a_value.
		 */
		static void SetStat(MISC_STAT_TYPE a_type, const BSFixedString& a_name, const char* a_text, std::int32_t a_value, bool a_arg5)
		{
			using func_t = decltype(&MiscStatManager::SetStat);
			static REL::Relocation<func_t> func{ REL::RelocationID(517839, 2194725) };  // VR: tested
			return func(a_type, a_name, a_text, a_value, a_arg5);
		}
	};

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) MiscStatManager::IMiscStatVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::MiscStatManager__IMiscStatVisitor };
		static constexpr auto VTABLE{ VTABLE::MiscStatManager__IMiscStatVisitor };

		// add
		virtual void Visit();  // 00 - PDB: MiscStatManager::FindStatByCRC::Visit(BSFixedString&,BSFixedString&,MiscStatManager::MISC_STAT_TYPE,int,bool)
	};
	static_assert(sizeof(MiscStatManager::IMiscStatVisitor) == 0x8);

	/**
	 * Finds a statistic of the game by the checksum of its name.
	 */
	class __declspec(novtable) MiscStatManager::FindStatByCRC :
		public MiscStatManager::IMiscStatVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MiscStatManager__FindStatByCRC };
		static constexpr auto VTABLE{ VTABLE::MiscStatManager__FindStatByCRC };

		// override (MiscStatManager::IMiscStatVisitor)
		void Visit() override;  // 00

		// members
		BSFixedString name;  // 08 - the stat's name, empty until it is found
		std::uint32_t crc;   // 10 - the checksum to look for
	};
	static_assert(sizeof(MiscStatManager::FindStatByCRC) == 0x18);
}
