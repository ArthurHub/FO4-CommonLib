#pragma once

namespace RE
{
	struct XPChangeData;

	class ActorValueInfo;
	class BGSSoundDescriptorForm;
	class TESQuest;

	namespace SendHUDMessage
	{
		/**
		 * Flashes the HUD meter of a_actorValue (the action point bar's warning, for one).
		 */
		inline void SendFlashMeterMessage(ActorValueInfo& a_actorValue)
		{
			using func_t = decltype(&SendHUDMessage::SendFlashMeterMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(244187, 2222449) };  // VR: tested
			return func(a_actorValue);
		}

		inline void PopHUDMode(const HUDModeType& a_hudMode)
		{
			using func_t = decltype(&SendHUDMessage::PopHUDMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1495042, 2222444) };  // VR: verified
			return func(a_hudMode);
		}

		inline void PushHUDMode(const HUDModeType& a_hudMode)
		{
			using func_t = decltype(&SendHUDMessage::PushHUDMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1321764, 2222443) };  // VR: verified
			return func(a_hudMode);
		}

		inline void SetPowerArmorMode(bool a_inPowerArmor)
		{
			using func_t = decltype(&SendHUDMessage::SetPowerArmorMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(361745, 2222459) };
			return func(a_inPowerArmor);
		}

		inline void ShowHUDMessage(const char* a_message, const char* a_sound, bool a_throttle, bool a_warning)
		{
			using func_t = decltype(&SendHUDMessage::ShowHUDMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1163005, 2222440) };
			return func(a_message, a_sound, a_throttle, a_warning);
		}

		/**
		 * Shows on the HUD that a_quest has started.
		 */
		inline void DisplayQuestStarted(TESQuest& a_quest)
		{
			using func_t = decltype(&DisplayQuestStarted);
			static REL::Relocation<func_t> func{ REL::RelocationID(1121562, 2222450) };  // VR: tested
			return func(a_quest);
		}

		/**
		 * Plays a perk's Vault Boy animation on the HUD: a_swf is its clip, a_sound the sound that goes with it.
		 */
		inline void ShowPerkVaultBoyOnHUD(const BSFixedString& a_swf, BGSSoundDescriptorForm* a_sound)
		{
			using func_t = decltype(&ShowPerkVaultBoyOnHUD);
			static REL::Relocation<func_t> func{ REL::RelocationID(1356846, 2222475) };  // VR: tested
			return func(a_swf, a_sound);
		}

		/**
		 * Shows a_message as the HUD's radio message, as when a station comes in range.
		 */
		inline void ShowRadioMessage(const char* a_message)
		{
			using func_t = decltype(&ShowRadioMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1011474, 2222474) };  // VR: tested
			return func(a_message);
		}

		/**
		 * The HUD's quest completed message with the experience bar's change, as a finished quest shows it. Nothing for a quest
		 * without a name. It gives no experience.
		 */
		inline void DisplayQuestComplete(TESQuest& a_quest, XPChangeData& a_xpChange)
		{
			using func_t = decltype(&DisplayQuestComplete);
			static REL::Relocation<func_t> func{ REL::RelocationID(230534, 2222452) };  // VR: tested
			return func(a_quest, a_xpChange);
		}
	}
}
