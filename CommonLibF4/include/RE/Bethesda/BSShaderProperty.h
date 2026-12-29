#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFadeNode.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSSmallBlockAllocatorUtil.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiAlphaProperty.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPlane.h"
#include "RE/NetImmerse/NiShadeProperty.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class NiCloningProcess;

	namespace BSGraphics
	{
		enum class TextureAddressMode;
	}

	class BSGeometry;
	class BSParticleShaderCubeEmitter;
	class BSTextureSet;
	struct BSShaderData;
	class BSEffectShaderData;
	class BSLight;
	class BSShader;
	class NiAlphaProperty;
	class NiAVObject;
	class NiNode;
	class BSRenderPass;
	class BSShaderAccumulator;
	class BSShaderMaterial;
	class NiTexture;

	struct __declspec(novtable) BSShaderProperty :
		public NiShadeProperty  // 00
	{
	private:
		static constexpr auto BIT64 = static_cast<std::uint64_t>(1);

	public:
		static constexpr auto RTTI{ RTTI::BSShaderProperty };
		static constexpr auto VTABLE{ VTABLE::BSShaderProperty };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSShaderProperty };

		enum class TextureTypeEnum
		{
			kBase = 0,
			kNormal,
			kGlow,
			kHeight,
			kEnv,
			kWrinkles,
			kMultilayer,
			kBacklightMask,
			kSmoothSpec = kBacklightMask,

			kTotal,
		};

		enum class EShaderPropertyFlag : std::uint64_t
		{
			kSpecular = BIT64 << 0,
			kSkinned = BIT64 << 1,
			kTempRefraction = BIT64 << 2,
			kVertexAlpha = BIT64 << 3,
			kGrayscaleToPaletteColor = BIT64 << 4,
			kGrayscaleToPaletteAlpha = BIT64 << 5,
			kFalloff = BIT64 << 6,
			kEnvMap = BIT64 << 7,
			kRGBFalloff = BIT64 << 8,
			kCastShadows = BIT64 << 9,
			kFace = BIT64 << 10,
			kUIMaskRects = BIT64 << 11,
			kModelSpaceNormals = BIT64 << 12,
			kRefractionClamp = BIT64 << 13,
			kMultiTextureLandscape = BIT64 << 14,
			kRefraction = BIT64 << 15,
			kRefractionFalloff = BIT64 << 16,
			kEyeReflect = BIT64 << 17,
			kHairTint = BIT64 << 18,
			kScreendoorAlphaFade = BIT64 << 19,
			kLocalMapClear = BIT64 << 20,
			kFaceGenRGBTint = BIT64 << 21,
			kOwnEmit = BIT64 << 22,
			kProjectedUV = BIT64 << 23,
			kMultipleTextures = BIT64 << 24,
			kTesselate = BIT64 << 25,
			kDecal = BIT64 << 26,
			kDynamicDecal = BIT64 << 27,
			kCharacterLight = BIT64 << 28,
			kExternalEmittance = BIT64 << 29,
			kSoftEffect = BIT64 << 30,
			kZBufferTest = BIT64 << 31,
			kZBufferWrite = BIT64 << 32,
			kLODLandscape = BIT64 << 33,
			kLODObjects = BIT64 << 34,
			kNoFade = BIT64 << 35,
			kTwoSided = BIT64 << 36,
			kVertexColors = BIT64 << 37,
			kGlowMap = BIT64 << 38,
			kTransformChanged = BIT64 << 39,
			kDismembermentMeatCuff = BIT64 << 40,
			kTint = BIT64 << 41,
			kVertexLighting = BIT64 << 42,
			kUniformScale = BIT64 << 43,
			kFitSlope = BIT64 << 44,
			kBillboard = BIT64 << 45,
			kLODLandBlend = BIT64 << 46,
			kDismemberment = BIT64 << 47,
			kWireframe = BIT64 << 48,
			kWeaponBlood = BIT64 << 49,
			kHideOnLocalMap = BIT64 << 50,
			kPremultAlpha = BIT64 << 51,
			kVATSTarget = BIT64 << 52,
			kAnisotropicLighting = BIT64 << 53,
			kSkewSpecularAlpha = BIT64 << 54,
			kMenuScreen = BIT64 << 55,
			kMultiLayerParallax = BIT64 << 56,
			kAlphaTest = BIT64 << 57,
			kInvertedFadePattern = BIT64 << 58,
			kVATSTargetDrawAll = BIT64 << 59,
			kPipboyScreen = BIT64 << 60,
			kTreeAnim = BIT64 << 61,
			kEffectLighting = BIT64 << 62,
			kRefractionWritesDepth = BIT64 << 63
		};

		class ForEachVisitor;

		class RenderPassArray
		{
		public:
			constexpr RenderPassArray() noexcept {}  // NOLINT(modernize-use-equals-default)

			/**
			 * Makes a render pass for a_geometry with up to four lights and puts it in the list. For the code that
			 * builds the render passes (GetRenderPasses); not for other threads.
			 */
#ifdef ENABLE_FALLOUT_VR
			// CHANGED: VR's arguments in VR builds. a_group is VR's pass group (+0x4C, a small constant per kind of pass);
			// flat has none and the cross build drops it there.
			BSRenderPass* Add(BSShader* a_shader, BSShaderProperty* a_property, std::uint32_t a_technique, std::uint8_t a_group, BSGeometry* a_geometry, std::uint8_t a_numLights, BSLight* a_light0, BSLight* a_light1, BSLight* a_light2, BSLight* a_light3)
			{
				if FALLOUT_REL_CONSTEXPR (!REL::Module::IsVR()) {
					using flat_t = BSRenderPass* (*)(RenderPassArray*, BSShader*, BSShaderProperty*, BSGeometry*, std::uint32_t, std::uint8_t, BSLight*, BSLight*, BSLight*, BSLight*);
					static REL::Relocation<flat_t> flat{ REL::RelocationID(563779, 2316273) };  // VR: broken (flat's arguments: VR builds call 0x278E4F0 above)
					return flat(this, a_shader, a_property, a_geometry, a_technique, a_numLights, a_light0, a_light1, a_light2, a_light3);
				}
				using func_t = BSRenderPass* (*)(RenderPassArray*, BSShader*, BSShaderProperty*, std::uint32_t, std::uint8_t, BSGeometry*, std::uint8_t, BSLight*, BSLight*, BSLight*, BSLight*);
				static REL::Relocation<func_t> func{ REL::VariantID(563779, 2316273, 0x278E4F0) };  // VR: tested
				return func(this, a_shader, a_property, a_technique, a_group, a_geometry, a_numLights, a_light0, a_light1, a_light2, a_light3);
			}
#else
			BSRenderPass* Add(BSShader* a_shader, BSShaderProperty* a_property, BSGeometry* a_geometry, std::uint32_t a_technique, std::uint8_t a_numLights, BSLight* a_light0, BSLight* a_light1, BSLight* a_light2, BSLight* a_light3)
			{
				using func_t = decltype(&RenderPassArray::Add);
				static REL::Relocation<func_t> func{ REL::RelocationID(563779, 2316273) };  // VR: broken (flat's arguments: VR builds call 0x278E4F0 above)
				return func(this, a_shader, a_property, a_geometry, a_technique, a_numLights, a_light0, a_light1, a_light2, a_light3);
			}
#endif

			/**
			 * Gives a_pass a new shader, property, geometry and technique and returns it; a null a_pass is a new pass with
			 * no lights, as Add makes. Like Add, for the code that builds the passes.
			 */
#ifdef ENABLE_FALLOUT_VR
			// CHANGED: VR's arguments in VR builds (the property before the shader, a_group as Add's).
			BSRenderPass* Replace(BSRenderPass* a_pass, BSShaderProperty* a_property, BSShader* a_shader, std::uint32_t a_technique, std::uint8_t a_group, BSGeometry* a_geometry)
			{
				if FALLOUT_REL_CONSTEXPR (!REL::Module::IsVR()) {
					using flat_t = BSRenderPass* (*)(RenderPassArray*, BSRenderPass*, BSShader*, BSShaderProperty*, BSGeometry*, std::uint32_t);
					static REL::Relocation<flat_t> flat{ REL::RelocationID(111126, 2316274) };  // VR: broken (flat's arguments: VR builds call 0x278E610 above)
					return flat(this, a_pass, a_shader, a_property, a_geometry, a_technique);
				}
				using func_t = BSRenderPass* (*)(RenderPassArray*, BSRenderPass*, BSShaderProperty*, BSShader*, std::uint32_t, std::uint8_t, BSGeometry*);
				static REL::Relocation<func_t> func{ REL::VariantID(111126, 2316274, 0x278E610) };  // VR: tested
				return func(this, a_pass, a_property, a_shader, a_technique, a_group, a_geometry);
			}
#else
			BSRenderPass* Replace(BSRenderPass* a_pass, BSShader* a_shader, BSShaderProperty* a_property, BSGeometry* a_geometry, std::uint32_t a_technique)
			{
				using func_t = decltype(&RenderPassArray::Replace);
				static REL::Relocation<func_t> func{ REL::RelocationID(111126, 2316274) };  // VR: broken (flat's arguments: VR builds call 0x278E610 above)
				return func(this, a_pass, a_shader, a_property, a_geometry, a_technique);
			}
#endif

			/**
			 * Frees every pass of the list and empties it. For the code that builds the render passes.
			 */
			void Clear()
			{
				using func_t = decltype(&RenderPassArray::Clear);
				static REL::Relocation<func_t> func{ REL::RelocationID(1016072, 2316270) };  // VR: tested
				return func(this);
			}

			/**
			 * Frees the passes after a_pass and ends the list at it; with a_pass null, Clear. For the code that builds
			 * the render passes.
			 */
			void ClearAfter(BSRenderPass* a_pass)
			{
				using func_t = decltype(&RenderPassArray::ClearAfter);
				static REL::Relocation<func_t> func{ REL::VariantID(922785, 2316271, 0x278E450) };  // VR: tested
				return func(this, a_pass);
			}

			/**
			 * Puts a_pass at the head of the list: the old head goes after it (a_pass's own next with it). For the code
			 * that builds the render passes.
			 */
			void AddHead(BSRenderPass* a_pass)
			{
				using func_t = decltype(&RenderPassArray::AddHead);
				static REL::Relocation<func_t> func{ REL::VariantID(829660, 2316272, 0x278E4C0) };  // VR: tested
				return func(this, a_pass);
			}

			/**
			 * Takes the head pass off the list, puts it at the head of a_other and returns it; a_other's old head goes
			 * after it. The list must not be empty.
			 */
			BSRenderPass* MoveHeadToOtherArray(RenderPassArray* a_other)
			{
				using func_t = decltype(&RenderPassArray::MoveHeadToOtherArray);
				static REL::Relocation<func_t> func{ REL::VariantID(456352, 2316275, 0x278E6B0) };  // VR: tested
				return func(this, a_other);
			}

			// members
			BSRenderPass* passList{ nullptr };  // 0
		};
		static_assert(sizeof(RenderPassArray) == 0x8);

		// add
		RenderPassArray* GetRenderPasses(BSGeometry* a_geom, std::uint32_t a_renderMode, BSShaderAccumulator* a_accumulator)  // 2B
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::GetRenderPasses)>(0x2B, 0x2D, this, a_geom, a_renderMode, a_accumulator);
		}

		RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry* a_geom, std::uint32_t a_renderMode, BSShaderAccumulator* a_accumulator)  // 2C
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::GetRenderPasses_ShadowMapOrMask)>(0x2C, 0x2E, this, a_geom, a_renderMode, a_accumulator);
		}

		RenderPassArray* GetRenderPasses_LocalMap(BSGeometry* a_geom, std::uint32_t a_renderMode, BSShaderAccumulator* a_accumulator)  // 2D
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::GetRenderPasses_LocalMap)>(0x2D, 0x2F, this, a_geom, a_renderMode, a_accumulator);
		}

		BSRenderPass* CreateVatsMaskRenderPass(BSGeometry* a_geom)  // 2E
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::CreateVatsMaskRenderPass)>(0x2E, 0x30, this, a_geom);
		}

		std::uint16_t GetNumberofPasses(BSGeometry* a_geom)  // 2F
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::GetNumberofPasses)>(0x2F, 0x31, this, a_geom);
		}

		BSRenderPass* GetRenderDepthPass(BSGeometry* a_geom)  // 30
		{
			if (REL::Module::IsVR()) {
				return nullptr;
			}
			return REL::RelocateVirtual<decltype(&BSShaderProperty::GetRenderDepthPass)>(0x30, 0x30, this, a_geom);
		}

		bool CanMerge(const BSShaderProperty* a_prop)  // 31
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::CanMerge)>(0x31, 0x32, this, a_prop);
		}

		void SetMaterialAlpha(float a_alpha)  // 32
		{
			REL::RelocateVirtual<decltype(&BSShaderProperty::SetMaterialAlpha)>(0x32, 0x33, this, a_alpha);
		}

		float QMaterialAlpha() const  // 33
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::QMaterialAlpha)>(0x33, 0x34, this);
		}

		const BSFixedString& GetRootName() const  // 34
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::GetRootName)>(0x34, 0x35, this);
		}

		std::int32_t ForEachTexture(ForEachVisitor& a_visitor)  // 35
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::ForEachTexture)>(0x35, 0x36, this, a_visitor);
		}

		std::int32_t QShader() const  // 36
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::QShader)>(0x36, 0x37, this);
		}

		void ClearUnusedMaterialValues()  // 37
		{
			REL::RelocateVirtual<decltype(&BSShaderProperty::ClearUnusedMaterialValues)>(0x37, 0x38, this);
		}

		BSShaderProperty* ClarifyShader(BSGeometry* a_geom, bool a_arg2, bool a_arg3)  // 38
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::ClarifyShader)>(0x38, 0x39, this, a_geom, a_arg2, a_arg3);
		}

		NiTexture* GetBaseTexture() const  // 39
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::GetBaseTexture)>(0x39, 0x3A, this);
		}

		RenderPassArray* GetWaterFogPassList(BSGeometry* a_geom)  // 3A
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::GetWaterFogPassList)>(0x3A, 0x3B, this, a_geom);
		}

		bool AcceptsEffectData() const  // 3B
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::AcceptsEffectData)>(0x3B, 0x3C, this);
		}

		void PrecacheTextures()  // 3C
		{
			REL::RelocateVirtual<decltype(&BSShaderProperty::PrecacheTextures)>(0x3C, 0x3D, this);
		}

		std::uint32_t DetermineUtilityShaderDecl() const  // 3D
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::DetermineUtilityShaderDecl)>(0x3D, 0x3E, this);
		}

		std::uint32_t GetMaterialType() const  // 3E
		{
			return REL::RelocateVirtual<decltype(&BSShaderProperty::GetMaterialType)>(0x3E, 0x3F, this);
		}

		void DoClearRenderPasses()  // 3F
		{
			REL::RelocateVirtual<decltype(&BSShaderProperty::DoClearRenderPasses)>(0x3F, 0x40, this);
		}

		void SetMaterial(BSShaderMaterial* a_material, bool a_unique)
		{
			using func_t = decltype(&BSShaderProperty::SetMaterial);
			static REL::Relocation<func_t> func{ REL::RelocationID(706318, 2316285) };  // VR: tested
			return func(this, a_material, a_unique);
		}

		/**
		 * Sets or clears one flag, given by its bit (kZBufferTest is bit 31). When the flag changes it sets
		 * lastRenderPassState to 0x7FFFFFFF.
		 */
		void SetFlag(std::uint32_t a_bit, bool a_set)
		{
			using func_t = decltype(&BSShaderProperty::SetFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(1251793, 2316281) };  // VR: tested
			return func(this, a_bit, a_set);
		}

		/**
		 * SetFlag(a_bit, a_set) on the shader property of a_object and of each geometry under it. With a_lightingOnly
		 * only BSLightingShaderProperty is changed; a property that has flag bit a_skipBit (64: none) is left alone.
		 * True when it reached a property.
		 */
		static bool SetFlagRecurse(NiAVObject* a_object, std::uint32_t a_bit, bool a_set, bool a_lightingOnly, std::uint32_t a_skipBit)
		{
			using func_t = decltype(&BSShaderProperty::SetFlagRecurse);
			static REL::Relocation<func_t> func{ REL::RelocationID(239621, 2316289) };  // VR: tested
			return func(a_object, a_bit, a_set, a_lightingOnly, a_skipBit);
		}

		/**
		 * Frees the render passes of renderPassList and debugRenderPassList under clearRenderPassesLock.
		 */
		void ClearRenderPasses()
		{
			using func_t = decltype(&BSShaderProperty::ClearRenderPasses);
			static REL::Relocation<func_t> func{ REL::RelocationID(1065016, 2316284) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets alpha; when it crosses 1 (to or from opaque) lastRenderPassState becomes 0x7FFFFFFF, so the passes are
		 * made again.
		 */
		void SetAlpha(float a_alpha)
		{
			using func_t = decltype(&BSShaderProperty::SetAlpha);
			static REL::Relocation<func_t> func{ REL::VariantID(280821, 2316282, 0x278EDF0) };  // VR: tested
			return func(this, a_alpha);
		}

		/**
		 * Puts a_material in material with a reference of its own, releasing the old one through the material
		 * manager, without registering it as SetMaterial does: for a material that is registered already.
		 */
		void SetPreRegisteredMaterial(BSShaderMaterial* a_material)
		{
			using func_t = decltype(&BSShaderProperty::SetPreRegisteredMaterial);
			static REL::Relocation<func_t> func{ REL::VariantID(1224336, 2316286, 0x278EFE0) };  // VR: tested
			return func(this, a_material);
		}

		/**
		 * Makes the silhouette render pass for a_geometry at the head of debugRenderPassList on first use (it reuses it
		 * after) and returns debugRenderPassList: the pass is its passList. For the render thread.
		 */
		// RETYPED: was BSRenderPass*; the game's body returns debugRenderPassList's address (lea rax, [this+0x40]).
		[[nodiscard]] RenderPassArray* GetSilhouetteRenderPass(BSGeometry* a_geometry)
		{
			using func_t = decltype(&BSShaderProperty::GetSilhouetteRenderPass);
			static REL::Relocation<func_t> func{ REL::VariantID(1265447, 2316279, 0x278EC80) };  // VR: tested
			return func(this, a_geometry);
		}

		/**
		 * Walks a_object and the nodes under it and changes nothing: the retail body returns at each geometry, the
		 * motion blur flip it is named for is compiled out on every runtime.
		 */
		static void ToggleMotionBlurRecurse(NiAVObject* a_object)
		{
			using func_t = decltype(&BSShaderProperty::ToggleMotionBlurRecurse);
			static REL::Relocation<func_t> func{ REL::RelocationID(253414, 2316287) };  // VR: tested
			return func(a_object);
		}

		/**
		 * As ToggleMotionBlurRecurse: walks a_object and the nodes under it and changes nothing (a geometry ends the
		 * walk; the flag a_set is for is compiled out on every runtime).
		 */
		static void SetMotionBlurRecurse(NiAVObject* a_object, bool a_set)
		{
			using func_t = decltype(&BSShaderProperty::SetMotionBlurRecurse);
			static REL::Relocation<func_t> func{ REL::RelocationID(1037472, 2316288) };  // VR: verified
			return func(a_object, a_set);
		}

		/**
		 * A fade by distance: false and a_fade 0 when a_distance is beyond a_end; else true, with a_fade 1 up to a_start
		 * and (a_distance - a_end) / (a_start - a_end), kept in [0, 1], between them.
		 */
		static bool ProcessFadingLODFeature(float a_distance, float a_start, float a_end, float& a_fade)
		{
			using func_t = bool (*)(float, float, float, float&);
			static REL::Relocation<func_t> func{ REL::VariantID(1542169, 2316290, 0x278F340, 4505317) };  // VR: tested
			return func(a_distance, a_start, a_end, a_fade);
		}

		/**
		 * As the four-argument form for a_distance against a_start and a_end, a_fade left alone beyond a_end. a_crossed
		 * is set to 0x7FFFFFFF when a_lastDistance is on the other side of a_end, else left alone.
		 */
		static bool ProcessFadingLODFeature(float a_distance, float a_lastDistance, float a_start, float a_end, float& a_fade, std::int32_t& a_crossed)
		{
			using func_t = bool (*)(float, float, float, float, float&, std::int32_t&);
			static REL::Relocation<func_t> func{ REL::VariantID(1009923, 2316291, 0x278F3A0, 4505318) };  // VR: tested
			return func(a_distance, a_lastDistance, a_start, a_end, a_fade, a_crossed);
		}

		/**
		 * Copies this property's members to its clone, as CreateClone does.
		 */
		void CopyMembers(BSShaderProperty* a_target, NiCloningProcess& a_cloning)
		{
			using func_t = decltype(&BSShaderProperty::CopyMembers);
			static REL::Relocation<func_t> func{ REL::RelocationID(791618, 2316259) };  // VR: tested
			return func(this, a_target, a_cloning);
		}

		// members
		float                                            alpha;                  // 28
		std::int32_t                                     lastRenderPassState;    // 2C
		REX::EnumSet<EShaderPropertyFlag, std::uint64_t> flags;                  // 30
		RenderPassArray                                  renderPassList;         // 38
		RenderPassArray                                  debugRenderPassList;    // 40
		BSFadeNode*                                      fadeNode;               // 48
		BSEffectShaderData*                              effectData;             // 50
		BSShaderMaterial*                                material;               // 58
		std::uint32_t                                    lastAccumTime;          // 60
		float                                            lodFade;                // 64
		BSNonReentrantSpinLock                           clearRenderPassesLock;  // 68
	};
	static_assert(sizeof(BSShaderProperty) == 0x70);

	class __declspec(novtable) BSLightingShaderProperty :
		public BSShaderProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLightingShaderProperty };
		static constexpr auto VTABLE{ VTABLE::BSLightingShaderProperty };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSLightingShaderProperty };

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		/**
		 * The depth map passes of one user of the property. The one used longest ago makes room for a new one.
		 */
		struct DepthMapRenderPasses
		{
			void*           unk00;          // 00 - whose passes these are: what they are looked up by
			std::uint32_t   lastUsedFrame;  // 08
			RenderPassArray passListA[2];   // 10
		};
		static_assert(sizeof(DepthMapRenderPasses) == 0x20);

