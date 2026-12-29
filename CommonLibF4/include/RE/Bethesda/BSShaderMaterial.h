#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSGraphics.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTextureDB.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSLightingShaderMaterialEnvmap;
	class BSTextureSet;
	class NiTexture;

	class __declspec(novtable) BSShaderMaterial :
		public BSIntrusiveRefCounted  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShaderMaterial };
		static constexpr auto VTABLE{ VTABLE::BSShaderMaterial };

		enum class Feature
		{
			kNone = static_cast<std::underlying_type_t<Feature>>(-1),
			kDefault = 0,
			kEnvmap,
			kGlowmap,
			kParallax,
			kFace,
			kSkinTint,
			kHairTint,
			kParallaxOcc,
			kLandscape,
			kLODLandscape,
			kSnow,
			kMultiLayerParallax,
			kTreeAnim,
			kLODObjects,
			kMultiIndexSnow,
			kLODObjectsHD,
			kEye,
			kCloud,
			kLODLandscapeNoise,
			kLODLandscapeBlend,
			kDismemberment
		};

		enum class Type
		{
			kBase = 0,
			kEffect = 1,
			kLighting = 2,
			kWater = 3
		};

		virtual ~BSShaderMaterial();

		// add
		virtual BSShaderMaterial* Create();                                                     // 01
		virtual void              CopyMembers(const BSShaderMaterial* a_other);                 // 02
		virtual std::uint32_t     ComputeCRC32(std::uint32_t a_uniqueID, bool a_combining);     // 03
		virtual BSShaderMaterial* GetDefault();                                                 // 04
		virtual Feature           GetFeature();                                                 // 05
		virtual Type              GetType();                                                    // 06
		virtual void              ReceiveValuesFromRootMaterial(BSShaderProperty* a_property);  // 07
		virtual bool              DoIsCopy(const BSShaderMaterial* a_other);                    // 08

		/**
		 * Whether a_other has this material's type and UV offsets and scales (to a small epsilon), and DoIsCopy says the
		 * rest match.
		 */
		[[nodiscard]] bool IsCopy(const BSShaderMaterial* a_other) const
		{
			using func_t = decltype(&BSShaderMaterial::IsCopy);
			static REL::Relocation<func_t> func{ REL::RelocationID(240430, 2318087) };  // VR: checked
			return func(this, a_other);
		}

		// hashKey of a material outside the shared material cache (acquired with SetMaterial(material, true))
		static constexpr std::uint32_t UNIQUE_HASH_KEY{ 0xFFFFFFFF };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
		// VR has one UV offset/scale pair, not two, so every member from hashKey on (and every derived material
		// member) sits 0x10 lower than on flat. Read from Fallout4VR.exe: CopyMembers 0x282E2B0 copies 0x0C-0x1B,
		// BSShaderProperty::SetMaterial 0x278EF20 writes hashKey / uniqueCode.
		NiPoint2      texCoordOffset[1];  // 0C
		NiPoint2      texCoordScale[1];   // 14
		std::uint32_t hashKey;            // 1C
		std::uint32_t uniqueCode;         // 20
#else
		NiPoint2      texCoordOffset[2];  // 0C
		NiPoint2      texCoordScale[2];   // 1C
		std::uint32_t hashKey;            // 2C
		std::uint32_t uniqueCode;         // 30
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(sizeof(BSShaderMaterial) == 0x28);
#else
	static_assert(sizeof(BSShaderMaterial) == 0x38);
