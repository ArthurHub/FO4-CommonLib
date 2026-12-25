#pragma once

#include "RE/Bethesda/Settings.h"

// The volumetric lighting (god rays) of the flat games. Fallout 4 VR has neither the code nor the settings: every pointer is
// null and IsEnabled is false there.
namespace RE::NVGodrays
{
	/**
	 * What one value of iVolumetricLightingQuality:Display draws with.
	 */
	struct QualityPreset
	{
	public:
		// members
		std::uint32_t bufferShift;     // 0 - the volume's buffer is the screen's size shifted right by this
		std::uint32_t sampleCount;     // 4 - 1, 2 or 4
		float         rayResolution;   // 8
		std::uint32_t upsampleFilter;  // C
	};
	static_assert(sizeof(QualityPreset) == 0x10);

	/**
	 * bVolumetricLightingEnable:Display.
	 */
	[[nodiscard]] inline Setting* GetEnableSetting()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(80231, 2678124, 0, 4784792) };  // VR: broken (VR has none)
		return setting.get();
	}

	/**
	 * iVolumetricLightingQuality:Display, 0 to 3: an index into GetQualityPresets.
	 */
	[[nodiscard]] inline Setting* GetQualitySetting()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(738612, 2678126, 0, 4784794) };  // VR: broken (VR has none)
		return setting.get();
	}

	/**
	 * Switches the god rays off while true, whatever the setting says.
	 */
	[[nodiscard]] inline bool* GetRuntimeDisabled()
	{
		static REL::Relocation<bool*> data{ REL::VariantID(532616, 2713055, 0) };  // VR: broken (VR has none)
		return data.get();
	}

	/**
	 * The four presets, in the order of the quality setting.
	 */
	[[nodiscard]] inline QualityPreset* GetQualityPresets()
	{
		static REL::Relocation<QualityPreset*> data{ REL::VariantID(1066080, 2395775, 0) };  // VR: broken (VR has none)
		return data.get();
	}

	/**
	 * Whether the god rays are drawn: switched on, and nothing disabled them for now.
	 */
	[[nodiscard]] inline bool IsEnabled()
	{
		using func_t = decltype(&IsEnabled);
		static REL::Relocation<func_t> func{ REL::VariantID(1021830, 2318636, 0) };  // VR: broken (VR has none)
		return func.address() ? func() : false;
	}
}