#endif
		/**
		 * Makes a lighting property as the game does: keep it in a NiPointer.
		 */
		[[nodiscard]] static BSLightingShaderProperty* Create()
		{
			auto* property = static_cast<BSLightingShaderProperty*>(aligned_alloc(0x10, REL::Module::IsVR() ? 0x1D0 : 0xE8));
			return property ? property->ctor() : nullptr;
		}

		/**
		 * Sets the flags that depend on a_geometry's vertex layout (it reads GetVertexDesc and calls SetFlag), as the
		 * game does after it gives the property a material. The material changes too where the flags need it: default
		 * textures for missing ones, and a scale of 1 for one that isn't above 0.
		 */
		void MakeValidForRendering(BSGeometry* a_geometry)
		{
			using func_t = decltype(&BSLightingShaderProperty::MakeValidForRendering);
			static REL::Relocation<func_t> func{ REL::RelocationID(226872, 2316421) };  // VR: verified
			return func(this, a_geometry);
		}

		/**
		 * The lighting property under a_node that lights it per pixel: its geometry children are looked at from the
		 * last one, then FindPerPixelLighting_Recurse goes further down. Null when there is none.
		 */
		[[nodiscard]] static BSLightingShaderProperty* FindPerPixelLighting(NiNode* a_node)
		{
			using func_t = decltype(&BSLightingShaderProperty::FindPerPixelLighting);
			static REL::Relocation<func_t> func{ REL::RelocationID(1287682, 2316426) };  // VR: tested
			return func(a_node);
		}

		/**
		 * FindPerPixelLighting's search through the node's children and the nodes under them.
		 */
		[[nodiscard]] static BSLightingShaderProperty* FindPerPixelLighting_Recurse(NiNode* a_node)
		{
			using func_t = decltype(&BSLightingShaderProperty::FindPerPixelLighting_Recurse);
			static REL::Relocation<func_t> func{ REL::RelocationID(1101284, 2316427) };  // VR: tested
			return func(a_node);
		}

	private:
		BSLightingShaderProperty* ctor()
		{
			using func_t = decltype(&BSLightingShaderProperty::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(174980, 2316416) };  // VR: tested
			return func(this);
		}

	public:
		/**
		 * Switches refraction with a strength on or off for the lighting shaders under a_root, as Stealth Boy effects do.
		 */
		static void SetRefractionRecurse(NiAVObject* a_root, bool a_enable, float a_power, bool a_unk4)
		{
			using func_t = decltype(&BSLightingShaderProperty::SetRefractionRecurse);
			static REL::Relocation<func_t> func{ REL::RelocationID(1353272, 2316429) };  // VR: tested
			return func(a_root, a_enable, a_power, a_unk4);
		}

		/**
		 * Sets the textures of one of a landscape material's layers, 0 to 3.
		 */
		void SetLandscapeTextureSet(std::uint32_t a_layer, BSTextureSet* a_textureSet, const BSShaderData& a_data)
		{
			using func_t = decltype(&BSLightingShaderProperty::SetLandscapeTextureSet);
			static REL::Relocation<func_t> func{ REL::RelocationID(969591, 2316424) };  // VR: tested
			return func(this, a_layer, a_textureSet, a_data);
		}

		/**
		 * Makes the passes of a shape that isn't drawn deferred: GetRenderPasses calls it.
		 */
		void GetRenderPasses_Forward(BSGeometry* a_geometry, std::uint32_t a_renderMode, BSShaderAccumulator* a_accumulator)
		{
			using func_t = decltype(&BSLightingShaderProperty::GetRenderPasses_Forward);
			static REL::Relocation<func_t> func{ REL::VariantID(2989, 2316433, 0x27A3F90) };  // VR: checked
			return func(this, a_geometry, a_renderMode, a_accumulator);
		}

		/**
		 * Has the material load the textures of the texture set it holds (BSLightingShaderMaterialBase::LoadTextureSet). a_path goes
		 * along unread: the engine gives null.
		 */
		void LoadTextureSet(const char* a_path)
		{
			using func_t = decltype(&BSLightingShaderProperty::LoadTextureSet);
			static REL::Relocation<func_t> func{ REL::RelocationID(410015, 2316425) };  // VR: checked
			return func(this, a_path);
		}

		/**
		 * Takes its own material again through SetMaterial, so that the material is hashed and shared. False when the
		 * material is already shared. 1.10.984 and 1.11.x have it inlined.
		 */
		[[nodiscard]] bool ApplyMaterial()
		{
			using func_t = decltype(&BSLightingShaderProperty::ApplyMaterial);
			static REL::Relocation<func_t> func{ REL::VariantID(515793, 0, 0x54DB0) };  // VR: checked
			return func(this);
		}

		// members
		NiColorA projectedUVParams;  // 70
		NiColorA projectedUVColor;   // 80
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		DepthMapRenderPasses depthMapRenderPasses[8];  // 90 - from here on every member is 0xE8 further on VR
#else
		BSShaderProperty::RenderPassArray depthMapRenderPassListA[3];  // 90