#endif

	class __declspec(novtable) BSEffectShaderMaterial :
		public BSShaderMaterial  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEffectShaderMaterial };
		static constexpr auto VTABLE{ VTABLE::BSEffectShaderMaterial };

		/**
		 * Asks the texture database for the material's textures by their paths. a_checkHD is handed
		 * on with each.
		 */
		void LoadTextures(bool a_checkHD)
		{
			using func_t = decltype(&BSEffectShaderMaterial::LoadTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(1047095, 2318776) };  // VR: checked
			return func(this, a_checkHD);
		}

		// members - offsets are VR's, read from Fallout4VR.exe: Create 0x2894720 allocates 0xB0, CopyMembers
		// 0x2894780 and BSEffectShaderProperty::LoadBinary 0x279DFC0 place the members, the draw setup 0x279E950
		// reads baseTexture. Flat has each of them 0x10 higher, behind the larger base, and ends with envMapMinLOD.
		float                falloffStartAngle;      // 28 - cosine of the view angle the falloff starts at
		float                falloffStopAngle;       // 2C
		float                falloffStartOpacity;    // 30
		float                falloffStopOpacity;     // 34
		NiColorA             baseColor;              // 38 - alpha is the material alpha
		NiPointer<NiTexture> baseTexture;            // 48
		NiPointer<NiTexture> grayscaleTexture;       // 50
		NiPointer<NiTexture> envMapTexture;          // 58
		NiPointer<NiTexture> envMapMaskTexture;      // 60
		NiPointer<NiTexture> normalTexture;          // 68
		float                softDepth;              // 70
		float                baseColorScale;         // 74 - emissive multiplier
		BSFixedString        baseTextureName;        // 78 - Data-relative, "Textures\..."
		BSFixedString        grayscaleTextureName;   // 80
		BSFixedString        envMapTextureName;      // 88
		BSFixedString        envMapMaskTextureName;  // 90
		BSFixedString        normalTextureName;      // 98
		float                envMapScale;            // A0
		std::uint8_t         textureClampMode;       // A4
		std::uint8_t         lightingInfluence;      // A5
		std::uint8_t         envMapMinLOD;           // A6
		std::uint8_t         padA7;                  // A7
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint32_t unkA8;  // A8
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSEffectShaderMaterial) == 0xB0);
#else
	static_assert(sizeof(BSEffectShaderMaterial) == 0xB8);
#endif

	struct __declspec(novtable) BSLightingShaderMaterialBase :
		public BSShaderMaterial  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialBase };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialBase };

		// add
		virtual const BSLightingShaderMaterialEnvmap* IsLightingShaderMaterialEnvmap();                                                     // 09
		virtual void                                  ClearTextures();                                                                      // 0A
		virtual std::uint32_t                         GetTextures(NiTexture** a_textures, std::uint32_t a_arraySize);                       // 0B
		virtual void                                  SaveBinary(NiStream* a_stream);                                                       // 0C
		virtual void                                  LoadBinary(NiStream* a_stream);                                                       // 0D
		virtual void                                  OnPrefetchTextures(TextureDBHandle* a_outHandles, const BSTextureSet* a_textureSet);  // 0E
		virtual void                                  OnLoadTextureSet1(const BSTextureSet* a_textureSet, TextureDBHandle* a_inHandles);    // 0F
		virtual void                                  OnLoadTextureSet2(const BSTextureSet* a_textureSet);                                  // 10
		virtual void                                  DoReceiveValuesFromRootMaterial(const BSShaderData& a_rootData);                      // 11

		void OnLoadTextureSet(const BSTextureSet* a_textureSet, TextureDBHandle* a_inHandles)
		{
			return OnLoadTextureSet1(a_textureSet, a_inHandles);
		}

		void OnLoadTextureSet(const BSTextureSet* a_textureSet)
		{
			return OnLoadTextureSet2(a_textureSet);
		}

		/**
		 * A new lighting material of the class for a_feature (a BSShaderMaterial::Feature, 0 to 0x13), made on the
		 * calling thread's scrap heap; null for any other value. F4SE copies a material into one before a swap.
		 */
		[[nodiscard]] static BSLightingShaderMaterialBase* CreateOnScrapHeap(std::uint32_t a_feature)
		{
			using func_t = decltype(&BSLightingShaderMaterialBase::CreateOnScrapHeap);
			static REL::Relocation<func_t> func{ REL::RelocationID(889063, 2317668) };  // VR: tested
			return func(a_feature);
		}

		/**
		 * Makes a_textureSet the material's, unless it is null, and loads the textures of the set the material then has. The code reads
		 * neither a_path nor a_unk3.
		 */
		void LoadTextureSet(const char* a_path, BSTextureSet* a_textureSet, bool a_unk3)
		{
			using func_t = decltype(&BSLightingShaderMaterialBase::LoadTextureSet);
			static REL::Relocation<func_t> func{ REL::RelocationID(1330664, 2317661) };  // VR: checked
			return func(this, a_path, a_textureSet, a_unk3);
		}

		// members
		NiColor                        specularColor;                  // 38 (VR 28)
		NiPointer<NiTexture>           diffuseTexture;                 // 48 (VR 38)
		NiPointer<NiTexture>           normalTexture;                  // 50 (VR 40)
		NiPointer<NiTexture>           rimSoftLightingTexture;         // 58 (VR 48)
		NiPointer<NiTexture>           smoothnessSpecMaskTexture;      // 60 (VR 50)
		NiPointer<NiTexture>           lookupTexture;                  // 68 (VR 58)
		BSGraphics::TextureAddressMode textureClampMode;               // 70 (VR 60)
		NiPointer<BSTextureSet>        textureSet;                     // 78 (VR 68)
		float                          materialAlpha;                  // 80 (VR 70)
		float                          refractionPower;                // 84 (VR 74)
		float                          smoothness;                     // 88 (VR 78)
		float                          specularColorScale;             // 8C (VR 7C)
		float                          fresnelPower;                   // 90 (VR 80)
		float                          wetnessControl_SpecScale;       // 94 (VR 84)
		float                          wetnessControl_SpecPowerScale;  // 98 (VR 88)
		float                          wetnessControl_SpecMin;         // 9C (VR 8C)
		float                          wetnessControl_EnvMapScale;     // A0 (VR 90)
		float                          wetnessControl_FresnelPower;    // A4 (VR 94)
		float                          wetnessControl_Metalness;       // A8 (VR 98)
		float                          subSurfaceLightRolloff;         // AC (VR 9C)
		float                          rimLightPower;                  // B0 (VR A0)
		float                          backLightPower;                 // B4 (VR A4)
		float                          lookupScale;                    // B8 (VR A8)
		BSNonReentrantSpinLock         loadTextureSetLock;             // BC (VR AC)
	};
	// VR: the same members 0x10 lower, after the smaller base (Fallout4VR.exe: Create 0x280D140 allocates 0xB0,
	// CopyMembers 0x280BB10 copies specularColor at 0x28 through lookupScale at 0xA8)
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(sizeof(BSLightingShaderMaterialBase) == 0xB0);
#else
	static_assert(sizeof(BSLightingShaderMaterialBase) == 0xC0);
