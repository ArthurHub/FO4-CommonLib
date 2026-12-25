#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Scaleform/GFx/GFx_Player.h"

namespace RE
{
	class BGSInventoryItem;
	class EffectItem;
	class MagicItem;
	class TESForm;
	class TESObjectREFR;

	class HUDModeType;

	namespace InventoryUserUIUtils
	{
		namespace detail
		{
			inline void AddItemCardInfoEntry(
				Scaleform::GFx::Value& a_array,
				Scaleform::GFx::Value& a_newEntry,
				const BSFixedStringCS& a_textID,
				Scaleform::GFx::Value& a_value,
				float                  a_difference = 0.0F,
				float                  a_totalDamage = FLT_MAX,
				float                  a_compareDamage = FLT_MAX)
			{
				using func_t = decltype(&detail::AddItemCardInfoEntry);
				static REL::Relocation<func_t> func{ REL::RelocationID(489521, 2222648) };
				return func(a_array, a_newEntry, a_textID, a_value, a_difference, a_totalDamage, a_compareDamage);
			}
		}

		inline void AddItemCardInfoEntry(Scaleform::GFx::Value& a_array, Scaleform::GFx::Value& a_entry, const char* a_name, Scaleform::GFx::Value a_value, float a_difference, float a_totalValue = FLT_MAX, float a_comparisonValue = FLT_MAX)
		{
			detail::AddItemCardInfoEntry(a_array, a_entry, a_name, a_value, a_difference, a_totalValue, a_comparisonValue);
		}

		inline void AddItemCardInfoEntry(Scaleform::GFx::Value& a_array, Scaleform::GFx::Value& a_entry, const char* a_name = "", Scaleform::GFx::Value a_value = 0)
		{
			detail::AddItemCardInfoEntry(a_array, a_entry, a_name, a_value);
		}

		inline void AddItemCardInfoEntry(Scaleform::GFx::Value& a_array, const char* a_name, Scaleform::GFx::Value a_value)
		{
			Scaleform::GFx::Value entry;
			detail::AddItemCardInfoEntry(a_array, entry, a_name, a_value);
		}

		// Fills an item card: a_target gets an entry for each value of the item, with the difference to the compared items.
		inline void PopulateItemCardInfo_Helper(
			Scaleform::GFx::Value&                                                a_target,
			const BGSInventoryItem&                                               a_item,
			std::uint32_t                                                         a_stackID,
			const BSScrapArray<BSTTuple<const BGSInventoryItem*, std::uint32_t>>& a_compareItems,
			bool                                                                  a_compareArmorWeightAndValue)
		{
			using func_t = decltype(&InventoryUserUIUtils::PopulateItemCardInfo_Helper);
			static REL::Relocation<func_t> func{ REL::RelocationID(475551, 2222625) };  // VR: tested
			return func(a_target, a_item, a_stackID, a_compareItems, a_compareArmorWeightAndValue);
		}

		/**
		 * Whether an inventory menu shows the stack: the item has a name and is playable, and isn't hidden from the lists.
		 */
		[[nodiscard]] inline bool IsValidItem(const BGSInventoryItem& a_item, std::uint32_t a_stackID)
		{
			using func_t = decltype(&IsValidItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1567424, 2222621) };  // VR: checked
			return func(a_item, a_stackID);
		}
	}

	namespace MenuGameSettings
	{
		// Whether a form is the game's stimpak (its default object).
		[[nodiscard]] inline bool IsStimpak(const TESForm& a_form)
		{
			using func_t = decltype(&MenuGameSettings::IsStimpak);
			static REL::Relocation<func_t> func{ REL::RelocationID(364328, 2209104) };  // VR: tested
			return func(a_form);
		}
	}

	namespace StatsMenuUtils
	{
		inline void GetEffectDisplayInfo(MagicItem* a_item, EffectItem* a_effect, float& a_magnitude, float& a_duration)
		{
			using func_t = decltype(&StatsMenuUtils::GetEffectDisplayInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(294691, 2224586) };
			return func(a_item, a_effect, a_magnitude, a_duration);
		}
	}

	namespace UIUtils
	{
		using ComparisonItems = BSScrapArray<BSTTuple<const BGSInventoryItem*, std::uint32_t>>;

		inline void GetComparisonItems(const TESBoundObject* a_object, ComparisonItems& a_comparisonItems)
		{
			using func_t = decltype(&GetComparisonItems);
			// 1.10.984 and 1.11.x inline it into its callers: no function of its own there
			static REL::Relocation<func_t> func{ REL::RelocationID(593818, 0) };  // VR: tested
			return func(a_object, a_comparisonItems);
		}

		inline void PlayPipboySound(const char* a_soundName)
		{
			using func_t = decltype(&PlayPipboySound);
			static REL::Relocation<func_t> func{ REL::RelocationID(1320952, 2249706) };
			return func(a_soundName);
		}

		inline void PlayMenuSound(const char* a_soundName)
		{
			using func_t = decltype(&PlayMenuSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(1227993, 2249707) };
			return func(a_soundName);
		}

		// Whether the player has an item the workbench can work on; a workbench that needs none has it always.
		[[nodiscard]] inline bool HasRequiredInventoryForCraftingMenu(TESObjectREFR* a_furniture)
		{
			using func_t = decltype(&HasRequiredInventoryForCraftingMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(639634, 2249717) };  // VR: tested
			return func(a_furniture);
		}

		// Opens the menu of a workbench: cooking, armor, weapons, power armor or robots.
		inline void ShowCraftingMenu(TESObjectREFR* a_furniture)
		{
			using func_t = decltype(&ShowCraftingMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(877836, 2249718) };  // VR: tested
			return func(a_furniture);
		}
	}

	namespace UIUtils
	{
		/**
         * The health a_effect of a_item restores, as the item cards show it; 0 when a_effect is null or has no base
         * effect. a_arg3 (a float) is not mapped.
         */
		inline float GetEffectHPGain(MagicItem* a_item, EffectItem* a_effect, float a_arg3)
		{
			using func_t = decltype(&GetEffectHPGain);
			static REL::Relocation<func_t> func{ REL::RelocationID(1406687, 2249725) };  // VR: tested
			return func(a_item, a_effect, a_arg3);
		}
	}
}
