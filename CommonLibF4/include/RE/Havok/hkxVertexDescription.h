#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	struct hkxVertexDescription
	{
	public:
		enum class DataType : std::int32_t
		{
			kNone = 0,
			kUint8 = 1,
			kInt16 = 2,
			kUint32 = 3,
			kFloat = 4
		};

		enum class DataUsage : std::int32_t
		{
			kNone = 0,
			kPosition = 1,
			kColor = 2,
			kNormal = 4,
			kTangent = 8,
			kBinormal = 16,
			kTexcoord = 32,
			kBlendweights = 64,
			kBlendindices = 128,
			kUserdata = 256
		};

		struct ElementDecl
		{
		public:
			// members
			std::uint32_t                                          byteOffset;   // 00
			hkEnum<hkxVertexDescription::DataType, std::uint16_t>  type;         // 04
			hkEnum<hkxVertexDescription::DataUsage, std::uint16_t> usage;        // 06
			std::uint32_t                                          byteStride;   // 08
			std::uint8_t                                           numElements;  // 0C
			hkStringPtr                                            channelID;    // 10
		};
		static_assert(sizeof(ElementDecl) == 0x18);

		// members
		hkArray<ElementDecl> decls;  // 00
	};
	static_assert(sizeof(hkxVertexDescription) == 0x10);
}
