#pragma once

#include "RE/Bethesda/BSGraphics.h"
#include "RE/Bethesda/BSResource.h"
#include "RE/Bethesda/BSResource/Stream.h"
#include "RE/Bethesda/BSShaderManager.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTextureSet.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/Bethesda/TESBoundObjects.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiAlphaProperty.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class TESFile;

	class BSEffectShaderProperty;
	class BSLightingShaderProperty;
	class BSEffectShaderPropertyColorController;
	class BSEffectShaderPropertyFloatController;
	class BSLightingShaderPropertyColorController;
	class BSLightingShaderPropertyFloatController;
	class BSLightingShaderPropertyUShortController;
	class BSNiAlphaPropertyTestRefController;
	class BSGeometry;
	class BSShaderTextureSet;
	class DecalData;
	class NiAVObject;

	/**
	 * The readers of data by parts: a file's, a plugin's records.
	 */
	namespace BSStreamer
	{
		/**
		 * A reader over memory from the scrap heap. Its fields are not mapped.
		 */
		class ScrapStreamer;

		/**
		 * Reads forms' records from a plugin.
		 */
		class BGSFormStreamer
		{
		public:
			/**
			 * Reads the next record into a form: a new one, or one that is there already.
			 */
			void ReadForm(TESForm*& a_form)
			{
				using func_t = decltype(&BGSFormStreamer::ReadForm);
				static REL::Relocation<func_t> func{ REL::RelocationID(112295, 2197846) };  // VR: checked
				return func(this, a_form);
			}

			// members
			std::uint8_t buffer[0x20];  // 00 - the record's bytes: the buffer, its size, at 10 the place in it, at 18 the version
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			std::uint64_t      unk20;         // 20
			BSTArray<TESFile*> files;         // 28 - the plugins that load before the one that is read, and it
			bool               missingFiles;  // 40
#else
			BSTArray<TESFile*> files;         // 20 - the plugins that load before the one that is read, and it
			BSTArray<TESFile*> smallFiles;    // 38
			bool               missingFiles;  // 50
#endif
		};
	}

	struct BSShaderData :
		public BSIntrusiveRefCounted  // 000
	{
	public:
		enum class LightingShaderEnum
		{
			kStandard,
			kWater,
			kEffect,
			kSky,
			kTallGrass
		};

		/**
		* Applies the material files of a_root's subtree to its geometry (the engine's material walk, with its flag
		* false).
		*/
		static void ApplyMaterials(NiAVObject* a_root)
		{
			using func_t = decltype(&BSShaderData::ApplyMaterials);
			static REL::Relocation<func_t> func{ REL::VariantID(294889, 2316350, 0x27983F0) };  // VR: tested
			return func(a_root);
		}

		/**
		 * Constructs the defaults in place; returns this.
		 */
		BSShaderData* ctor()
		{
			using func_t = decltype(&BSShaderData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(60728, 2316334) };  // VR: tested
			return func(this);
		}

		// Destroys the members in place (the texture set, the strings); the memory stays the caller's.
		void dtor()
		{
			using func_t = decltype(&BSShaderData::dtor);
			static REL::Relocation<func_t> func{ REL::RelocationID(287580, 2203699) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives a_geometry's shader property a material made from this data, as F4SE's material swap does (a_swap false), and the geometry
		 * an alpha property if the data needs one. A swap keeps the property's decal flags, and data that is no decal doesn't blend then.
		 * Nothing for a property without a name.
		 */
		void ApplyMaterialData(BSGeometry* a_geometry, bool a_swap)
		{
			using func_t = decltype(&BSShaderData::ApplyMaterialData);
			static REL::Relocation<func_t> func{ REL::RelocationID(108626, 2316352) };  // VR: checked
			return func(this, a_geometry, a_swap);
		}

		/**
		 * Reads the material file that is the name of a geometry's shader property, and applies it.
		 */
		static void LoadAndApplyMaterialData(BSGeometry* a_geometry)
		{
			using func_t = decltype(&BSShaderData::LoadAndApplyMaterialData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1172558, 2316351) };  // VR: checked
			return func(a_geometry);
		}

		/**
		 * Gives a geometry a shader property made from this data.
		 */
		void AddShaderProperty(NiAVObject* a_object, bool a_loadTextures)
		{
			using func_t = decltype(&BSShaderData::AddShaderProperty);
			static REL::Relocation<func_t> func{ REL::RelocationID(631265, 2316336) };  // VR: checked
			return func(this, a_object, a_loadTextures);
		}

		/**
		 * Gives a lighting property a material of the kind its flags ask for, with this data's values. It leaves the textures alone.
		 */
		void SetupDataLightingShader(BSLightingShaderProperty* a_property)
		{
			using func_t = decltype(&BSShaderData::SetupDataLightingShader);
			static REL::Relocation<func_t> func{ REL::RelocationID(559354, 2316342) };  // VR: tested
			return func(this, a_property);
		}

		/**
		 * Writes this data into an effect property.
		 */
		void SetupEffectShaderProperty(BSEffectShaderProperty* a_property)
		{
			using func_t = decltype(&BSShaderData::SetupEffectShaderProperty);
			static REL::Relocation<func_t> func{ REL::RelocationID(583873, 2316343) };  // VR: checked
			return func(this, a_property);
		}

		/**
		 * Writes the shader flags of this data into a property.
		 */
		void SetupShaderFlags(BSShaderProperty* a_property, NiAVObject* a_object, bool a_updateVertexColors, bool a_keepDecal)
		{
			using func_t = decltype(&BSShaderData::SetupShaderFlags);
			static REL::Relocation<func_t> func{ REL::RelocationID(1253344, 2316339) };  // VR: tested
			return func(this, a_property, a_object, a_updateVertexColors, a_keepDecal);
		}

		/**
		 * Copies every value of a_source.
		 */
		void CopyTemplateData(const BSShaderData& a_source)
		{
			using func_t = decltype(&BSShaderData::CopyTemplateData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1570304, 2316354) };  // VR: tested
			return func(this, a_source);
		}

		/**
		 * Reads a material file in its JSON form.
		 */
		[[nodiscard]] bool LoadFromJSONStream(const char* a_text, BSShaderManager::ShaderEnum a_shader)
		{
			using func_t = decltype(&BSShaderData::LoadFromJSONStream);
			static REL::Relocation<func_t> func{ REL::RelocationID(656029, 2316348) };  // VR: tested
			return func(this, a_text, a_shader);
		}

		/**
		 * Reads the older binary form of a material.
		 */
		void LoadBinary(BSStreamer::ScrapStreamer& a_stream, BSShaderManager::ShaderEnum a_shader)
		{
			using func_t = decltype(&BSShaderData::LoadBinary);
			static REL::Relocation<func_t> func{ REL::RelocationID(621998, 2316346) };  // VR: checked
			return func(this, a_stream, a_shader);
		}

		// members
		REX::EnumSet<LightingShaderEnum, std::int32_t>             lightingShader;                                 // 004
		bool                                                       specularEnabled;                                // 008
		NiColor                                                    specularColor;                                  // 00C
		float                                                      specularMult;                                   // 018
		NiColor                                                    emittanceColor;                                 // 01C
		float                                                      emittanceColorScale;                            // 028
		float                                                      lightingInfluence;                              // 02C
		std::int8_t                                                envmapMinLOD;                                   // 030
		float                                                      smoothness;                                     // 034
		float                                                      fresnelPower_ShaderDataEntry;                   // 038
		float                                                      wetnessControl_SpecScale_ShaderDataEntry;       // 03C
		float                                                      wetnessControl_SpecPowerScale_ShaderDataEntry;  // 040
		float                                                      wetnessControl_SpecMin_ShaderDataEntry;         // 044
		float                                                      wetnessControl_EnvMapScale_ShaderDataEntry;     // 048
		float                                                      wetnessControl_FresnelPower_ShaderDataEntry;    // 04C
		float                                                      wetnessControl_Metalness_ShaderDataEntry;       // 050
		bool                                                       betnessControl_ScreenSpaceReflections;          // 054
		BSFixedString                                              rootMaterialPath;                               // 058
		float                                                      alpha;                                          // 060
		float                                                      emittanceMult;                                  // 064
		float                                                      lookupScale;                                    // 068
		bool                                                       emitEnabled;                                    // 06C
		BSFixedString                                              materialPath;                                   // 070
		bool                                                       alphaBlend;                                     // 078
		REX::EnumSet<NiAlphaProperty::AlphaFunction, std::int32_t> alphaSrcBlendMode;                              // 07C
		REX::EnumSet<NiAlphaProperty::AlphaFunction, std::int32_t> alphaDestBlendMode;                             // 080
		bool                                                       alphaTest;                                      // 084
		REX::EnumSet<NiAlphaProperty::TestFunction, std::int32_t>  alphaTestFunction;                              // 088
		std::int8_t                                                alphaTestRef;                                   // 08C
		bool                                                       enableEditorAlphaRef;                           // 08D
		bool                                                       vertexColors;                                   // 08E
		bool                                                       vertexAlpha;                                    // 08F
		bool                                                       modelSpaceNormals;                              // 090
		bool                                                       decal;                                          // 091
		bool                                                       externalEmittance;                              // 092
		bool                                                       hideSecret;                                     // 093
		bool                                                       noFade;                                         // 094
		bool                                                       dismemberment;                                  // 095
		bool                                                       facegen;                                        // 096
		bool                                                       skinTint;                                       // 097
		bool                                                       hair;                                           // 098
		bool                                                       twoSided;                                       // 099
		bool                                                       tree;                                           // 09A
		bool                                                       bloodEnabled;                                   // 09B
		bool                                                       uniqueAlphaProperty;                            // 09C
		bool                                                       effectLightingEnabled;                          // 09D
		bool                                                       castShadows;                                    // 09E
		bool                                                       receiveShadows;                                 // 09F
		bool                                                       dissolveFade;                                   // 0A0
		bool                                                       glowmap;                                        // 0A1
		bool                                                       assumeShadowmask;                               // 0A2
		bool                                                       screenSpaceReflections;                         // 0A3
		bool                                                       nonOccluder;                                    // 0A4
		bool                                                       skewSpecularAlpha;                              // 0A5
		bool                                                       tessellate;                                     // 0A6
		bool                                                       backLighting;                                   // 0A7
		bool                                                       subSurfaceLighting;                             // 0A8
		bool                                                       rimLighting;                                    // 0A9
		float                                                      subSurfaceRolloff;                              // 0AC
		float                                                      rimPower;                                       // 0B0
		float                                                      backLightPower;                                 // 0B4
		bool                                                       anisoLighting;                                  // 0B8
		bool                                                       zBufferWrite;                                   // 0B8
		bool                                                       zBufferTest;                                    // 0BA
		bool                                                       refraction;                                     // 0BB
		float                                                      refractionPower;                                // 0BC
		bool                                                       refractionFalloff;                              // 0C0
		BSTArray<BSLightingShaderPropertyFloatController*>         lightingFloatControllers;                       // 0C8
		BSTArray<BSLightingShaderPropertyUShortController*>        lightingUShortControllers;                      // 0E0
		BSTArray<BSLightingShaderPropertyColorController*>         lightingColorControllers;                       // 0F8
		BSTArray<BSEffectShaderPropertyFloatController*>           effectFloatControllers;                         // 110
		BSTArray<BSEffectShaderPropertyColorController*>           effectColorControllers;                         // 128
		BSNiAlphaPropertyTestRefController*                        alphaRefTestController;                         // 140
		bool                                                       parallax;                                       // 148
		bool                                                       parallaxOcclusion;                              // 149
		bool                                                       multiLayerParallax;                             // 14A
		float                                                      parallaxOcclusionHeightScale;                   // 14C
		float                                                      parallaxOcclusionMaxPasses;                     // 150
		float                                                      parallaxLayerThickness;                         // 154
		float                                                      parallaxRefractionScale;                        // 158
		float                                                      parallaxInnerLayerUScale;                       // 15C
		float                                                      parallaxInnerLayerVScale;                       // 160
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		// VR has none of these seven: environmentMapping is at 164 there, and the members from environmentMappingMaskScale
		// (168) on are 0x18 nearer
		float displacementTextureBias;            // 164
		float displacementTextureScale;           // 168
		float tessellationPNScale;                // 16C
		float tessellationFadeDistance;           // 170
		float tessellationBaseFactor;             // 174
		bool  tessellationNeedsDominantUVs;       // 178
		bool  tessellationNeedsCrackFreeNormals;  // 179
#endif
		bool                                                       environmentMapping;            // 17A
		bool                                                       environmentMappingEye;         // 17B
		bool                                                       environmentMappingWindow;      // 17C
		float                                                      environmentMappingMaskScale;   // 180
		std::int32_t                                               skyTYpe;                       // 184
		bool                                                       reflectionsEnabled;            // 188
		bool                                                       silhouetteReflectionsEnabled;  // 189
		bool                                                       refractionsEnabled;            // 18A
		bool                                                       depthEnabled;                  // 18B
		bool                                                       vertexUVEnabled;               // 18C
		bool                                                       vertexAlphaDepthEnabled;       // 18D
		bool                                                       foggingEnabled;                // 18E
		bool                                                       falloffEnabled;                // 18F
		bool                                                       rgbFalloffEnabled;             // 190
		NiColorA                                                   falloffData;                   // 194
		bool                                                       softEnabled;                   // 1A4
		float                                                      softDepth;                     // 1A8
		NiPoint2                                                   uvOffset;                      // 1AC
		NiPoint2                                                   uvScale;                       // 1B4
		bool                                                       grayscaleToPaletteColor;       // 1BC
		bool                                                       grayscaleToPaletteAlpha;       // 1BD
		NiColor                                                    hairTintColor;                 // 1C0
		NiPointer<BSShaderTextureSet>                              textureSet;                    // 1D0
		REX::EnumSet<BSGraphics::TextureAddressMode, std::int32_t> clampMode;                     // 1D8
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSShaderData) == 0x1C8);
#else
	static_assert(sizeof(BSShaderData) == 0x1E0);
