#pragma once

#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	/**
	 * Finds the item of an inventory with the best score; what derives from it gives the score.
	 */
	class __declspec(novtable) InventoryScoringFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::InventoryScoringFunctor };
		static constexpr auto VTABLE{ VTABLE::InventoryScoringFunctor };

		// add
		virtual void Unk_00();      // 00 - EvaluateObject
		virtual void Unk_01() = 0;  // 01

		// members
		const TESObjectREFR* user;       // 08 - who the item is for
		BGSObjectInstance    best;       // 10 - the best item so far
		std::uint32_t        bestCount;  // 20
		float                bestScore;  // 24 - the lowest float at first
	};
	static_assert(sizeof(InventoryScoringFunctor) == 0x28);

	/**
	 * Finds an actor's best ammunition. It adds no fields.
	 */
	class __declspec(novtable) GetBestAmmoFunctor :
		public InventoryScoringFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GetBestAmmoFunctor };
		static constexpr auto VTABLE{ VTABLE::GetBestAmmoFunctor };
	};
	static_assert(sizeof(GetBestAmmoFunctor) == 0x28);

	/**
	 * Finds the best armor for a slot. TESObjectREFR's search for an actor's best armor makes one on the stack.
	 */
	class __declspec(novtable) GetBestArmorFunctor :
		public InventoryScoringFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GetBestArmorFunctor };
		static constexpr auto VTABLE{ VTABLE::GetBestArmorFunctor };

		// members
		BIPED_OBJECT slot;           // 28
		bool         useCannotWear;  // 2C - counts armor the user can't wear, too
	};
	static_assert(sizeof(GetBestArmorFunctor) == 0x30);

	/**
	 * Finds an actor's best light. It adds no fields.
	 */
	class __declspec(novtable) GetBestLightFunctor :
		public InventoryScoringFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GetBestLightFunctor };
		static constexpr auto VTABLE{ VTABLE::GetBestLightFunctor };
	};
	static_assert(sizeof(GetBestLightFunctor) == 0x28);

	/**
	 * Finds an actor's best weapon for a kind of fight.
	 */
	class __declspec(novtable) GetBestWeaponFunctor :
		public InventoryScoringFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GetBestWeaponFunctor };
		static constexpr auto VTABLE{ VTABLE::GetBestWeaponFunctor };

		// members
		std::int32_t combatType;  // 28 - which kind of fight it is for
		std::int32_t weaponType;  // 2C
		std::int32_t slot;        // 30 - the biped slot, -1 for any
	};
	static_assert(sizeof(GetBestWeaponFunctor) == 0x38);
}
