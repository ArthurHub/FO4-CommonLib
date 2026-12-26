#pragma once

#include "RE/NetImmerse/NiLight.h"

namespace RE
{
	// The NiLight of every TESObjectLIGH light, spot lights included: the BSLight gives a spot its cone.
	class __declspec(novtable) NiPointLight :
		public NiLight  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPointLight };
		static constexpr auto VTABLE{ VTABLE::NiPointLight };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiPointLight };

		virtual ~NiPointLight();  // 00

		// members - how the light fades over its radius: BSLight::GetLuminanceAtPoint attenuates by
		// attenConstant + attenScalar * pow(distance / radius, attenExponent). TESObjectLIGH::GenDynamic copies the
		// form's values. Offsets are VR's less 0x40 (see NiLight), read from Fallout4VR.exe: the constructor
		// 0x1C27E80 (0, 1, 2), CopyMembers 0x1C27B90; GenDynamic allocates 0x1D0. Flat is unverified.
		float attenConstant;  // 170
		float attenScalar;    // 174
		float attenExponent;  // 178
		/**
		 * How far the light is in each of the three waves TESObjectLIGH::Update moves and dims a flickering light by, in
		 * radians, kept within 2 pi; a pulsing light has only the first. The constructor leaves them uninitialized, so a mod
		 * that makes a light sets them: with garbage there (NaN, a huge number) it doesn't flicker.
		 */
		float        flickerPhases[3];  // 17C
		std::uint8_t unk188[0x8];       // 188
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(offsetof(NiPointLight, attenConstant) == 0x1B0);
	static_assert(offsetof(NiPointLight, flickerPhases) == 0x1BC);
	static_assert(sizeof(NiPointLight) == 0x1D0);
#else
	static_assert(sizeof(NiPointLight) == 0x190);
#endif

	/**
	 * A NiPointLight of the engine's.
	 */
	class __declspec(novtable) NiSpotLight :
		public NiPointLight  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSpotLight };
		static constexpr auto VTABLE{ VTABLE::NiSpotLight };

		// members
		NiPoint3 worldDir;        // 190 (VR 1D0)
		float    outerSpotAngle;  // 19C
		float    innerSpotAngle;  // 1A0
		float    spotExponent;    // 1A4
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiSpotLight) == 0x1F0);
#else
	static_assert(sizeof(NiSpotLight) == 0x1B0);
#endif
}
