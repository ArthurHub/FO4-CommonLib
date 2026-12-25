#pragma once

#ifdef ENABLE_FALLOUT_VR
namespace RE
{
	// The renderer's settings (shadows, water, trees and more), a global it fills from the INI settings as it starts (VR
	// 0x14288D5A0) and never reads the settings again, so writing a setting changes nothing until a restart: write
	// here instead. Fallout 4 VR only, no IDs: read off Fallout4VR.exe 1.2.72 (VR 0x1427AEEB0 returns it). Flat keeps
	// the shadow distance in loose globals instead. Only the fields below are mapped.
	class VRRenderSettings
	{
	public:
		[[nodiscard]] static VRRenderSettings* GetSingleton()
		{
			static REL::Relocation<VRRenderSettings*> singleton{ REL::VariantOffset(0, 0, 0x68787F0) };  // VR: tested
			return reinterpret_cast<VRRenderSettings*>(singleton.address());
		}

		// fShadowDistance:Display at startup.
		[[nodiscard]] float& GetShadowDistance() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0xF8);
		}

		// The square of the shadow distance: the cutoff the renderer culls a shadowed light's geometry and shading
		// with (VR 0x142913264, 0x142915949 and the light shader constants), so a shadowed spot light lights nothing
		// past it, whatever its radius.
		[[nodiscard]] float& GetShadowDistanceSquared() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0xFC);
		}

		// Sets the shadow distance and its square, live.
		void SetShadowDistance(float a_distance) noexcept
		{
			GetShadowDistance() = a_distance;
			GetShadowDistanceSquared() = a_distance * a_distance;
		}

		/**
		 * fTAASharpen:Display at startup, read by the TAA pass each frame.
		 */
		[[nodiscard]] float& GetTAASharpen() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0x44);
		}

		/**
		 * fTAALowFreq:Display at startup, the TAA pass's.
		 */
		[[nodiscard]] float& GetTAALowFreq() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0x48);
		}

		/**
		 * fTAAHighFreq:Display at startup, the TAA pass's.
		 */
		[[nodiscard]] float& GetTAAHighFreq() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0x4C);
		}

		/**
		 * fTAAPostSharpen:Display at startup, the TAA pass's.
		 */
		[[nodiscard]] float& GetTAAPostSharpen() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0x50);
		}

		/**
		 * fTAAPostOverlay:Display at startup, the TAA pass's.
		 */
		[[nodiscard]] float& GetTAAPostOverlay() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0x54);
		}

		/**
		 * Whether the ambient occlusion pass runs: at startup bVrAllowSAO:VRDisplay and bSAOEnable:Display.
		 */
		[[nodiscard]] bool& GetSAOEnabled() noexcept
		{
			return *reinterpret_cast<bool*>(reinterpret_cast<std::uintptr_t>(this) + 0x32);
		}

		/**
		 * bVrAllowScreenSpaceReflections:VRDisplay at startup.
		 */
		[[nodiscard]] bool& GetScreenSpaceReflectionsEnabled() noexcept
		{
			return *reinterpret_cast<bool*>(reinterpret_cast<std::uintptr_t>(this) + 0x11C);
		}

		/**
		 * bVrAllowScreenSpaceSubsurfaceScattering:VRDisplay at startup.
		 */
		[[nodiscard]] bool& GetScreenSpaceSubsurfaceScatteringEnabled() noexcept
		{
			return *reinterpret_cast<bool*>(reinterpret_cast<std::uintptr_t>(this) + 0x11D);
		}

		/**
		 * Whether lens flares are drawn: at startup bLensFlareVr:VrDisplay and bLensFlare:ImageSpace.
		 */
		[[nodiscard]] bool& GetLensFlareEnabled() noexcept
		{
			return *reinterpret_cast<bool*>(reinterpret_cast<std::uintptr_t>(this) + 0xEC);
		}

		/**
		 * flocalShadowMapHalveEveryXUnit:Display at startup: a light's shadow map halves in size every this many units.
		 */
		[[nodiscard]] float& GetLocalShadowMapHalveEveryXUnit() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0xF4);
		}

		/**
		 * How far the sun's shadow reaches, in game units: fDirShadowDistance:Display at startup, with a lower limit.
		 */
		[[nodiscard]] float& GetDirShadowDistance() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0x100);
		}

		/**
		 * fSunUpdateThreshold:Display at startup; the sun's shadow light reads it when it is made.
		 */
		[[nodiscard]] float& GetSunUpdateThreshold() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0x10C);
		}

		/**
		 * The seconds the sun's shadow takes to turn to a new direction: fSunShadowUpdateTime:Display at startup.
		 */
		[[nodiscard]] float& GetSunShadowUpdateTime() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0x110);
		}

		/**
		 * How wide the blend between two cascades of the sun's shadow is: fBlendSplitDirShadow:Display at startup.
		 */
		[[nodiscard]] float& GetBlendSplitDirShadow() noexcept
		{
			return *reinterpret_cast<float*>(reinterpret_cast<std::uintptr_t>(this) + 0x114);
		}

		/**
		 * iShadowMapResolution:Display at startup. A change doesn't resize the shadow maps that exist.
		 */
		[[nodiscard]] std::uint32_t& GetShadowMapResolution() noexcept
		{
			return *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x118);
		}

		/**
		 * The filter of the sun's shadow, 0 to 5: uiOrthoShadowFilter:Display at startup.
		 */
		[[nodiscard]] std::uint32_t& GetOrthoShadowFilter() noexcept
		{
			return *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x190);
		}

		/**
		 * The filter of the other lights' shadows, 0 to 3: uiShadowFilter:Display at startup.
		 */
		[[nodiscard]] std::uint32_t& GetShadowFilter() noexcept
		{
			return *reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uintptr_t>(this) + 0x194);
		}
	};

	// Its former name, which said less than it holds.
	using VRShadowSystem = VRRenderSettings;
}
#endif