#endif

	struct __declspec(novtable) BSLightingShaderMaterial :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterial };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterial };
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(sizeof(BSLightingShaderMaterial) == 0xB0);
#else
	static_assert(sizeof(BSLightingShaderMaterial) == 0xC0);
#endif

	// The lighting materials below add to the base; their members are 0x10 lower on FO4VR, after its smaller base.

	class __declspec(novtable) BSLightingShaderMaterialEnvmap :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialEnvmap };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialEnvmap };

		// members
		NiPointer<NiTexture> envTexture;                         // C0 - the environment map (the texture set's kEnv)
		NiPointer<NiTexture> envMaskTexture;                     // C8 - the environment map's mask
		float                envMapScale;                        // D0
		bool                 useScreenSpaceReflections;          // D4
		bool                 wetnessUsesScreenSpaceReflections;  // D5
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(sizeof(BSLightingShaderMaterialEnvmap) == 0xC8);
#else
	static_assert(sizeof(BSLightingShaderMaterialEnvmap) == 0xD8);
#endif

	class __declspec(novtable) BSLightingShaderMaterialFace :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialFace };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialFace };

		// members
		NiPointer<NiTexture> faceTexture;  // C0 - GetTextures and ClearTextures take it as a texture
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(sizeof(BSLightingShaderMaterialFace) == 0xB8);
#else
	static_assert(sizeof(BSLightingShaderMaterialFace) == 0xC8);
#endif

	class __declspec(novtable) BSLightingShaderMaterialGlowmap :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialGlowmap };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialGlowmap };

		// members
		NiPointer<NiTexture> glowTexture;  // C0 - the texture set's kGlow
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(sizeof(BSLightingShaderMaterialGlowmap) == 0xB8);
#else
	static_assert(sizeof(BSLightingShaderMaterialGlowmap) == 0xC8);
#endif

	class __declspec(novtable) BSLightingShaderMaterialSkinTint :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialSkinTint };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialSkinTint };

		// members
		NiColorA tintColor;  // C0 (VR B0) - RENAMED: unkC0 and unkC8 were its halves
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(sizeof(BSLightingShaderMaterialSkinTint) == 0xC0);
#else
	static_assert(sizeof(BSLightingShaderMaterialSkinTint) == 0xD0);
