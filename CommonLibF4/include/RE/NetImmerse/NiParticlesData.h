#pragma once

#include "RE/NetImmerse/NiAVObject.h"
#include "RE/NetImmerse/NiBound.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTArray.h"

namespace RE
{
	class NiAVObject;
	class NiNode;
	class NiParticleInfo;
	class NiQuaternion;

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
		bool          isOldRotatingParticlesObject;  // 10 - rotations is always there
		std::uint8_t  pad11;                         // 11
		std::uint16_t vertexCount;                   // 12
		std::uint16_t activeVertexCount;             // 14
		std::uint8_t  unk16[0xA];                    // 16
		NiBound       bound;                         // 20
		NiQuaternion* rotations;                     // 30
		NiPoint3*     vertices;                      // 38
		NiColorA*     colors;                        // 40
		float*        radii;                         // 48
		float*        sizes;                         // 50
		float*        rotationAngles;                // 58
		NiPoint3*     rotationAxes;                  // 60
		NiColorA*     subTextureOffsets;             // 68 - a rectangle of the texture each
		std::uint8_t* textureIndices;                // 70 - which of subTextureOffsets a particle shows
		std::uint32_t subTextureOffsetCount;         // 78
		float         aspectRatio;                   // 7C
		float         speedToAspectAspect2;          // 80 - a particle's aspect ratio goes from aspectRatio at speed 1 to this at speed 2
		float         speedToAspectSpeed1;           // 84
		float         speedToAspectSpeed2;           // 88
		std::uint16_t flags;                         // 8C
	};
	static_assert(sizeof(NiParticlesData) == 0x90);

	/**
	 * A NiParticlesData of the engine's.
	 */
	class __declspec(novtable) NiPSysData :
		public NiParticlesData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiPSysData };
		static constexpr auto VTABLE{ VTABLE::NiPSysData };

		// members
		NiParticleInfo* particleInfo;        // 90
		float*          rotationSpeeds;      // 98
		std::uint16_t   numAddedParticles;   // A0
		std::uint16_t   addedParticlesBase;  // A2
		std::uint8_t    unkA4[0xC];          // A4
	};
	static_assert(sizeof(NiPSysData) == 0xB0);

	/**
	 * A NiPSysData of the engine's.
	 */
	class __declspec(novtable) BSStripPSysData :
		public NiPSysData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSStripPSysData };
		static constexpr auto VTABLE{ VTABLE::BSStripPSysData };

		struct Strip;

		// members
		Strip*        strips;         // B0 - one for each particle
		float         startCapSize;   // B8
		float         endCapSize;     // BC
		float         pointAge;       // C0 - seconds a point of a strip lives
		std::uint16_t maxPointCount;  // C4 - of a strip
		bool          doZPrepass;     // C6
		std::uint64_t unkC8;          // C8
	};
	static_assert(sizeof(BSStripPSysData) == 0xD0);

	/**
	 * A NiPSysData of the engine's.
	 */
	class __declspec(novtable) NiMeshPSysData :
		public NiPSysData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiMeshPSysData };
		static constexpr auto VTABLE{ VTABLE::NiMeshPSysData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiMeshPSysData };

		// members
		NiPointer<NiNode>                                         particleMeshes;   // B0 - its children are the particles' meshes
		bool                                                      fillPoolsOnLoad;  // B8
		std::uint32_t                                             defaultPoolSize;  // BC
		NiTPrimitiveArray<NiTObjectArray<NiPointer<NiAVObject>>*> pools;            // C0 - meshes to use again, for each generation
		std::uint8_t                                              unkD8[0x8];       // D8
	};
	static_assert(sizeof(NiMeshPSysData) == 0xE0);

	/**
	 * A NiParticlesData of the engine's.
	 */
	class __declspec(novtable) NiParticleMeshesData :
		public NiParticlesData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiParticleMeshesData };
		static constexpr auto VTABLE{ VTABLE::NiParticleMeshesData };

		// members
		NiPointer<NiAVObject> mesh;        // 90
		std::uint8_t          unk98[0x8];  // 98
	};
	static_assert(sizeof(NiParticleMeshesData) == 0xA0);
}
