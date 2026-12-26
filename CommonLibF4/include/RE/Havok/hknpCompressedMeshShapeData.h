#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkcdSimdTree.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hknpCompressedMeshShapeData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompressedMeshShapeData };
		static constexpr auto VTABLE{ VTABLE::hknpCompressedMeshShapeData };

		/**
		 * A part of the mesh, of at most 128 primitives, with its own packing of positions.
		 */
		struct Section
		{
		public:
			[[nodiscard]] std::uint32_t GetPackedVertexCount() const noexcept { return sharedVertices & 0xFF; }
			[[nodiscard]] std::uint32_t GetFirstSharedIndex() const noexcept { return sharedVertices >> 8; }
			[[nodiscard]] std::uint32_t GetFirstPrimitive() const noexcept { return primitives >> 8; }
			[[nodiscard]] std::uint32_t GetPrimitiveCount() const noexcept { return primitives & 0xFF; }

			// members
			hkArray<std::uint32_t> nodes;              // 00 - its bounding tree
			hkVector4f             domainMin;          // 10
			hkVector4f             domainMax;          // 20
			float                  codecParms[6];      // 30 - the origin and the step of its packed vertices
			std::uint32_t          firstPackedVertex;  // 48
			std::uint32_t          sharedVertices;     // 4C - the first in sharedVerticesIndex, << 8, and how many of its indices are packed ones
			std::uint32_t          primitives;         // 50 - the first, << 8, and the count
			std::uint32_t          dataRuns;           // 54
			std::uint8_t           numPackedVertices;  // 58
			std::uint8_t           numSharedIndices;   // 59
			std::uint16_t          leafIndex;          // 5A
			std::uint8_t           page;               // 5C - added to its shared vertices' indices, << 16
			std::uint8_t           flags;              // 5D
			std::uint8_t           layerData;          // 5E
			std::uint8_t           unusedData;         // 5F
		};
		static_assert(sizeof(Section) == 0x60);

		/**
		 * Two triangles (0, 1, 2) and (0, 2, 3), one when the last two are equal. An index below the section's GetPackedVertexCount
		 * is a packed vertex, else a shared one's index. DE AD DE AD marks a removed one; IsCustom tells one that is no triangle.
		 */
		struct Primitive
		{
		public:
			/**
			 * Whether this is a convex piece instead: indices[1] words of sharedVerticesIndex from indices[0] on, encoded.
			 */
			[[nodiscard]] bool IsCustom() const noexcept { return indices[1] == indices[2] && indices[2] == indices[3]; }

			// members
			std::uint8_t indices[4];  // 0
		};
		static_assert(sizeof(Primitive) == 0x4);

		struct MeshTree
		{
		public:
			// members
			hkArray<std::uint32_t> nodes;                // 00
			hkVector4f             domainMin;            // 10
			hkVector4f             domainMax;            // 20
			std::int32_t           numPrimitiveKeys;     // 30
			std::int32_t           bitsPerKey;           // 34
			std::uint32_t          maxKeyValue;          // 38
			std::uint32_t          pad3C;                // 3C
			hkArray<Section>       sections;             // 40
			hkArray<Primitive>     primitives;           // 50
			hkArray<std::uint16_t> sharedVerticesIndex;  // 60
			hkArray<std::uint32_t> packedVertices;       // 70 - 11, 11 and 10 bits from the low end, in the section's steps
			hkArray<std::uint64_t> sharedVertices;       // 80 - 21, 21 and 22 bits from the low end, over the mesh's domain
			hkArray<std::uint64_t> primitiveDataRuns;    // 90
		};
		static_assert(sizeof(MeshTree) == 0xA0);

		/**
		 * The triangles of the mesh.
		 */
		[[nodiscard]] const MeshTree& GetMeshTree() const noexcept { return REL::RelocateMember<const MeshTree>(this, 0x10); }

		// members
		MeshTree     meshTree;  // 10
		hkcdSimdTree simdTree;  // B0
	};
	static_assert(sizeof(hknpCompressedMeshShapeData) == 0xD0);
}