#endif

	/**
	 * A BSLightingShaderMaterialBase of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderMaterialDismemberment :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialDismemberment };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialDismemberment };

		// members
		NiPointer<NiTexture> texture;  // C0 (VR B0) - the texture set's kHeight; RENAMED: was unkC0
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShaderMaterialDismemberment) == 0xB8);
#else
	static_assert(sizeof(BSLightingShaderMaterialDismemberment) == 0xC8);
#endif

	/**
	 * A BSLightingShaderMaterialBase of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderMaterialEye :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialEye };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialEye };

		// members
		// RENAMED: unkC0 was all of them.
		NiPointer<NiTexture> envTexture;      // C0 (VR B0) - the texture set's kEnv
		NiPointer<NiTexture> envMaskTexture;  // C8 (VR B8)
		NiPoint3             eyeCenter[2];    // D0 (VR C0) - left, right
		float                envMapScale;     // E8 (VR D8)
		std::uint32_t        padEC;           // EC (VR DC)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShaderMaterialEye) == 0xE0);
#else
	static_assert(sizeof(BSLightingShaderMaterialEye) == 0xF0);
#endif

	/**
	 * A BSLightingShaderMaterialBase of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderMaterialHairTint :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialHairTint };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialHairTint };

		// members
		NiColor       tintColor;  // C0 (VR B0) - RENAMED: unkC0 was this and the padding
		std::uint32_t padCC;      // CC (VR BC)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShaderMaterialHairTint) == 0xC0);
#else
	static_assert(sizeof(BSLightingShaderMaterialHairTint) == 0xD0);
#endif

	/**
	 * A BSLightingShaderMaterialBase of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderMaterialLODLandscape :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialLODLandscape };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialLODLandscape };

		// members
		NiPointer<NiTexture> parentDiffuseTexture;          // C0 (VR B0)
		NiPointer<NiTexture> parentNormalTexture;           // C8
		NiPointer<NiTexture> landscapeNoiseTexture;         // D0
		NiPointer<NiTexture> landscapeDetailNormalTexture;  // D8
		float                terrainTexOffsetX;             // E0
		float                terrainTexOffsetY;             // E4
		float                terrainTexFade;                // E8
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShaderMaterialLODLandscape) == 0xE0);
#else
	static_assert(sizeof(BSLightingShaderMaterialLODLandscape) == 0xF0);
#endif

	/**
	 * A BSLightingShaderMaterialBase of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderMaterialLandscape :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialLandscape };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialLandscape };

		// members
		bool                 wetnessUsesScreenSpaceReflections[3];  // C0 (VR B0) - this and the next six: one value a texture of the landscape
		float                wetnessSpecScale[3];                   // C4
		float                wetnessSpecPowerScale[3];              // D0
		float                wetnessSpecMin[3];                     // DC
		float                wetnessEnvMapScale[3];                 // E8
		float                wetnessFresnelPower[3];                // F4
		float                wetnessMetalness[3];                   // 100
		std::uint32_t        landscapeTextureCount;                 // 10C
		NiPointer<NiTexture> landscapeDiffuseTextures[3];           // 110
		NiPointer<NiTexture> landscapeNormalTextures[3];            // 128
		NiPointer<NiTexture> landscapeSmoothSpecTextures[3];        // 140
		NiPointer<NiTexture> landscapeLODBlendTexture;              // 158
		NiPointer<NiTexture> landscapeNoiseTexture;                 // 160
		NiPointer<NiTexture> landscapeDetailNormalTexture;          // 168
		NiColorA             landBlendParams;                       // 170
		float                terrainTexOffsetX;                     // 180
		float                terrainTexOffsetY;                     // 184
		float                terrainTexFade;                        // 188
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShaderMaterialLandscape) == 0x180);
#else
	static_assert(sizeof(BSLightingShaderMaterialLandscape) == 0x190);
#endif

	/**
	 * A BSLightingShaderMaterialBase of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderMaterialMultiLayerParallax :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialMultiLayerParallax };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialMultiLayerParallax };

		// members
		// RENAMED: unkC0 was all of them. The floats' names are the NIF format's.
		NiPointer<NiTexture> layerTexture;         // C0 (VR B0) - the texture set's kMultilayer
		NiPointer<NiTexture> envTexture;           // C8 (VR B8) - the texture set's kEnv
		NiPointer<NiTexture> envMaskTexture;       // D0 (VR C0)
		float                innerLayerThickness;  // D8 (VR C8)
		float                refractionScale;      // DC (VR CC)
		NiPoint2             innerLayerScale;      // E0 (VR D0)
		float                envMapScale;          // E8 (VR D8)
		std::uint32_t        padEC;                // EC (VR DC)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShaderMaterialMultiLayerParallax) == 0xE0);
#else
	static_assert(sizeof(BSLightingShaderMaterialMultiLayerParallax) == 0xF0);
#endif

	/**
	 * A BSLightingShaderMaterialBase of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderMaterialParallax :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialParallax };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialParallax };

		// members
		NiPointer<NiTexture> heightTexture;  // C0 (VR B0) - the texture set's kHeight; RENAMED: was unkC0
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShaderMaterialParallax) == 0xB8);
#else
	static_assert(sizeof(BSLightingShaderMaterialParallax) == 0xC8);
#endif

	/**
	 * A BSLightingShaderMaterialBase of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderMaterialParallaxOcc :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialParallaxOcc };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialParallaxOcc };

		// members
		// RENAMED: unkC0 was all of them. The floats' names are the NIF format's.
		NiPointer<NiTexture> heightTexture;  // C0 (VR B0) - the texture set's kHeight
		float                maxPasses;      // C8 (VR B8)
		float                scale;          // CC (VR BC)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShaderMaterialParallaxOcc) == 0xC0);
#else
	static_assert(sizeof(BSLightingShaderMaterialParallaxOcc) == 0xD0);
#endif

	/**
	 * A BSLightingShaderMaterialBase of the engine's.
	 */
	class __declspec(novtable) BSLightingShaderMaterialSnow :
		public BSLightingShaderMaterialBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderMaterialSnow };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderMaterialSnow };

		// members
		NiColorA sparkleParams;  // C0 (VR B0) - four floats; RENAMED: was unkC0
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLightingShaderMaterialSnow) == 0xC0);
#else
	static_assert(sizeof(BSLightingShaderMaterialSnow) == 0xD0);
