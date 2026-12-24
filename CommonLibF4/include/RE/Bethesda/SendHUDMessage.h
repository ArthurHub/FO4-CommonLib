#pragma once

namespace RE
{
	class ActorValueInfo;

	namespace SendHUDMessage
	{
		/**
		 * Flashes the HUD meter of a_actorValue (the action point bar's warning, for one).
		 */
		inline void SendFlashMeterMessage(ActorValueInfo& a_actorValue)
		{
			using func_t = decltype(&SendHUDMessage::SendFlashMeterMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(244187, 2222449) };  // VR: checked
			return func(a_actorValue);
		}

		inline void PopHUDMode(const HUDModeType& a_hudMode)
		{
			using func_t = decltype(&SendHUDMessage::PopHUDMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1495042, 2222444) };  // VR: tested
			return func(a_hudMode);
		}

		inline void PushHUDMode(const HUDModeType& a_hudMode)
		{
			using func_t = decltype(&SendHUDMessage::PushHUDMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1321764, 2222443) };  // VR: tested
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
	}
}
