#pragma once

#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	struct hclRuntimeConversionInfo
	{
	public:
		enum class VectorConversion : std::int32_t
		{
			kFloat4 = 0,
			kFloat3 = 1,
			kByte4 = 2,
			kShort3 = 3,
			kHfloat3 = 4,
			kCustomA = 20,
			kCustomB = 21,
			kCustomC = 22,
			kCustomD = 23,
			kCustomE = 24,
			kNone = 250
		};

		struct ElementConversion
		{
		public:
			// members
			std::uint8_t                                                     index;       // 00
			std::uint8_t                                                     offset;      // 01
			hkEnum<hclRuntimeConversionInfo::VectorConversion, std::uint8_t> conversion;  // 02
		};
		static_assert(sizeof(ElementConversion) == 0x3);

		struct SlotConversion
		{
		public:
			// members
			std::uint8_t elements[4];   // 00
			std::uint8_t numElements;   // 04
			std::uint8_t index;         // 05
			hkBool       partialWrite;  // 06
		};
		static_assert(sizeof(SlotConversion) == 0x7);

		// members
		SlotConversion    slotConversions[4];     // 00
		ElementConversion elementConversions[4];  // 1C
		std::uint8_t      numSlotsConverted;      // 28
		std::uint8_t      numElementsConverted;   // 29
	};
	static_assert(sizeof(hclRuntimeConversionInfo) == 0x2A);

	struct hclBufferLayout
	{
	public:
		enum class SlotFlags : std::uint32_t
		{
			kNoAlignedStart = 0,
			k16ByteAlignedStart = 1,
			k64ByteAlignedStart = 3
		};

		enum class TriangleFormat : std::uint8_t
		{
			kThreeInt32s = 0,
			kThreeInt16s = 1,
			kOther = 2
		};

		struct Slot
		{
		public:
			// members
			hkEnum<hclBufferLayout::SlotFlags, std::uint8_t> flags;   // 00
			std::uint8_t                                     stride;  // 01
		};
		static_assert(sizeof(Slot) == 0x2);

		struct BufferElement
		{
		public:
			// members
			hkEnum<hclRuntimeConversionInfo::VectorConversion, std::uint8_t> vectorConversion;  // 00
			std::uint8_t                                                     vectorSize;        // 01
			std::uint8_t                                                     slotId;            // 02
			std::uint8_t                                                     slotStart;         // 03
		};
		static_assert(sizeof(BufferElement) == 0x4);

		// members
		BufferElement                        elementsLayout[4];  // 00
		Slot                                 slots[4];           // 10
		std::uint8_t                         numSlots;           // 18
		hkEnum<TriangleFormat, std::uint8_t> triangleFormat;     // 19
	};
	static_assert(sizeof(hclBufferLayout) == 0x1A);
}
