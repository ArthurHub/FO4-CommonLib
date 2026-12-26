#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hclBoneSpaceDeformer
	{
	public:
		enum class ControlByte : std::int32_t
		{
			kFourBlend = 0,
			kThreeBlend = 1,
			kTwoBlend = 2,
			kOneBlend = 3,
			kNextSpuBatch = 4
		};

		struct FourBlendEntryBlock
		{
		public:
			// members
			std::uint16_t vertexIndices[4];  // 00
			std::uint16_t boneIndices[16];   // 08
			std::uint8_t  padding[8];        // 28
		};
		static_assert(sizeof(FourBlendEntryBlock) == 0x30);

		struct ThreeBlendEntryBlock
		{
		public:
			// members
			std::uint16_t vertexIndices[5];  // 00
			std::uint16_t boneIndices[15];   // 0A
			std::uint8_t  padding[8];        // 28
		};
		static_assert(sizeof(ThreeBlendEntryBlock) == 0x30);

		struct TwoBlendEntryBlock
		{
		public:
			// members
			std::uint16_t vertexIndices[8];  // 00
			std::uint16_t boneIndices[16];   // 10
		};
		static_assert(sizeof(TwoBlendEntryBlock) == 0x30);

		struct OneBlendEntryBlock
		{
		public:
			// members
			std::uint16_t vertexIndices[16];  // 00
			std::uint16_t boneIndices[16];    // 20
		};
		static_assert(sizeof(OneBlendEntryBlock) == 0x40);

		struct LocalBlockP
		{
		public:
			struct N
			{
			public:
				struct T
				{
				public:
					struct B
					{
					public:
						// members
						hkVector4f   localPosition[16];   // 000
						std::int16_t localNormal[64];     // 100
						std::int16_t localTangent[64];    // 180
						std::int16_t localBiTangent[64];  // 200
					};
					static_assert(sizeof(B) == 0x280);

					// members
					hkVector4f   localPosition[16];  // 000
					std::int16_t localNormal[64];    // 100
					std::int16_t localTangent[64];   // 180
				};
				static_assert(sizeof(T) == 0x200);

				// members
				hkVector4f   localPosition[16];  // 000
				std::int16_t localNormal[64];    // 100
			};
			static_assert(sizeof(N) == 0x180);

			// members
			hkVector4f localPosition[16];  // 00
		};
		static_assert(sizeof(LocalBlockP) == 0x100);

		struct LocalBlockUnpackedP
		{
		public:
			struct N
			{
			public:
				struct T
				{
				public:
					struct B
					{
					public:
						// members
						hkVector4f localPosition[16];   // 000
						hkVector4f localNormal[16];     // 100
						hkVector4f localTangent[16];    // 200
						hkVector4f localBiTangent[16];  // 300
					};
					static_assert(sizeof(B) == 0x400);

					// members
					hkVector4f localPosition[16];  // 000
					hkVector4f localNormal[16];    // 100
					hkVector4f localTangent[16];   // 200
				};
				static_assert(sizeof(T) == 0x300);

				// members
				hkVector4f localPosition[16];  // 000
				hkVector4f localNormal[16];    // 100
			};
			static_assert(sizeof(N) == 0x200);

			// members
			hkVector4f localPosition[16];  // 00
		};
		static_assert(sizeof(LocalBlockUnpackedP) == 0x100);

		// members
		hkArray<FourBlendEntryBlock>  fourBlendEntries;   // 00
		hkArray<ThreeBlendEntryBlock> threeBlendEntries;  // 10
		hkArray<TwoBlendEntryBlock>   twoBlendEntries;    // 20
		hkArray<OneBlendEntryBlock>   oneBlendEntries;    // 30
		hkArray<std::uint8_t>         controlBytes;       // 40
		std::uint16_t                 startVertexIndex;   // 50
		std::uint16_t                 endVertexIndex;     // 52
		std::uint16_t                 batchSizeSpu;       // 54
		hkBool                        partialWrite;       // 56
	};
	static_assert(sizeof(hclBoneSpaceDeformer) == 0x58);
}
