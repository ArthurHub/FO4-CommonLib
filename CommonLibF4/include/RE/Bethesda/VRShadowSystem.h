#pragma once

#ifdef ENABLE_FALLOUT_VR
namespace RE
{
	// The renderer's shadow system state, a global the renderer fills from the INI settings as it starts (VR
	// 0x14288D5A0) and never reads the settings again, so writing a setting changes nothing until a restart: write
	// here instead. Fallout 4 VR only, no IDs: read off Fallout4VR.exe 1.2.72 (VR 0x1427AEEB0 returns it). Flat keeps
	// the shadow distance in loose globals instead. Only the fields below are mapped.
	class VRShadowSystem
	{
	public:
		[[nodiscard]] static VRShadowSystem* GetSingleton()
		{
			static REL::Relocation<VRShadowSystem*> singleton{ REL::VariantOffset(0, 0, 0x68787F0) };  // VR: tested
			return reinterpret_cast<VRShadowSystem*>(singleton.address());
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
	};
}
#endif
