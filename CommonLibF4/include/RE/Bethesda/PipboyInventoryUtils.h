#pragma once

#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	namespace PipboyInventoryUtils
	{
		enum class PAPER_DOLL_ARMOR_SLOTS
		{
			kUnderwear = 0,
			kLeftLeg = 1,
			kRightLeg = 2,
			kLeftArm = 3,
			kRightArm = 4,
			kTorso = 5,
			kHelmet = 6,
			kGoggles = 7,
			kGasMask = 8
		};

		inline bool DoSlotsOverlap(const TESObjectARMO* a_armor1, const TESObjectARMO* a_armor2)
		{
			using func_t = decltype(&DoSlotsOverlap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1035436, 2225230) };
			return func(a_armor1, a_armor2);
		}

		inline void FillDamageTypeInfo(const BGSInventoryItem& a_item, const BGSInventoryItem::Stack* a_stack, BSScrapArray<BSTTuple<std::uint32_t, float>>& a_damageValuesPerType)
		{
			using func_t = decltype(&FillDamageTypeInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(928518, 2225234) };
			return func(a_item, a_stack, a_damageValuesPerType);
		}

		inline void FillResistTypeInfo(const BGSInventoryItem& a_item, const BGSInventoryItem::Stack* a_stack, BSScrapArray<BSTTuple<std::uint32_t, float>>& a_resistValuesPerType, float a_scale)
		{
			using func_t = decltype(&FillResistTypeInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1578434, 2225235) };
			return func(a_item, a_stack, a_resistValuesPerType, a_scale);
		}

		/**
		 * How many plus or minus marks an item card shows for a value next to the equipped item's: -3 to 3, 0 for about the same.
		 */
		[[nodiscard]] inline std::int32_t GetComparisonDiff(float a_new, float a_old)
		{
			using func_t = decltype(&GetComparisonDiff);
			static REL::Relocation<func_t> func{ REL::RelocationID(1322834, 2225238) };  // VR: checked
			return func(a_new, a_old);
		}

		/**
		 * The tabs of the Pip-Boy a stack belongs to, a bit each: 1 favorites, 2 weapons, 4 apparel, 8 aid, 200 misc, 400 junk, 800
		 * mods, 1000 ammo (hex).
		 */
		[[nodiscard]] inline std::uint32_t GetFilterFlag(const BGSInventoryItem* a_item, const BGSInventoryItem::Stack* a_stack)
		{
			using func_t = decltype(&GetFilterFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(458973, 2225237) };  // VR: checked
			return func(a_item, a_stack);
		}

		/**
		 * How a stack is worn, as the Pip-Boy marks it: 0 not worn, 1 worn; a weapon has 2 to 4 by its slots
		 * and equip type, some armor 5.
		 */
		[[nodiscard]] inline std::uint32_t GetEquipState(const BGSInventoryItem* a_item, const BGSInventoryItem::Stack* a_stack)
		{
			using func_t = decltype(&GetEquipState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1443740, 2225236) };  // VR: checked
			return func(a_item, a_stack);
		}

		/**
		 * Whether it is an armor in one of the slots 36 to 40, the layer under the armor pieces.
		 */
		[[nodiscard]] inline bool IsUnderwear(const TESBoundObject* a_object)
		{
			using func_t = decltype(&IsUnderwear);
			static REL::Relocation<func_t> func{ REL::RelocationID(64819, 2225231) };  // VR: checked
			return func(a_object);
		}

		/**
		 * Whether an armor belongs in a slot of the paper doll.
		 */
		[[nodiscard]] inline bool MatchesSlot(const TESObjectARMO* a_armor, PAPER_DOLL_ARMOR_SLOTS a_slot)
		{
			using func_t = decltype(&MatchesSlot);
			static REL::Relocation<func_t> func{ REL::RelocationID(106145, 2225228) };  // VR: checked
			return func(a_armor, a_slot);
		}
	}
}
