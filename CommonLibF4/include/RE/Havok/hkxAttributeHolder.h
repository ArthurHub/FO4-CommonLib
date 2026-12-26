#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkReferencedObject;
	class hkxMaterial;
	struct hkxAttributeGroup;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxAttributeHolder :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxAttributeHolder };
		static constexpr auto VTABLE{ VTABLE::hkxAttributeHolder };

		// members
		hkArray<hkxAttributeGroup> attributeGroups;  // 10
	};
	static_assert(sizeof(hkxAttributeHolder) == 0x20);

	/**
	 * A hkxAttributeHolder of the engine's.
	 */
	class __declspec(novtable) hkxMaterial :
		public hkxAttributeHolder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxMaterial };
		static constexpr auto VTABLE{ VTABLE::hkxMaterial };

		enum class TextureType : std::int32_t
		{
			kUnknown = 0,
			kDiffuse = 1,
			kReflection = 2,
			kBump = 3,
			kNormal = 4,
			kDisplacement = 5,
			kSpecular = 6,
			kSpecularandgloss = 7,
			kOpacity = 8,
			kEmissive = 9,
			kRefraction = 10,
			kGloss = 11,
			kDominants = 12,
			kNotexported = 13
		};

		enum class PropertyKey : std::int32_t
		{
			kTypeBlend = 1,
			kUvIdStage0 = 256,
			kUvIdStage1 = 257,
			kUvIdStage2 = 258,
			kUvIdStage3 = 259,
			kUvIdStage4 = 260,
			kUvIdStage5 = 261,
			kUvIdStage6 = 262,
			kUvIdStage7 = 263,
			kUvIdStage8 = 264,
			kUvIdStage9 = 265,
			kUvIdStage10 = 266,
			kUvIdStage11 = 267,
			kUvIdStage12 = 268,
			kUvIdStage13 = 269,
			kUvIdStage14 = 270,
			kUvIdStage15 = 271,
			kUvIdStageMax = 272
		};

		enum class UVMappingAlgorithm : std::uint32_t
		{
			kSrt = 0,
			kTrs = 1,
			k3DsmaxStyle = 2,
			kMayaStyle = 3
		};

		enum class Transparency : std::uint8_t
		{
			kTransp_none = 0,
			kTransp_alpha = 2,
			kTransp_additive = 3,
			kTransp_colorkey = 4,
			kTransp_subtractive = 9
		};

		struct Property
		{
		public:
			// members
			std::uint32_t key;    // 00
			std::uint32_t value;  // 04
		};
		static_assert(sizeof(Property) == 0x8);

		struct TextureStage
		{
		public:
			// members
			hkReferencedObject*                            texture;        // 00
			hkEnum<hkxMaterial::TextureType, std::int32_t> usageHint;      // 08
			std::int32_t                                   tcoordChannel;  // 0C - default -1
		};
		static_assert(sizeof(TextureStage) == 0x10);

		// members
		hkStringPtr                               name;                // 20
		hkArray<TextureStage>                     stages;              // 28
		hkVector4f                                diffuseColor;        // 40
		hkVector4f                                ambientColor;        // 50
		hkVector4f                                specularColor;       // 60
		hkVector4f                                emissiveColor;       // 70
		hkArray<hkxMaterial*>                     subMaterials;        // 80
		hkRefPtr<hkReferencedObject>              extraData;           // 90
		float                                     uvMapScale[2];       // 98 - default 1
		float                                     uvMapOffset[2];      // A0
		float                                     uvMapRotation;       // A8
		hkEnum<UVMappingAlgorithm, std::uint32_t> uvMapAlgorithm;      // AC
		float                                     specularMultiplier;  // B0
		float                                     specularExponent;    // B4
		hkEnum<Transparency, std::uint8_t>        transparency;        // B8
		std::uint64_t                             userData;            // C0
		hkArray<Property>                         properties;          // C8
	};
	static_assert(sizeof(hkxMaterial) == 0xE0);
}
