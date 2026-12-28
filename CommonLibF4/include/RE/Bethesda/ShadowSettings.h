#pragma once

#include "RE/Bethesda/Settings.h"

// The INI settings the shadow maps are made and drawn with, read straight from where the game keeps them. Most live in the
// prefs INI. A setting a runtime lacks is null there. The renderer copies some of them once, as it starts: a change to such
// a setting does nothing, so change the copy it reads each frame (the GetLive ones).
namespace RE::ShadowSettings
{
	/**
	 * iShadowMapResolution:Display. The width and height of the shadow maps in texels. Read at startup, when the maps are made.
	 */
	[[nodiscard]] inline Setting* GetShadowMapResolution()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(1453895, 2678200, 0x39266e8, 4784868) };  // VR: tested
		return setting.get();
	}

	/**
	 * iDirShadowSplits:Display. How many cascades the sun's shadow has. The default is 2, 4 on FO4VR.
	 */
	[[nodiscard]] inline Setting* GetDirShadowSplits()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(979636, 2678044, 0x3924810, 4784712) };  // VR: tested
		return setting.get();
	}

	/**
	 * fDirShadowDistance:Display. How far the sun's shadow reaches, in game units. Read at startup, see GetLiveDirShadowDistance.
	 */
	[[nodiscard]] inline Setting* GetDirShadowDistance()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(962234, 2678305, 0x3924f18, 4784973) };  // VR: tested
		return setting.get();
	}

	/**
	 * fShadowDistance:Display. How far the shadows of the other lights reach, in game units. Read at startup, see GetLiveShadowDistance.
	 */
	[[nodiscard]] inline Setting* GetShadowDistance()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(304115, 2678303, 0x39254a0, 4784971) };  // VR: tested
		return setting.get();
	}

	/**
	 * fBlendSplitDirShadow:Display. How wide the blend between two cascades of the sun's shadow is, in game units. Read at startup, see GetLiveBlendSplitDirShadow.
	 */
	[[nodiscard]] inline Setting* GetBlendSplitDirShadow()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(217780, 2677964, 0x3925548, 4784632) };  // VR: tested
		return setting.get();
	}

	/**
	 * fShadowBiasScale:Display. Scales the depth bias of a shadow light; read when the light is made (BSShadowLight::shadowBiasScale).
	 */
	[[nodiscard]] inline Setting* GetShadowBiasScale()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(1354254, 2678311, 0x392d0a8, 4784979) };  // VR: tested
		return setting.get();
	}

	/**
	 * uiShadowFilter:Display. The filter of the shadows of spot and omni lights, 0 to 3. FO4VR reads it at startup only (VRRenderSettings).
	 */
	[[nodiscard]] inline Setting* GetShadowFilter()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(359045, 2678292, 0x3925518, 4784960) };  // VR: tested
		return setting.get();
	}

	/**
	 * uiOrthoShadowFilter:Display. The filter of the sun's shadow, 0 to 5. FO4VR reads it at startup only (VRRenderSettings).
	 */
	[[nodiscard]] inline Setting* GetOrthoShadowFilter()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(1017245, 2678294, 0x3925530, 4784962) };  // VR: tested
		return setting.get();
	}

	/**
	 * flocalShadowMapHalveEveryXUnit:Display. A light's shadow map halves in size every this many game units from the camera. FO4VR reads it at startup only (VRRenderSettings).
	 */
	[[nodiscard]] inline Setting* GetLocalShadowMapHalveEveryXUnit()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(553647, 2678339, 0x3924f00, 4785007) };  // VR: tested
		return setting.get();
	}

	/**
	 * iMaxFocusShadows:Display. How many actors get a sun shadow map of their own (DrawWorld::SetSunShadowFocusTarget).
	 */
	[[nodiscard]] inline Setting* GetMaxFocusShadows()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(1534122, 2677967, 0x391fe18, 4784635) };  // VR: tested
		return setting.get();
	}

	/**
	 * iMaxFocusShadowsDialogue:Display. The same while the player is in a dialogue.
	 */
	[[nodiscard]] inline Setting* GetMaxFocusShadowsDialogue()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(609963, 2677969, 0x391fe30, 4784637) };  // VR: tested
		return setting.get();
	}

	/**
	 * focusShadowMapDoubleEveryXUnit:Display. FO4VR has none.
	 */
	[[nodiscard]] inline Setting* GetFocusShadowMapDoubleEveryXUnit()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(1524371, 2678335, 0, 4785003) };  // VR: broken (VR has none)
		return setting.address() ? setting.get() : nullptr;
	}

	/**
	 * fMaxFocusShadowMapDistance:Display. How far away an actor can still get a shadow map of its own, in game units.
	 */
	[[nodiscard]] inline Setting* GetMaxFocusShadowMapDistance()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(1370405, 1370405, 0x37c7400) };  // VR: tested
		return setting.get();
	}

	/**
	 * fSunUpdateThreshold:Display. How far the sun moves, in degrees, before its shadow follows. FO4VR reads it at startup only (VRRenderSettings). Not in the prefs INI.
	 */
	[[nodiscard]] inline Setting* GetSunUpdateThreshold()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(37988, 2678307, 0x3924f30, 4784975) };  // VR: tested
		return setting.get();
	}

	/**
	 * fSunShadowUpdateTime:Display. The seconds the sun's shadow takes to turn to its new direction. FO4VR reads it at startup only (VRRenderSettings). Not in the prefs INI.
	 */
	[[nodiscard]] inline Setting* GetSunShadowUpdateTime()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(696709, 2678309, 0x39254b8, 4784977) };  // VR: tested
		return setting.get();
	}

	/**
	 * bSinglePassDirShadow:Display. Draws all cascades of the sun's shadow in one pass. FO4VR has none.
	 */
	[[nodiscard]] inline Setting* GetSinglePassDirShadow()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(1141804, 2677963, 0, 4784631) };  // VR: broken (VR has none)
		return setting.address() ? setting.get() : nullptr;
	}

	/**
	 * bAllowShadowcasterNPCLights:Display. Whether a light an NPC carries may cast shadows.
	 */
	[[nodiscard]] inline Setting* GetAllowShadowcasterNPCLights()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(1336368, 1336368, 0x37cde78) };  // VR: tested
		return setting.get();
	}

	/**
	 * bUseShadowSplits:Umbra. FO4VR only. Not in the prefs INI.
	 */
	[[nodiscard]] inline Setting* GetUseShadowSplits()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(0, 0, 0x391d840) };  // VR: tested
		return setting.address() ? setting.get() : nullptr;
	}

	/**
	 * bVrAllowFocusShadows:VRDisplay. FO4VR only: whether actors get a sun shadow map of their own at all. Not in the prefs INI.
	 */
	[[nodiscard]] inline Setting* GetAllowFocusShadows()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(0, 0, 0x37c69f8) };  // VR: tested
		return setting.address() ? setting.get() : nullptr;
	}

	/**
	 * iShadowUpdateFrameDelay:VR. FO4VR only: how many frames pass between two updates of a shadow. Not in the prefs INI.
	 */
	[[nodiscard]] inline Setting* GetShadowUpdateFrameDelay()
	{
		static REL::Relocation<Setting*> setting{ REL::VariantID(0, 0, 0x391fe00) };  // VR: tested
		return setting.address() ? setting.get() : nullptr;
	}

	/**
	 * The shadow map size new shadow lights are set up with. A change doesn't resize the maps that exist.
	 */
	[[nodiscard]] inline std::uint32_t& GetLiveShadowMapResolution()
	{
		static REL::Relocation<std::uint32_t*> data{ REL::VariantID(1239715, 2713317, 0x6878908) };  // VR: tested
		return *data;
	}

	/**
	 * How far the shadows of spot and omni lights reach. Change GetLiveShadowDistanceSquared with it.
	 */
	[[nodiscard]] inline float& GetLiveShadowDistance()
	{
		static REL::Relocation<float*> data{ REL::VariantID(558248, 2713318, 0x68788E8) };  // VR: tested
		return *data;
	}

	/**
	 * The square of GetLiveShadowDistance, which lights and geometry are culled with.
	 */
	[[nodiscard]] inline float& GetLiveShadowDistanceSquared()
	{
		static REL::Relocation<float*> data{ REL::VariantID(1458999, 2713319, 0x68788EC) };  // VR: tested
		return *data;
	}

	/**
	 * How far the sun's shadow reaches.
	 */
	[[nodiscard]] inline float& GetLiveDirShadowDistance()
	{
		static REL::Relocation<float*> data{ REL::VariantID(777729, 2713320, 0x68788F0) };  // VR: tested
		return *data;
	}

	/**
	 * How wide the blend between two cascades of the sun's shadow is.
	 */
	[[nodiscard]] inline float& GetLiveBlendSplitDirShadow()
	{
		static REL::Relocation<float*> data{ REL::VariantID(996623, 2713322, 0x6878904) };  // VR: tested
		return *data;
	}
}