#endif

	namespace BSMaterialDB
	{
		/**
		 * Loads the material file at a_path (a .bgsm / .bgem under Materials\) through the material database and
		 * copies its data into a_data. Returns 0 when it loaded, the database's error otherwise.
		 */
		inline std::uint32_t Demand(const char* a_path, BSShaderData& a_data, bool a_forceReload)
		{
			using func_t = decltype(&BSMaterialDB::Demand);
			static REL::Relocation<func_t> func{ REL::RelocationID(1007580, 2274963) };  // VR: tested
			return func(a_path, a_data, a_forceReload);
		}

		/**
		 * What the resource database does for material files.
		 */
		struct DBTraits
		{
		public:
			struct ArgsType;

			/**
			 * Reads a material from its file, the JSON form or the binary one. a_data is left as it is when the file is
			 * empty.
			 */
			static void Create(BSTSmartPointer<BSResource::Stream>& a_stream, const char* a_path, const ArgsType& a_args, BSShaderData*& a_data)
			{
				using func_t = decltype(&DBTraits::Create);
				static REL::Relocation<func_t> func{ REL::VariantID(931226, 2274954, 0x1D1C7E0) };  // VR: checked
				return func(a_stream, a_path, a_args, a_data);
			}
		};
	}

	class __declspec(novtable) BGSTextureSet :
		public TESBoundObject,  // 000
		public BSTextureSet     // 068
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSTextureSet };
		static constexpr auto VTABLE{ VTABLE::BGSTextureSet };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kTXST };

		F4_HEAP_REDEFINE_NEW(BGSTextureSet);

		// A new shader texture set with this set's texture paths, the caller's to release.
		[[nodiscard]] BSShaderTextureSet* CreateShaderTextureSet()
		{
			using func_t = decltype(&BGSTextureSet::CreateShaderTextureSet);
			static REL::Relocation<func_t> func{ REL::RelocationID(650360, 2203689) };  // VR: tested
			return func(this);
		}

		// members
		BSFixedString  materialName;       // 078
		TESTexture     textures[8];        // 080
		DecalData*     decalData;          // 100
		std::uint16_t  flags;              // 108
		BSResource::ID textureFileIDs[8];  // 10C
		BSShaderData   materialData;       // 170
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BGSTextureSet) == 0x338);
#else
	static_assert(sizeof(BGSTextureSet) == 0x350);
#endif
}
