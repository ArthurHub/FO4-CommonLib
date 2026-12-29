#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Scaleform/GFx/GFx_Player.h"

namespace RE
{
	class BSGeometry;
	class NiCamera;

	class BGSInventoryItem;
	class BGSSoundDescriptorForm;
	class EffectItem;
	class MagicItem;
	class TESForm;
	class TESObjectREFR;

	class HUDModeType;

	enum class COMMAND_TYPE;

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
			static REL::Relocation<func_t> func{ REL::RelocationID(1567424, 2222621) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(639634, 2249717) };  // VR: checked
			return func(a_furniture);
		}

		// Opens the menu of a workbench: cooking, armor, weapons, power armor or robots.
		inline void ShowCraftingMenu(TESObjectREFR* a_furniture)
		{
			using func_t = decltype(&ShowCraftingMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(877836, 2249718) };  // VR: tested
			return func(a_furniture);
		}

		/**
		 * Plays a sound descriptor as a menu's sound; a_useUIOutput sends it through the UI's output model in place of its own.
		 */
		inline void PlayMenuSoundDescriptor(BGSSoundDescriptorForm* a_sound, bool a_useUIOutput)
		{
			using func_t = decltype(&PlayMenuSoundDescriptor);
			static REL::Relocation<func_t> func{ REL::RelocationID(602685, 2249708) };  // VR: checked
			return func(a_sound, a_useUIOutput);
		}

		/**
		 * Sets the text of a text field, as HTML or plain, in capitals if wanted.
		 */
		inline void SetText(Scaleform::GFx::Value& a_textField, const char* a_text, bool a_html, bool a_upperCase)
		{
			using func_t = decltype(&SetText);
			static REL::Relocation<func_t> func{ REL::RelocationID(1248145, 2249721) };  // VR: tested
			return func(a_textField, a_text, a_html, a_upperCase);
		}

		/**
		 * Makes a_value a string of the movie's own, a copy of a_text: safe after a_text is gone, which a plain string value isn't.
		 */
		inline void CreateManagedString(Scaleform::GFx::Movie& a_movie, Scaleform::GFx::Value* a_value, const char* a_text)
		{
			using func_t = decltype(&CreateManagedString);
			static REL::Relocation<func_t> func{ REL::RelocationID(916100, 2249720) };  // VR: tested
			return func(a_movie, a_value, a_text);
		}

		/**
		 * The HTML that shows the button of a user event ("Activate") for the device in use; a_size is the icon's, 0 for the
		 * text's. False for an event with no button. 1.11.x has no such function.
		 */
		[[nodiscard]] inline bool GetButtonHTMLFromUserEvent(const BSFixedStringCS& a_userEvent, BSStringT<char>& a_html, std::uint32_t a_size)
		{
			using func_t = decltype(&GetButtonHTMLFromUserEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(879232, 2249713, 879232, 0) };  // VR: tested
			return func(a_userEvent, a_html, a_size);
		}

		/**
		 * What the HUD calls a command given to a follower on a_target ("Follow", "Sleep"); null for none.
		 */
		[[nodiscard]] inline const char* GetHUDTextForCommandOnTarget(COMMAND_TYPE a_command, TESObjectREFR* a_target)
		{
			using func_t = decltype(&GetHUDTextForCommandOnTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(575205, 2249710) };  // VR: tested
			return func(a_command, a_target);
		}

		/**
		 * Where the mouse points on the Pip-Boy's or the terminal's screen, 0 to 1. False, with both 0, unless such a menu
		 * is up and uses the cursor; false when the pick isn't valid too, and then the two may hold something else.
		 */
		[[nodiscard]] inline bool GetScreenPickUV(float& a_u, float& a_v)
		{
			using func_t = decltype(&GetScreenPickUV);
			static REL::Relocation<func_t> func{ REL::VariantID(236009, 2249727, 0x1346590) };  // VR: verified
			return func(a_u, a_v);
		}

		/**
		 * How far the glass of the screen shifts the picture where the mouse points. False as GetScreenPickUV.
		 */
		[[nodiscard]] inline bool GetScreenPickRefraction(float& a_u, float& a_v)
		{
			using func_t = decltype(&GetScreenPickRefraction);
			static REL::Relocation<func_t> func{ REL::VariantID(847311, 2249728, 0x13465E0) };  // VR: tested
			return func(a_u, a_v);
		}

		/**
		 * The geometry PickScreen picks on: the screen of the Pip-Boy or of a terminal, set anew for each pick. Nothing holds it.
		 */
		inline void SetScreenPickGeometry(BSGeometry* a_screen)
		{
			using func_t = decltype(&SetScreenPickGeometry);
			static REL::Relocation<func_t> func{ REL::VariantID(1458975, 2249729, 0x1346630) };  // VR: checked
			return func(a_screen);
		}

		/**
		 * Where the mouse cursor's ray hits the screen of SetScreenPickGeometry, for GetScreenPickUV and GetScreenPickRefraction. False
		 * when it misses it. a_firstPerson takes the first person field of view.
		 */
		inline bool PickScreen(NiCamera* a_camera, bool a_firstPerson, float a_screenThickness, float a_refractStrength)
		{
			using func_t = decltype(&PickScreen);
			static REL::Relocation<func_t> func{ REL::VariantID(315374, 2249730, 0x1346640) };  // VR: checked
			return func(a_camera, a_firstPerson, a_screenThickness, a_refractStrength);
		}

		/**
		 * The names of the buttons an event is bound to: the keyboard's, or else the mouse's, and the gamepad's. FO4VR's is
		 * GetAllButtonsForUserEventVR.
		 */
		inline void GetAllButtonsForUserEvent(const BSFixedString& a_event, BSFixedStringCS& a_button, BSFixedStringCS& a_gamepadButton)
		{
			using func_t = decltype(&GetAllButtonsForUserEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(653484, 2249715, 0, 0) };  // VR: broken (other arguments there)
			return func(a_event, a_button, a_gamepadButton);
		}

		/**
		 * FO4VR's GetAllButtonsForUserEvent, with the names for each kind of wand too.
		 */
		inline void GetAllButtonsForUserEventVR(const BSFixedString& a_event, BSFixedStringCS& a_button, BSFixedStringCS& a_gamepadButton, BSFixedStringCS& a_viveButton, BSFixedStringCS& a_oculusButton, BSFixedStringCS& a_windowsMRButton)
		{
			using func_t = decltype(&GetAllButtonsForUserEventVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x13457E0) };  // VR: tested
			return func(a_event, a_button, a_gamepadButton, a_viveButton, a_oculusButton, a_windowsMRButton);
		}
	}

	namespace UIUtils
	{
		/**
         * The part of the player's health a_effect of a_item still gives back after a_elapsedTime seconds, 1 for all of it: for a
         * stimpak its magnitude in hundredths by the share of its duration that is left; for a health value modifier that lasts and isn't
         * undone at its end, its magnitude by the seconds left, over the player's health without its damage. 0 for any other effect and
         * for null.
         */
		inline float GetEffectHPGain(MagicItem* a_item, EffectItem* a_effect, float a_elapsedTime)
		{
			using func_t = decltype(&GetEffectHPGain);
			static REL::Relocation<func_t> func{ REL::RelocationID(1406687, 2249725) };  // VR: checked
			return func(a_item, a_effect, a_elapsedTime);
		}
	}
}
