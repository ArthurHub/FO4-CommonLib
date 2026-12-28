#pragma once

#include "RE/Bethesda/BSGeometry.h"
#include "RE/NetImmerse/NiTPointerList.h"

namespace RE
{
	class NiUpdateData;

	class NiParticlesData;
	class NiPSysModifier;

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

		/**
		 * The particles themselves; a particle system's are a NiPSysData.
		 */
		[[nodiscard]] NiParticlesData* GetParticlesData() const
		{
			return REL::RelocateMember<NiParticlesData*>(this, 0x160, 0x1A0);
		}

		// members (none in the cross build, where BSGeometry declares none either)
#if !defined(FALLOUT_CROSS_VR)
		NiPointer<NiParticlesData> modelData;      // 160, VR 1A0
		std::uint16_t              farFadeBegin;   // 168, VR 1A8
		std::uint16_t              farFadeEnd;     // 16A, VR 1AA
		std::uint16_t              nearFadeBegin;  // 16C, VR 1AC
		std::uint16_t              nearFadeEnd;    // 16E, VR 1AE
#	if defined(ENABLE_FALLOUT_VR)
		std::uint8_t unk1B0[0x10];  // VR 1B0
#	endif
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

		/**
		 * The modifiers that emit, move and age the particles, in the order in which an update runs them.
		 */
		[[nodiscard]] NiTPointerList<NiPSysModifier*>& GetModifiers()
		{
			return REL::RelocateMember<NiTPointerList<NiPSysModifier*>>(this, 0x170, 0x1C0);
		}

		/**
		 * The time of the last update, or -FLT_MAX when the system starts anew at the next one.
		 */
		[[nodiscard]] float GetLastUpdateTime() const
		{
			return REL::RelocateMember<float>(this, 0x198, 0x1E8);
		}

		/**
		 * Whether the particles stay in the world where they were emitted; without it they move with the system.
		 */
		[[nodiscard]] bool IsWorldSpace() const
		{
			return REL::RelocateMember<bool>(this, 0x19E, 0x1EE);
		}

		/**
		 * Updates the system's place: one whose particles live in the world's space stays at the origin and takes over
		 * the scale only.
		 */
		void UpdateSystemTransform(NiUpdateData& a_data)
		{
			using func_t = decltype(&NiParticleSystem::UpdateSystemTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(965631, 2273759) };  // VR: checked
			return func(this, a_data);
		}

		// members (flat offsets; FO4VR's are 0x50 higher)
#if !defined(FALLOUT_CROSS_VR)
		NiTPointerList<NiPSysModifier*> modifiers;         // 170 - see GetModifiers
		float                           lodEmitScale;      // 188
		float                           lodLastEmitScale;  // 18C
		float                           lodSizeScale;      // 190
		float                           emitScale;         // 194
		float                           lastTime;          // 198
		bool                            resetSystem;       // 19C
		bool                            dynamicBounds;     // 19D
		bool                            worldSpace;        // 19E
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
	 * A NiParticleSystem of the engine's.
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
		float lastUpdateTime;         // 1A0, VR 1F0
		bool  lastUpdateControllers;  // 1A4, VR 1F4
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiMeshParticleSystem) == 0x200);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(NiMeshParticleSystem) == 0x1B0);
#endif

	/**
	 * A NiParticles of the engine's.
	 */
	class __declspec(novtable) NiParticleMeshes :
		public NiParticles  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiParticleMeshes };
		static constexpr auto VTABLE{ VTABLE::NiParticleMeshes };

		// members
#if !defined(FALLOUT_CROSS_VR)
		float lastUpdateTime;         // 170, VR 1C0
		bool  lastUpdateControllers;  // 174, VR 1C4
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(NiParticleMeshes) == 0x1D0);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(NiParticleMeshes) == 0x180);
#endif
}
