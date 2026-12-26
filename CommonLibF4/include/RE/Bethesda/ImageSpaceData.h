#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTexture.h"

namespace RE
{
	namespace BSGraphics
	{
		class Texture;
	}

	struct ImageSpaceBaseData
	{
	public:
		struct HDR  // HNAM
		{
		public:
			// members
			float eyeAdaptSpeed;          // 00
			float bloomBlurRadius;        // 04
			float bloomThreshold;         // 08
			float bloomScale;             // 0C
			float receiveBloomThreshold;  // 10
			float white;                  // 14
			float sunlightScale;          // 18
			float skyScale;               // 1C
			float eyeAdaptStrength;       // 20
		};
		static_assert(sizeof(HDR) == 0x24);

		struct Cinematic  // CNAM
		{
		public:
			// members
			float saturation;  // 0
			float brightness;  // 4
			float contrast;    // 8
		};
		static_assert(sizeof(Cinematic) == 0xC);

		struct Tint  // TNAM
		{
		public:
			struct ColorF
			{
			public:
				// members
				float red;    // 0
				float green;  // 4
				float blue;   // 8
			};
			static_assert(sizeof(ColorF) == 0xC);

			// members
			float  amount;  // 00
			ColorF color;   // 04
		};
		static_assert(sizeof(Tint) == 0x10);

		struct DepthOfField  // DNAM
		{
		public:
			// members
			float strength;          // 00
			float distance;          // 04
			float range;             // 08
			float mode;              // 0C - a whole number: DepthOfFieldMode in bits 0 and 1, the sky's flag in bit 2, the blur's radius above
			float vignetteRadius;    // 10
			float vignetteStrength;  // 14
		};
		static_assert(sizeof(DepthOfField) == 0x18);

		// dofData by name.
		[[nodiscard]] DepthOfField&       GetDepthOfField() noexcept { return *reinterpret_cast<DepthOfField*>(dofData); }
		[[nodiscard]] const DepthOfField& GetDepthOfField() const noexcept { return *reinterpret_cast<const DepthOfField*>(dofData); }

		/**
		 * Adds a_data times a_weight to a_sum, field by field: a blend is one for each part, from zero. The number at 4C is a whole one:
		 * its lowest three bits are flags, which are joined, and the rest is added.
		 */
		static void WeightedAdd(ImageSpaceBaseData& a_sum, const ImageSpaceBaseData& a_data, float a_weight)
		{
			using func_t = decltype(&ImageSpaceBaseData::WeightedAdd);
			static REL::Relocation<func_t> func{ REL::RelocationID(1348012, 2318275) };  // VR: tested
			return func(a_sum, a_data, a_weight);
		}

		// members
		HDR       hdrData;        // 00
		Cinematic cinematicData;  // 24
		Tint      tintData;       // 30
		float     dofData[6];     // 40
	};
	static_assert(sizeof(ImageSpaceBaseData) == 0x58);

	struct ImageSpaceLUTData
	{
	public:
		// members
		BSFixedString        filename[4];   // 00
		float                weight[4];     // 20
		NiPointer<NiTexture> niTexture[4];  // 30
		BSGraphics::Texture* texture[4];    // 50
	};
	static_assert(sizeof(ImageSpaceLUTData) == 0x70);

	struct ImageSpaceModData
	{
	public:
		// members
		float data[20];  // 00
	};
	static_assert(sizeof(ImageSpaceModData) == 0x50);

	struct ImageSpaceData
	{
	public:
		// members
		ImageSpaceBaseData baseData;           //00
		ImageSpaceModData  modData;            //58
		float              highestTintAmount;  //A8
		float              highestFadeAmount;  //AC
	};
	static_assert(sizeof(ImageSpaceData) == 0xB0);
}
