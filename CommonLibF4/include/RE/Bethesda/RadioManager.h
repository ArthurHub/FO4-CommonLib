#pragma once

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
}
