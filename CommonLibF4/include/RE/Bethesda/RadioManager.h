#pragma once

namespace RE
{
	class TESObjectREFR;

	namespace TESObjectACTIDefs
	{
		struct RadioReceiverData;
	}
}

namespace RE::RadioManager
{
	// The frequency the player's radio is tuned to.
	[[nodiscard]] inline float QCurrentPlayerFreq()
	{
		using func_t = decltype(&QCurrentPlayerFreq);
		static REL::Relocation<func_t> func{ REL::RelocationID(227903, 2227670) };  // VR: tested
		return func();
	}

	// Whether the player's radio is on.
	[[nodiscard]] inline bool QPlayerRadioEnabled()
	{
		using func_t = decltype(&QPlayerRadioEnabled);
		static REL::Relocation<func_t> func{ REL::RelocationID(811921, 2227674) };  // VR: tested
		return func();
	}

	// Turns the player's radio on or off, with the Pip-Boy's on/off sound if a_playOnOffSound.
	inline void EnablePlayerRadio(bool a_enable, bool a_playOnOffSound)
	{
		using func_t = decltype(&EnablePlayerRadio);
		static REL::Relocation<func_t> func{ REL::RelocationID(653012, 2227673) };  // VR: tested
		return func(a_enable, a_playOnOffSound);
	}

	/**
	 * Tunes the player's radio to a_frequency and sends PipboyRadioTuningEvent, with a_unk2 as its second field.
	 */
	inline void TunePlayerRadio(float a_frequency, bool a_unk2)
	{
		using func_t = decltype(&TunePlayerRadio);
		static REL::Relocation<func_t> func{ REL::RelocationID(1025605, 2227669) };  // VR: checked
		return func(a_frequency, a_unk2);
	}

	/**
	 * Makes a_ref a radio, tuned as a_data says.
	 */
	inline void RegisterRadioReceiver(TESObjectREFR& a_ref, const TESObjectACTIDefs::RadioReceiverData& a_data)
	{
		using func_t = decltype(&RegisterRadioReceiver);
		static REL::Relocation<func_t> func{ REL::RelocationID(296379, 2227664) };  // VR: checked
		return func(a_ref, a_data);
	}

	/**
	 * Ends what RegisterRadioReceiver did for a_ref.
	 */
	inline void UnregisterRadioReceiver(TESObjectREFR& a_ref)
	{
		using func_t = decltype(&UnregisterRadioReceiver);
		static REL::Relocation<func_t> func{ REL::RelocationID(1146467, 2227665) };  // VR: checked
		return func(a_ref);
	}
}