#endif

	/**
	 * The table every shape's material is shared through: equal materials are one object, and a changed one has to be a copy.
	 */
	class BSMaterialManager
	{
	public:
		/**
		 * The table, or null before the renderer has started.
		 */
		[[nodiscard]] static BSMaterialManager* GetSingleton()
		{
			static REL::Relocation<BSMaterialManager**> data{ REL::RelocationID(729144, 2691847, 729144, 4799140) };  // VR: tested
			return *data;
		}

		/**
		 * Gives the shared material equal to a_material, a new copy when there is none, with a reference the caller owns. With
		 * a_unique the copy isn't shared. BSShaderProperty::SetMaterial does this for a property.
		 */
		[[nodiscard]] BSShaderMaterial* RegisterMaterial(BSShaderMaterial* a_material, bool a_unique, bool a_defaultGlowmap)
		{
			using func_t = decltype(&BSMaterialManager::RegisterMaterial);
			static REL::Relocation<func_t> func{ REL::RelocationID(571316, 2318458) };  // VR: tested
			return func(this, a_material, a_unique, a_defaultGlowmap);
		}

		/**
		 * Gives a reference of RegisterMaterial back; the last one takes the material out of the table and deletes it.
		 */
		void UnregisterMaterial(BSShaderMaterial* a_material)
		{
			using func_t = decltype(&BSMaterialManager::UnregisterMaterial);
			static REL::Relocation<func_t> func{ REL::RelocationID(1393394, 2318459) };  // VR: tested
			return func(this, a_material);
		}

		// members
		std::uint64_t      unk00;          // 00
		BSShaderMaterial** table;          // 08
		std::uint32_t      tableSize;      // 10
		std::uint32_t      active;         // 14 - the materials in it
		std::uint32_t      maxActive;      // 18 - more than these and the table grows
		std::uint32_t      uniqueCounter;  // 1C
		std::uint32_t      control;        // 20 - the lock
	};
}
