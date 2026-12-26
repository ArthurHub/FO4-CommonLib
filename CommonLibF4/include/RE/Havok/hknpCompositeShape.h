#pragma once

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkHeap.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpMinMaxQuadTree.h"
#include "RE/Havok/hknpShape.h"

namespace RE
{
	class hknpExternMeshShapeGeometry;
	class hknpShape;
	struct hknpExternMeshShapeData;

	/**
	 * The base of the shapes made of parts, which a shape key names.
	 */
	class __declspec(novtable) hknpCompositeShape :
		public hknpShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompositeShape };
		static constexpr auto VTABLE{ VTABLE::hknpCompositeShape };

		// members
		hknpSparseCompactMap<std::uint16_t> edgeWeldingMap;     // 30
		std::uint32_t                       shapeTagCodecInfo;  // 58
	};
	static_assert(offsetof(hknpCompositeShape, edgeWeldingMap) == 0x30);
	static_assert(sizeof(hknpCompositeShape) == 0x60);

	/**
	 * A hknpCompositeShape of the engine's.
	 */
	class __declspec(novtable) hknpHeightFieldShape :
		public hknpCompositeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHeightFieldShape };
		static constexpr auto VTABLE{ VTABLE::hknpHeightFieldShape };

		// add
		virtual void GetQuadInfoAt();    // 1E - PDB: hknpCompressedHeightFieldShape::getQuadInfoAt(int,int,hkVector4f*,ushort*,uint*)
		virtual void GetCoarseMinMax();  // 1F - PDB: hknpHeightFieldShape::getCoarseMinMax(int,int,int,hkVector4f*,hkVector4f*)

		// members
		hkAabb             aabb;                          // 60
		hkVector4f         floatToIntScale;               // 80
		hkVector4f         intToFloatScale;               // 90
		std::int32_t       intSizeX;                      // A0
		std::int32_t       intSizeZ;                      // A4
		std::int32_t       numBitsX;                      // A8
		std::int32_t       numBitsZ;                      // AC
		hknpMinMaxQuadTree minMaxTree;                    // B0
		std::int32_t       minMaxTreeCoarseness;          // E0
		hkBool             includeShapeKeyInSdfContacts;  // E4
	};
	static_assert(sizeof(hknpHeightFieldShape) == 0xF0);

	/**
	 * A hknpHeightFieldShape of the engine's.
	 */
	class __declspec(novtable) hknpCompressedHeightFieldShape :
		public hknpHeightFieldShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompressedHeightFieldShape };
		static constexpr auto VTABLE{ VTABLE::hknpCompressedHeightFieldShape };

		// members
		hkArray<std::uint16_t> storage;       // F0
		hkArray<std::uint16_t> shapeTags;     // 100
		hkBool                 triangleFlip;  // 110
		float                  offset;        // 114
		float                  scale;         // 118
	};
	static_assert(sizeof(hknpCompressedHeightFieldShape) == 0x120);

	/**
	 * A mesh whose triangles are not its own: it keeps a tree of their boxes and asks the geometry for each. The quick way to a
	 * collision mesh made at run time: a compressed mesh has to be packed first. For fixed and keyframed bodies.
	 */
	class __declspec(novtable) hknpExternMeshShape :
		public hknpCompositeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpExternMeshShape };
		static constexpr auto VTABLE{ VTABLE::hknpExternMeshShape };

		enum class RebuildFlagsEnum : std::uint32_t
		{
			kUseDoubleBuffering = 1u << 0,
			kRefitOnly = 1u << 1
		};

		/**
		 * Makes one on Havok's heap with one reference, the caller's; it takes one of a_geometry. The tree is built here. A triangle
		 * whose doubled area, squared, is below a_tolerance is left out. a_simdTree adds the tree that casts go through faster.
		 */
		[[nodiscard]] static hknpExternMeshShape* Create(hknpExternMeshShapeGeometry* a_geometry, bool a_simdTree = true, float a_tolerance = 1.0E-12F)
		{
			using func_t = hknpExternMeshShape* (*)(hknpExternMeshShape*, hknpExternMeshShapeGeometry*, bool, float);
			static REL::Relocation<func_t> func{ REL::VariantID(856544, 2281135, 0x1EADD10) };  // VR: checked
			auto*                          memory = static_cast<hknpExternMeshShape*>(hkHeap::Alloc(static_cast<std::int32_t>(sizeof(hknpExternMeshShape))));
			return memory ? func(memory, a_geometry, a_simdTree, a_tolerance) : nullptr;
		}

		// members
		alignas(0x10) hkRefPtr<hknpExternMeshShapeGeometry> geometry;  // 60
		hkRefPtr<hknpExternMeshShapeData> boundingVolumeData;          // 68
	};
	static_assert(sizeof(hknpExternMeshShape) == 0x70);

	/**
	 * A hknpCompositeShape of the engine's.
	 */
	class __declspec(novtable) hknpLodShape :
		public hknpCompositeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpLodShape };
		static constexpr auto VTABLE{ VTABLE::hknpLodShape };

		struct LevelOfDetailInfo
		{
		public:
			// members
			float maxDistance;  // 00
			float maxShrink;    // 04
		};
		static_assert(sizeof(LevelOfDetailInfo) == 0x8);

		// members
		std::int32_t      numLevelsOfDetail;       // 60
		LevelOfDetailInfo infos[8];                // 64
		hknpShape*        shapes[8];               // A8
		std::uint32_t     shapesMemorySizes[8];    // E8
		std::int32_t      indexCurrentShapeOnSpu;  // 108
		hknpShape*        currentShapePpuAddress;  // 110
		hkAabb            maximumAabb;             // 120
	};
	static_assert(sizeof(hknpLodShape) == 0x140);
}
