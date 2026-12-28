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
		static REL::Relocation<func_t> func{ REL::RelocationID(1025605, 2227669) };  // VR: tested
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
		static REL::Relocation<func_t> func{ REL::RelocationID(1146467, 2227665) };  // VR: tested
		return func(a_ref);
	}

	/**
	 * Makes the reference a radio transmitter by its own radio data (GetTransmitterData); nothing without a frequency there. The
	 * code reads a_unk2 on no version.
	 */
	inline void RegisterRadioTransmitterImpl(TESObjectREFR& a_transmitter, std::uint32_t a_unk2, TESObjectREFR* a_from, bool a_updateReceivers)
	{
		using func_t = decltype(&RegisterRadioTransmitterImpl);
		static REL::Relocation<func_t> func{ REL::RelocationID(498557, 2227696) };  // VR: checked
		return func(a_transmitter, a_unk2, a_from, a_updateReceivers);
	}

	/**
	 * Plays a sound on every receiver that hears the transmitter, for the scene a_scene (a form ID). Gives the sound's form ID, or
	 * -1 when none hears it.
	 */
	inline std::uint32_t RadioSound(std::uint32_t a_scene, TESObjectREFR& a_transmitter, BGSSoundDescriptorForm& a_sound, float a_durationRemaining)
	{
		using func_t = decltype(&RadioSound);
		static REL::Relocation<func_t> func{ REL::RelocationID(359086, 2227676) };  // VR: tested
		return func(a_scene, a_transmitter, a_sound, a_durationRemaining);
	}

	/**
	 * Stops what RadioSound plays for the scene a_scene (a form ID).
	 */
	inline void StopSceneSounds(std::uint32_t a_scene)
	{
		using func_t = decltype(&StopSceneSounds);
		static REL::Relocation<func_t> func{ REL::RelocationID(674538, 2227678) };  // VR: tested
		return func(a_scene);
	}

	/**
	 * Whether some receiver plays what a_transmitter sends.
	 */
	[[nodiscard]] inline bool HasActiveReceiver(TESObjectREFR& a_transmitter)
	{
		using func_t = decltype(&HasActiveReceiver);
		static REL::Relocation<func_t> func{ REL::VariantID(1019602, 2227679, 0xD0B590) };  // VR: tested
		return func(a_transmitter);
	}

	/**
	 * Whether the sound RadioSound plays for the scene a_scene (a form ID) from a_transmitter is playing or paused.
	 */
	inline void GetSceneSoundState(std::uint32_t a_scene, TESObjectREFR* a_transmitter, bool* a_isPlaying, bool* a_isPaused)
	{
		using func_t = decltype(&GetSceneSoundState);
		static REL::Relocation<func_t> func{ REL::VariantID(1164994, 2227681, 0xD0B810) };  // VR: checked
		return func(a_scene, a_transmitter, a_isPlaying, a_isPaused);
	}
}
