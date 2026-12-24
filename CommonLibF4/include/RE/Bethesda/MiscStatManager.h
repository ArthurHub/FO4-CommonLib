#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	// The player's misc stats, the Pip-Boy's General statistics ("Locations Discovered") and the game's own counters
	// ("Survival Denied", which the game raises as a save leaves Survival and the difficulty menu reads).
	class MiscStatManager
	{
	public:
		struct IMiscStatVisitor;
		// A misc stat's value by its name, as Papyrus Game.QueryStat reads it; false where the game has no stat of that
		// name.
		[[nodiscard]] static bool QueryStat(const BSFixedString& a_name, std::int32_t& a_value)
		{
			using func_t = decltype(&MiscStatManager::QueryStat);
			static REL::Relocation<func_t> func{ REL::RelocationID(1315743, 2194723) };  // VR: tested
			return func(a_name, a_value);
		}

		// Adds a_delta to a misc stat, as Papyrus Game.IncrementStat does, which passes a_arg true.
		static void ModVal(const BSFixedString& a_name, std::int32_t a_delta, bool a_arg)
		{
			using func_t = decltype(&MiscStatManager::ModVal);
			static REL::Relocation<func_t> func{ REL::RelocationID(811495, 2194720) };  // VR: tested
			return func(a_name, a_delta, a_arg);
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
}