#endif
		BSRenderPass*                     depthRenderPass;          // A8
		BSShaderProperty::RenderPassArray forwardPassList;          // B0
		NiColor*                          emitColor;                // B8
		BSFixedString                     rootName;                 // C0
		float                             emitColorScale;           // C8
		float                             forcedDarkness;           // CC
		float                             specularLODFade;          // D0
		float                             envmapLODFade;            // D4
		std::uint32_t                     baseTechniqueID;          // D8
		std::uint32_t                     clearCommandBufferCount;  // DC
		std::uint16_t                     debugTintIndex;           // E0
		std::uint16_t                     stencilRef;               // E2 - other than 0: the deferred prepass draws the geometry with this stencil reference. CHANGED: was a std::uint32_t at E4, which is padding
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(BSLightingShaderProperty, stencilRef) == 0x1CA);
	static_assert(sizeof(BSLightingShaderProperty) == 0x1D0);
#else
	static_assert(offsetof(BSLightingShaderProperty, stencilRef) == 0xE2);
	static_assert(sizeof(BSLightingShaderProperty) == 0xE8);
#endif

	/**
	 * The property of effect shaders (BSEffectShaderMaterial): glows, fades, screens. Its own fields are not mapped.
	 */
	class __declspec(novtable) BSEffectShaderProperty :
		public BSShaderProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSEffectShaderProperty };
		static constexpr auto VTABLE{ VTABLE::BSEffectShaderProperty };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSEffectShaderProperty };

		/**
		 * Makes an effect property as the game does: the default effect material (shared), with kZBufferTest and
		 * kZBufferWrite set. Keep it in a NiPointer.
		 */
		[[nodiscard]] static BSEffectShaderProperty* Create()
		{
			auto* property = static_cast<BSEffectShaderProperty*>(aligned_alloc(0x10, sizeof(BSEffectShaderProperty)));
			return property ? property->ctor() : nullptr;
		}

		/**
		 * Gives every effect shader under a_object the base color a_color.
		 */
		static void SetBaseColorRecurse(NiAVObject* a_object, const NiColorA& a_color)
		{
			using func_t = decltype(&BSEffectShaderProperty::SetBaseColorRecurse);
			static REL::Relocation<func_t> func{ REL::VariantID(1258652, 2316391, 0x279F320) };  // VR: tested
			return func(a_object, a_color);
		}

		/**
		 * Gives every effect shader under a_object the base color alpha a_alpha.
		 */
		static void SetBaseColorAlphaRecurse(NiAVObject* a_object, float a_alpha)
		{
			using func_t = decltype(&BSEffectShaderProperty::SetBaseColorAlphaRecurse);
			static REL::Relocation<func_t> func{ REL::RelocationID(554030, 2316392) };  // VR: tested
			return func(a_object, a_alpha);
		}

		/**
		 * The shader technique the property draws a_geometry with, from its flags, material and a_alpha.
		 */
		[[nodiscard]] std::uint32_t DetermineTechniqueID(BSGeometry* a_geometry, NiAlphaProperty* a_alpha)
		{
			using func_t = decltype(&BSEffectShaderProperty::DetermineTechniqueID);
			static REL::Relocation<func_t> func{ REL::VariantID(1431082, 2316393, 0x279F360) };  // VR: tested
			return func(this, a_geometry, a_alpha);
		}

	private:
		BSEffectShaderProperty* ctor()
		{
			using func_t = decltype(&BSEffectShaderProperty::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(187126, 2316383) };  // VR: tested
			return func(this);
		}

	public:
		/**
		 * Whether effect geometry may take the light of the lights near it. Read as its passes are made.
		 */
		[[nodiscard]] static bool& GetLocalLightEnable()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(121466, 2677717, 0x391A858, 4784385) };  // VR: checked
			return *data;
		}

		// members
		BSParticleShaderCubeEmitter* envCubeEmitter;     // 70
		NiColor*                     externalEmitColor;  // 78
		std::uint64_t                unk80;              // 80 - iBaseTextureIndex to f4se; the constructor leaves it unset
	};
	static_assert(sizeof(BSEffectShaderProperty) == 0x88);

	/**
	 * The sky's shader property. Its own fields are not mapped; FO4VR has 8 more bytes at 80.
	 */
	class __declspec(novtable) BSSkyShaderProperty :
		public BSShaderProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSkyShaderProperty };
		static constexpr auto VTABLE{ VTABLE::BSSkyShaderProperty };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSSkyShaderProperty };

		// members (flat offsets; FO4VR's are 8 higher from 80 on)
		NiColorA blendColor;  // 70
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint64_t unk80VR;  // VR 80 - FO4VR only
#endif
		NiPointer<NiTexture> baseTexture;            // 80 - PostLinkObject loads texturePath into it (not for clouds); ForEachTexture walks 80, 88, 90
		NiPointer<NiTexture> secondTexture;          // 88
		NiPointer<NiTexture> thirdTexture;           // 90
		BSFixedString        texturePath;            // 98 - LoadBinary's string
		float                fadeValue;              // A0
		std::uint16_t        cloudLayer;             // A4 - for clouds, LoadBinary takes the next value of a global counter
		bool                 isFirstTextureSpecial;  // A6
		std::uint8_t         unkA7;                  // A7
		std::uint32_t        skyObjectType;          // A8 - LoadBinary's; 3 is clouds (the only value the code tests)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSSkyShaderProperty) == 0xB8);
	static_assert(offsetof(BSSkyShaderProperty, baseTexture) == 0x88);
	static_assert(offsetof(BSSkyShaderProperty, texturePath) == 0xA0);
	static_assert(offsetof(BSSkyShaderProperty, cloudLayer) == 0xAC);
	static_assert(offsetof(BSSkyShaderProperty, skyObjectType) == 0xB0);
