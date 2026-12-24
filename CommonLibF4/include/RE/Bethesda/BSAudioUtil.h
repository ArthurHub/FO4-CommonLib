#pragma once

namespace RE
{
	namespace BSAudioUtil
	{
		struct MasterVolumeChangedEvent;

		inline std::uint16_t ClampFadeTimeSeconds(float a_seconds)
		{
			auto result = a_seconds * 1000;
			return (result > 0xFFFF) ? 0xFFFF : static_cast<std::uint16_t>(a_seconds);
		}

		/**
		 * The volume slider position of a linear volume: log10(9 x a_volume + 1), so 0 gives 0 and 1 gives 1.
		 */
		[[nodiscard]] inline float AudioVolumeToSlider(float a_volume)
		{
			using func_t = decltype(&AudioVolumeToSlider);
			static REL::Relocation<func_t> func{ REL::RelocationID(508531, 2267411) };  // VR: checked
			return func(a_volume);
		}
	}
}
