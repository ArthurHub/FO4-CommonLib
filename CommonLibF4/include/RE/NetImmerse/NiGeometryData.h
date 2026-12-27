#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/NetImmerse/NiAdditionalGeometryData.h"
#include "RE/NetImmerse/NiBound.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiColorA;
	class NiPoint2;
	class NiPoint3;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiGeometryData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiGeometryData };
		static constexpr auto VTABLE{ VTABLE::NiGeometryData };

		// members
		std::uint16_t                       numVertices;         // 10
		std::uint16_t                       id;                  // 12
		std::uint16_t                       dirtyFlags;          // 14
		std::uint16_t                       dataFlags;           // 16 - its low bits: how many texture sets there are
		std::uint64_t                       unk18;               // 18
		NiBound                             bound;               // 20
		NiPoint3*                           vertices;            // 30
		NiPoint3*                           normals;             // 38
		NiColorA*                           colors;              // 40
		NiPoint2*                           textureCoords;       // 48
		BSReadWriteLock                     dataLock;            // 50
		std::uint32_t                       materialCRC;         // 58
		NiPointer<NiAdditionalGeometryData> additionalGeomData;  // 60
		std::uint8_t                        keepFlags;           // 68
		std::uint8_t                        compressFlags;       // 69
		bool                                saveVertexData;      // 6A
	};
	static_assert(sizeof(NiGeometryData) == 0x70);
}