#else
	static_assert(sizeof(BSSkyShaderProperty) == 0xB0);
	static_assert(offsetof(BSSkyShaderProperty, baseTexture) == 0x80);
	static_assert(offsetof(BSSkyShaderProperty, texturePath) == 0x98);
	static_assert(offsetof(BSSkyShaderProperty, cloudLayer) == 0xA4);
	static_assert(offsetof(BSSkyShaderProperty, skyObjectType) == 0xA8);
#endif

	/**
	 * A BSShaderProperty of the engine's.
	 */
	class __declspec(novtable) BSBloodSplatterShaderProperty :
		public BSShaderProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBloodSplatterShaderProperty };
		static constexpr auto VTABLE{ VTABLE::BSBloodSplatterShaderProperty };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSBloodSplatterShaderProperty };

		// members
		NiPointer<NiTexture> alphaTexture;      // 70
		NiPointer<NiTexture> colorTexture;      // 78
		NiPointer<NiTexture> lensFlareTexture;  // 80
		std::uint32_t        addressMode;       // 88
		float*               fadeAlpha;         // 90
	};
	static_assert(sizeof(BSBloodSplatterShaderProperty) == 0x98);

	/**
	 * A BSShaderProperty of the engine's.
	 */
	class __declspec(novtable) BSDistantTreeShaderProperty :
		public BSShaderProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDistantTreeShaderProperty };
		static constexpr auto VTABLE{ VTABLE::BSDistantTreeShaderProperty };

		// members
		std::uint32_t        type;        // 70 - 0x4B when made
		NiPointer<NiTexture> texture;     // 78
		BSRenderPass*        renderPass;  // 80
	};
	static_assert(sizeof(BSDistantTreeShaderProperty) == 0x88);

	/**
	 * A BSLightingShaderProperty of the engine's.
	 */
	class __declspec(novtable) BSGrassShaderProperty :
		public BSLightingShaderProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGrassShaderProperty };
		static constexpr auto VTABLE{ VTABLE::BSGrassShaderProperty };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSGrassShaderProperty };

		// members
		BSFixedString             textureFilename;       // E8, VR 1D0
		std::uint32_t             textureClampMode;      // F0, VR 1D8
		float                     wavePeriod;            // F4, VR 1DC
		float                     previousTimer;         // F8, VR 1E0
		BSRenderPass*             grassDepthRenderPass;  // 100, VR 1E8
		BSShaderPropertyLightData lightData;             // 108, VR 1F0
		RenderPassArray           depthRenderPassList;   // 130, VR 218
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSGrassShaderProperty) == 0x220);
#else
	static_assert(sizeof(BSGrassShaderProperty) == 0x138);
