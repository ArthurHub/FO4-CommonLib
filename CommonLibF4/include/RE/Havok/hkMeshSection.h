#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	struct hkMeshBoneIndexMapping;
	class hkMeshMaterial;
	class hkMeshVertexBuffer;

	struct hkMeshBoneIndexMapping
	{
	public:
		// members
		hkArray<std::int16_t> mapping;  // 00
	};
	static_assert(sizeof(hkMeshBoneIndexMapping) == 0x10);

	struct hkMeshSection
	{
	public:
		enum class MeshSectionIndexType : std::uint8_t
		{
			kNone = 0,
			kUint16 = 1,
			kUint32 = 2
		};

		enum class PrimitiveType : std::uint8_t
		{
			kUnknown = 0,
			kPointList = 1,
			kLineList = 2,
			kTriangleList = 3,
			kTriangleStrip = 4
		};

		// members
		hkEnum<PrimitiveType, std::uint8_t>        primitiveType;     // 00
		std::int32_t                               numPrimitives;     // 04
		std::int32_t                               numIndices;        // 08
		std::int32_t                               vertexStartIndex;  // 0C
		std::int32_t                               transformIndex;    // 10
		hkEnum<MeshSectionIndexType, std::uint8_t> indexType;         // 14
		void*                                      indices;           // 18
		hkMeshVertexBuffer*                        vertexBuffer;      // 20
		hkMeshMaterial*                            material;          // 28
		hkMeshBoneIndexMapping*                    boneMatrixMap;     // 30
		std::int32_t                               sectionIndex;      // 38
	};
	static_assert(sizeof(hkMeshSection) == 0x40);

	struct hkMeshSectionCinfo
	{
	public:
		// members
		hkMeshVertexBuffer*                                       vertexBuffer;      // 00
		hkMeshMaterial*                                           material;          // 08
		hkMeshBoneIndexMapping                                    boneMatrixMap;     // 10
		hkEnum<hkMeshSection::PrimitiveType, std::uint8_t>        primitiveType;     // 20
		std::int32_t                                              numPrimitives;     // 24
		hkEnum<hkMeshSection::MeshSectionIndexType, std::uint8_t> indexType;         // 28
		void*                                                     indices;           // 30
		std::int32_t                                              vertexStartIndex;  // 38
		std::int32_t                                              transformIndex;    // 3C
	};
	static_assert(sizeof(hkMeshSectionCinfo) == 0x40);

	struct hkVertexFormat
	{
	public:
		enum class ComponentType : std::int32_t
		{
			kNone = 0,
			kInt8 = 1,
			kUint8 = 2,
			kInt16 = 3,
			kUint16 = 4,
			kInt32 = 5,
			kUint32 = 6,
			kUint8Dword = 7,
			kArgb32 = 8,
			kFloat16 = 9,
			kFloat32 = 10,
			kVector4 = 11,
			kLast = 12
		};

		enum class ComponentUsage : std::int32_t
		{
			kNone = 0,
			kPosition = 1,
			kNormal = 2,
			kColor = 3,
			kTangent = 4,
			kBinormal = 5,
			kBlendMatrixIndex = 6,
			kBlendWeights = 7,
			kBlendWeightsLastImplied = 8,
			kTexCoord = 9,
			kPointSize = 10,
			kUser = 11,
			kLast = 12
		};

		enum class HintFlags : std::uint32_t
		{
			kRead = 1u << 0,
			kWrite = 1u << 1,
			kDynamic = 1u << 2,
			kNotShared = 1u << 3
		};

		enum class SharingType : std::int32_t
		{
			kAllShared = 0,
			kAllNotShared = 1,
			kMixture = 2
		};

		struct Element
		{
		public:
			// members
			hkEnum<hkVertexFormat::ComponentType, std::uint8_t>  dataType;   // 00
			std::uint8_t                                         numValues;  // 01
			hkEnum<hkVertexFormat::ComponentUsage, std::uint8_t> usage;      // 02
			std::uint8_t                                         subUsage;   // 03
			hkFlags<hkVertexFormat::HintFlags, std::uint8_t>     flags;      // 04
			std::uint8_t                                         pad[3];     // 05
		};
		static_assert(sizeof(Element) == 0x8);

		// members
		Element      elements[32];  // 000
		std::int32_t numElements;   // 100
	};
	static_assert(sizeof(hkVertexFormat) == 0x104);
}
