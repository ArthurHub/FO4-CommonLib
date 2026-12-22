#pragma once

#include "RE/Bethesda/BSGeometry.h"

namespace RE
{
	/**
	 * Particle geometry. Its own fields are not mapped; FO4VR's are 0x10 longer than the flat game's.
	 */
	class __declspec(novtable) NiParticles :
		public BSGeometry  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiParticles };
		static constexpr auto VTABLE{ VTABLE::NiParticles };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiParticles };

		// members (none in the cross build, where BSGeometry declares none either)
#if !defined(ENABLE_FALLOUT_VR)
		std::uint64_t unk160;  // 160
		std::uint64_t unk168;  // 168
#elif !defined(FALLOUT_CROSS_VR)
		std::uint64_t unk1A0;        // 1A0 - flat 160
		std::uint8_t  unk1A8[0x18];  // 1A8 - flat 168, and FO4VR's own fields
#endif
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(NiParticles) == 0x170);
#elif !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiParticles) == 0x1C0);
#endif

	class __declspec(novtable) NiParticleSystem :
		public NiParticles  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::NiParticleSystem };
		static constexpr auto VTABLE{ VTABLE::NiParticleSystem };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiParticleSystem };

		// members (flat offsets; FO4VR's are 0x50 higher)
#if !defined(FALLOUT_CROSS_VR)
		std::uint64_t unk170;  // 170
		std::uint64_t unk178;  // 178
		std::uint32_t unk180;  // 180
		std::uint32_t unk184;  // 184
		std::uint32_t unk188;  // 188
		std::uint32_t unk18C;  // 18C
		std::uint32_t unk190;  // 190
		std::uint32_t unk194;  // 194
		std::uint32_t unk198;  // 198
		std::uint16_t unk19C;  // 19C
		std::uint8_t  unk19E;  // 19E
#endif
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(NiParticleSystem) == 0x1A0);
#elif !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiParticleSystem) == 0x1F0);
#endif

	/**
	 * A particle system drawn as strips. It adds no members to NiParticleSystem; the engine's factory sets
	 * BSGeometry::type to 2.
	 */
	class __declspec(novtable) BSStripParticleSystem :
		public NiParticleSystem  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSStripParticleSystem };
		static constexpr auto VTABLE{ VTABLE::BSStripParticleSystem };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSStripParticleSystem };
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSStripParticleSystem) == 0x1A0);
#elif !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSStripParticleSystem) == 0x1F0);
#endif

	/**
	 * A NiParticleSystem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiMeshParticleSystem :
		public NiParticleSystem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiMeshParticleSystem };
		static constexpr auto VTABLE{ VTABLE::NiMeshParticleSystem };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiMeshParticleSystem };

		// members
#if !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk1A0[0x10];  // 1A0 (VR 1F0)
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiMeshParticleSystem) == 0x200);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(NiMeshParticleSystem) == 0x1B0);
#endif

	/**
	 * A NiParticles of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiParticleMeshes :
		public NiParticles  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiParticleMeshes };
		static constexpr auto VTABLE{ VTABLE::NiParticleMeshes };

		// members
#if !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk170[0x10];  // 170 (VR 1C0)
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiParticleMeshes) == 0x1D0);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(NiParticleMeshes) == 0x180);
#endif
}
