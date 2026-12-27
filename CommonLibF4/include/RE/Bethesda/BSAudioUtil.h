#pragma once

namespace RE
{
	namespace BSAudioUtil
	{
		struct MasterVolumeChangedEvent;

		/**
		 * A fade time in seconds as the milliseconds the sound functions take, no more than 65535; a negative time gives 65535.
		 */
		inline std::uint16_t ClampFadeTimeSeconds(float a_seconds)
		{
			const auto result = static_cast<std::uint32_t>(static_cast<std::int32_t>(a_seconds * 1000));
			return (result > 0xFFFF) ? 0xFFFF : static_cast<std::uint16_t>(result);
		}

		/**
		 * The volume slider position of a linear volume: log10(9 x a_volume + 1), so 0 gives 0 and 1 gives 1.
		 */
		[[nodiscard]] inline float AudioVolumeToSlider(float a_volume)
		{
			using func_t = decltype(&AudioVolumeToSlider);
			static REL::Relocation<func_t> func{ REL::RelocationID(508531, 2267411) };  // VR: tested
			return func(a_volume);
		}
	}

	namespace BSAudioUtil
	{
		/**
		 * The master volume was set (BSAudioManager::SetMasterVolume).
		 */
		struct MasterVolumeChangedEvent
		{
		public:
			// members
			float volume;  // 0 - 0 to 1
		};
		static_assert(sizeof(MasterVolumeChangedEvent) == 0x4);
	}
}