#endif

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSShaderProperty::ForEachVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShaderProperty__ForEachVisitor };
		static constexpr auto VTABLE{ VTABLE::BSShaderProperty__ForEachVisitor };

		// add
		virtual ~ForEachVisitor();                                            // 00
		virtual BSContainer::ForEachResult operator()(NiTexture* a_texture);  // 01
	};
	static_assert(sizeof(BSShaderProperty::ForEachVisitor) == 0x8);

	/**
	 * A BSShaderProperty of the engine's.
	 */
	class __declspec(novtable) BSWaterShaderProperty :
		public BSShaderProperty  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSWaterShaderProperty };
		static constexpr auto VTABLE{ VTABLE::BSWaterShaderProperty };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSWaterShaderProperty };

		// members
		std::uint32_t             waterFlags;                      // 70
		std::uint32_t             stencilMask;                     // 74
		NiPlane                   waterPlane;                      // 78
		BSRenderPass*             localMapRenderPassList;          // 88
		BSRenderPass*             rainOcclusionMapRenderPassList;  // 90
		BSShaderPropertyLightData lightData;                       // 98
	};
	static_assert(sizeof(BSWaterShaderProperty) == 0xC0);

	/**
	 * A shader effect on a geometry (an EFSH form's, a highlight): what BSShaderProperty::effectData points to. Counted by
	 * refCount. TESEffectShader::CreateEffectShaderData makes one from a form.
	 */
	class BSEffectShaderData
	{
	public:
		F4_HEAP_REDEFINE_NEW(BSEffectShaderData);

		using NodeFilter_t = bool(NiAVObject* a_object);

		// members
		volatile std::int32_t                                      refCount;                // 00
		NodeFilter_t*                                              nodeFilter;              // 08 - true leaves the node and what is under it alone; may be null
		NiPointer<NiTexture>                                       shaderTexture;           // 10
		NiPointer<NiTexture>                                       paletteTexture;          // 18
		NiPointer<NiTexture>                                       blockOutTexture;         // 20
		REX::EnumSet<BSGraphics::TextureAddressMode, std::int32_t> textureClampMode;        // 28
		NiColorA                                                   fillColor;               // 2C
		NiColorA                                                   rimColor;                // 3C
		float                                                      fillScale;               // 4C
		float                                                      fillAlpha;               // 50
		float                                                      rimAlpha;                // 54
		float                                                      uOffset;                 // 58
		float                                                      vOffset;                 // 5C
		float                                                      uScale;                  // 60
		float                                                      vScale;                  // 64
		float                                                      edgeExponent;            // 68
		float                                                      boundDiameter;           // 6C - of the object the effect is on
		REX::EnumSet<NiAlphaProperty::AlphaFunction, std::int32_t> sourceBlend;             // 70
		REX::EnumSet<NiAlphaProperty::AlphaFunction, std::int32_t> destinationBlend;        // 74
		std::uint32_t                                              zTestFunction;           // 78
		std::uint8_t                                               alphaTestRef;            // 7C
		bool                                                       grayscaleToColor;        // 7D
		bool                                                       grayscaleToAlpha;        // 7E
		bool                                                       ignoreTextureAlpha;      // 7F
		bool                                                       projectedUVs;            // 80
		bool                                                       ignoreBaseTextureAlpha;  // 81
		bool                                                       lighting;                // 82
		bool                                                       alpha;                   // 83
	};
	static_assert(sizeof(BSEffectShaderData) == 0x88);

	/**
	 * One draw of a geometry with a shader's technique. The passes of a property are linked by next.
	 */
	class BSRenderPass
	{
	public:
		/**
		 * Puts a_pass after this one, with what followed it before.
		 */
		void SetNext(BSRenderPass* a_pass)
		{
			using func_t = decltype(&BSRenderPass::SetNext);
			static REL::Relocation<func_t> func{ REL::RelocationID(1361347, 2318684) };  // VR: tested
			return func(this, a_pass);
		}

		/**
		 * The constructor.
		 */
		[[nodiscard]] BSRenderPass* ctor(BSShader* a_shader, BSShaderProperty* a_property, BSGeometry* a_geometry, std::uint32_t a_technique, std::uint8_t a_lightCount, BSLight** a_lights)
		{
			using func_t = decltype(&BSRenderPass::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(1482704, 2318679, 0) };  // VR: broken (other arguments there)
			return func(this, a_shader, a_property, a_geometry, a_technique, a_lightCount, a_lights);
		}

		/**
		 * FO4VR's constructor.
		 */
		[[nodiscard]] BSRenderPass* ctorVR(BSShader* a_shader, BSShaderProperty* a_property, std::uint32_t a_technique, std::uint8_t a_unk4C, BSGeometry* a_geometry, std::uint8_t a_lightCount, BSLight** a_lights)
		{
			using func_t = decltype(&BSRenderPass::ctorVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2890350) };  // VR: tested
			return func(this, a_shader, a_property, a_technique, a_unk4C, a_geometry, a_lightCount, a_lights);
		}

		/**
		 * Gives the pass other lights. It copies the list, and keeps its own array when that is long enough.
		 */
		void SetLights(std::uint8_t a_count, BSLight** a_lights)
		{
			using func_t = decltype(&BSRenderPass::SetLights);
			static REL::Relocation<func_t> func{ REL::VariantID(231947, 2318682, 0x28904B0) };  // VR: tested
			return func(this, a_count, a_lights);
		}

		/**
		 * Turns batch mode on for both pools, or off again: calls are counted.
		 */
		static void EnableBatchAllocMode(bool a_enable)
		{
			using func_t = decltype(&BSRenderPass::EnableBatchAllocMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(283785, 2318689) };  // VR: tested
			return func(a_enable);
		}

		/**
		 * The pool the passes are allocated in. Its blocks are 0x58 bytes.
		 */
		[[nodiscard]] static BSSmallBlockAllocatorUtil::UserPoolBase* GetPool()
		{
			static REL::Relocation<BSSmallBlockAllocatorUtil::UserPoolBase**> data{ REL::RelocationID(990025, 2713099) };  // VR: tested
			return *data;
		}

		/**
		 * The pool of sceneLights with up to four lights: 0x20 bytes. A longer array comes from the heap.
		 */
		[[nodiscard]] static BSSmallBlockAllocatorUtil::UserPoolBase* GetLightArrayPool()
		{
			static REL::Relocation<BSSmallBlockAllocatorUtil::UserPoolBase**> data{ REL::RelocationID(1209916, 2713100) };  // VR: tested
			return *data;
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool              unk00;           // 00 - true when made
		BSShader*         shader;          // 08 - may be null
		BSShaderProperty* shaderProperty;  // 10
		BSGeometry*       geometry;        // 18
		void*             unk20;           // 20
		void*             unk28;           // 28 - under lock
		BSSpinLock        lock;            // 30
		BSLight**         sceneLights;     // 38
		BSRenderPass*     next;            // 40
		std::uint32_t     technique;       // 48
		std::uint8_t      unk4C;           // 4C
		bool              unk4D;           // 4D
		std::uint8_t      unk4E;           // 4E - 3 when made
		std::uint8_t      numLights;       // 4F - of sceneLights
		std::uint8_t      unk50;           // 50
#else
		void*             commandBuffer;      // 00 - what the last draw recorded, or null
		BSShader*         shader;             // 08 - may be null
		BSShaderProperty* shaderProperty;     // 10
		BSGeometry*       geometry;           // 18
		void*             instanceGroupPass;  // 20
		void*             debrisGroupPass;    // 28 - counted
		BSLight**         sceneLights;        // 30
		BSRenderPass*     next;               // 38
		BSRenderPass*     unk40;              // 40
		std::uint32_t     technique;          // 48
		std::uint8_t      unk4C;              // 4C
		bool              unk4D;              // 4D
		std::uint8_t      unk4E;              // 4E - 3 when made
		std::uint8_t      unk4F;              // 4F
		std::uint8_t      numLights;          // 50 - of sceneLights
#endif
	};
	static_assert(sizeof(BSRenderPass) == 0x58);
}
