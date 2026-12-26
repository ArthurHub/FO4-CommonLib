#pragma once

#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiParticlesData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiParticlesData };
		static constexpr auto VTABLE{ VTABLE::NiParticlesData };

		// members
		std::uint8_t  unk10[2];           // 10
		std::uint16_t vertexCount;        // 12
		std::uint16_t activeVertexCount;  // 14
		std::uint8_t  unk16[0x22];        // 16
		NiPoint3*     vertices;           // 38
		NiColorA*     colors;             // 40
		float*        radii;              // 48
		float*        sizes;              // 50
		std::uint8_t  unk58[0x38];        // 58
	};
	static_assert(sizeof(NiParticlesData) == 0x90);

	/**
	 * A NiParticlesData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiPSysData :
		public NiParticlesData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysData };
		static constexpr auto VTABLE{ VTABLE::NiPSysData };

		// members
		std::uint8_t unk90[0x20];  // 90
	};
	static_assert(sizeof(NiPSysData) == 0xB0);

	/**
	 * A NiPSysData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSStripPSysData :
		public NiPSysData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSStripPSysData };
		static constexpr auto VTABLE{ VTABLE::BSStripPSysData };

		// members
		std::uint8_t unkB0[0x20];  // B0
	};
	static_assert(sizeof(BSStripPSysData) == 0xD0);

	/**
	 * A NiPSysData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiMeshPSysData :
		public NiPSysData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiMeshPSysData };
		static constexpr auto VTABLE{ VTABLE::NiMeshPSysData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiMeshPSysData };

		// members
		std::uint8_t unkB0[0x30];  // B0
	};
	static_assert(sizeof(NiMeshPSysData) == 0xE0);

	/**
	 * A NiParticlesData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiParticleMeshesData :
		public NiParticlesData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiParticleMeshesData };
		static constexpr auto VTABLE{ VTABLE::NiParticleMeshesData };

		// members
		std::uint8_t unk90[0x10];  // 90
	};
	static_assert(sizeof(NiParticleMeshesData) == 0xA0);
}
