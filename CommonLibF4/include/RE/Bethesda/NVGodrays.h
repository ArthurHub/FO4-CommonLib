#pragma once

#include "RE/Bethesda/Settings.h"

// The volumetric lighting (god rays) of the flat games. Fallout 4 VR has neither the code nor the settings: every pointer is
// null and IsEnabled is false there.
namespace RE
{
	class NiCamera;
	class BSShadowLight;
}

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
		return setting.address() ? setting.get() : nullptr;
	}

	/**
	 * iVolumetricLightingQuality:Display, 0 to 3: an index into GetQualityPresets.
	 */
	[[nodiscard]] inline Setting* GetQualitySetting()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(738612, 2678126, 0, 4784794) };  // VR: broken (VR has none)
		return setting.address() ? setting.get() : nullptr;
	}

	/**
	 * Switches the god rays off while true, whatever the setting says.
	 */
	[[nodiscard]] inline bool* GetRuntimeDisabled()
	{
		static REL::Relocation<bool*> data{ REL::VariantID(532616, 2713055, 0) };  // VR: broken (VR has none)
		return data.address() ? data.get() : nullptr;
	}

	/**
	 * The four presets, in the order of the quality setting.
	 */
	[[nodiscard]] inline QualityPreset* GetQualityPresets()
	{
		static REL::Relocation<QualityPreset*> data{ REL::VariantID(1066080, 2395775, 0) };  // VR: broken (VR has none)
		return data.address() ? data.get() : nullptr;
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

	/**
	 * Starts the god rays of a frame from its color and depth render targets. a_medium is the library's
	 * description of the air. FO4VR has no god rays.
	 */
	inline void BeginAccumulation(NiCamera* a_camera, std::uint32_t a_sceneTarget, std::uint32_t a_depthTarget, void* a_medium)
	{
		using func_t = decltype(&BeginAccumulation);
		static REL::Relocation<func_t> func{ REL::VariantID(51117, 2318638, 0) };  // VR: broken (VR has none)
		return func(a_camera, a_sceneTarget, a_depthTarget, a_medium);
	}

	/**
	 * Loads the god rays' library, once as the renderer starts. FO4VR has no god rays.
	 */
	inline void Initialize()
	{
		using func_t = decltype(&Initialize);
		static REL::Relocation<func_t> func{ REL::VariantID(769858, 2318634, 0) };  // VR: broken (VR has none)
		return func();
	}

	/**
	 * Adds a light's rays, by its shadow map. A negative a_cascade takes the light's own; the engine always passes
	 * -1. FO4VR has no god rays.
	 */
	inline void RenderVolume(BSShadowLight* a_light, std::int32_t a_cascade)
	{
		using func_t = decltype(&RenderVolume);
		static REL::Relocation<func_t> func{ REL::VariantID(1070837, 2318640, 0) };  // VR: broken (VR has none)
		return func(a_light, a_cascade);
	}

	/**
	 * Gives the god rays the frame's depth. FO4VR has no god rays.
	 */
	inline void SetupDepthPass()
	{
		using func_t = decltype(&SetupDepthPass);
		static REL::Relocation<func_t> func{ REL::VariantID(393542, 2318639, 0) };  // VR: broken (VR has none)
		return func();
	}
}
