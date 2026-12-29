#pragma once

#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class NiCamera;
	class BSIStream;

	class BSShader;
	class BSShaderAccumulator;
	class BSGeometry;
	class NiAVObject;
	class NiTexture;
	class ShadowSceneNode;

	class BSShaderManager
	{
	public:
		enum class BSShaderTimerMode : std::uint32_t
		{
			kDefault = 0x0,
			kDelta = 0x1,
			kSystem = 0x2,
			kRealDelta = 0x3,
			kFrameCount = 0x4,
			kAccumulatedDelta = 0x5,
			kTotal = 0x6
		};

		enum class ShaderEnum : std::uint32_t
		{
			kEffect = 0x0,
			kUtility = 0x1,
			kDistantTree = 0x2,
			kParticle = 0x3,
			kDFPrepass = 0x4,
			kDFLight = 0x5,
			kDFComposite = 0x6,
			kSky = 0x7,
			kLighting = 0x8,
			kBloodSpatter = 0x9,
			kWater = 0xA,
			kFaceCustomization = 0xB,
			kImageSpace = 0xC,
			kTotal = 0xD
		};

		enum class eCameraInWaterState : std::uint32_t
		{
			kAboveWater = 0x0,
			kPartiallyAboveWater = 0x1,
			kPartiallyUnderWater = 0x2,
			kUnderWater = 0x3
		};

		enum class eSceneGraphEnum : std::uint32_t
		{
			kWorld = 0x0,
			kUIOld = 0x1,
			kPreview = 0x2,
			kUILoadingMenu = 0x3,
			kUI = 0x4,
			kTotal = 0x5
		};

		enum class etRenderFlag : std::uint32_t
		{
			kColorWriteDisable = 0x0
		};

		// The flat game's values; FO4VR draws its world with 0x19 too, the others weren't compared.
		enum class etRenderMode : std::uint32_t
		{
			kNormal = 0x0,
			kNumLights = 0x1,
			kNumNonShadowLights = 0x2,
			kNumShadowLights = 0x3,
			kNumPasses = 0x4,
			kSinglePass = 0x5,
			kTexUsage = 0x6,
			kDegrade = 0x7,
			kFade = 0x8,
			kShadowSplitDebug = 0x9,
			kTexSize = 0xA,
			kFadeNodeTriDebug = 0xB,
			kOverdraw = 0xC,
			kDepthPrepass = 0xD,
			kOcclusionMap = 0xE,
			kShadowmap = 0xF,
			kShadowmapDir = 0x10,
			kShadowmapPB = 0x11,
			kLocalmap = 0x12,
			kFrozen = 0x13,
			kScreenSplatter = 0x14,
			kLODOnlyNoNoise = 0x15,
			kSilhouetteLOD = 0x16,
			kSilhouette = 0x17,
			kDeferredGBuffer = 0x18,
			kDeferredGB0 = 0x19,
			kDeferredGBDebugStart = 0x19,
			kDeferredGB1 = 0x1A,
			kDeferredGB2 = 0x1B,
			kDeferredGB3 = 0x1C,
			kDeferredGB4 = 0x1D,
			kDeferredGB5 = 0x1E,
			kDeferredGBDebugEnd = 0x1E,
			kDeferredGBAll = 0x1F,
			kLightvis = 0x20,
			kVATSMask = 0x21,
			kVATSMaskDebug = 0x22,
			kVATSMaskPrepass = 0x23,
			kMapMaker = 0x25,
			kSimpleLighting = 0x26,
			kTotal = 0x27
		};

		enum class etShadowMode : std::uint32_t
		{
			kISFilter = 0x0,
			kPCF4 = 0x1,
			kPCF9 = 0x2,
			kLoopFilter = 0x3
		};

		class State
		{
		public:
			[[nodiscard]] static State* GetSingleton()
			{
				static REL::Relocation<State*> singleton{ REL::RelocationID(1327069, 2712479) };  // VR: tested
				return singleton.get();
			}

			[[nodiscard]] ShadowSceneNode* GetShadowSceneNode(eSceneGraphEnum a_scene) const noexcept { return shadowSceneNode[std::to_underlying(a_scene)]; }

			[[nodiscard]] float GetTimerValue(BSShaderTimerMode a_mode) const noexcept
			{
				return REL::RelocateMember<const float[6]>(this, 0x28, 0x30)[std::to_underlying(a_mode)];
			}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			// members - FO4VR keeps the flat game's other fields in globals of their own
			ShadowSceneNode* shadowSceneNode[6];  // 00
			float            timerValues[6];      // 30
			float            boneTintingTiming;   // 48
#else
			// members - FO4VR has only shadowSceneNode here as it stands; see GetTimerValue
			ShadowSceneNode*      shadowSceneNode[5];                      // 000
			float                 timerValues[6];                          // 028
			std::uint32_t         frameCount;                              // 040
			NiColorA              loadedRange;                             // 044
			bool                  interior;                                // 054
			bool                  liteBrite;                               // 055
			bool                  deferredRGBEmit;                         // 056
			bool                  deferredRGBSpec;                         // 057
			bool                  menuScreenPremultAlpha;                  // 058
			bool                  menuScreenPostAA;                        // 059
			float                 menuScreenAlpha;                         // 05C
			bool                  characterLightEnabled;                   // 060
			bool                  screenSpaceReflectionsEnabled;           // 061
			bool                  screenSpaceSubsurfaceScatteringEnabled;  // 062
			std::uint32_t         pipboyScreenTarget;                      // 064
			NiPointer<NiTexture>  pipboyFXTexture;                         // 068
			float                 pipboyScreenEmitIntensity;               // 070
			float                 pipboyScreenDiffuseIntensity;            // 074
			float                 pipboyScreenEmitIntensityWA;             // 078
			float                 pipboyScreenDiffuseIntensityWA;          // 07C
			float                 specularLODStartFadeSquared;             // 080
			float                 specularLODEndSquared;                   // 084
			float                 landLOFadeSeconds;                       // 088
			float                 leafAnimDampenDistStartSPU;              // 08C
			float                 leafAnimDampenDistEndSPU;                // 090
			NiPoint2              oldGridArrayCenter;                      // 094
			NiPoint2              gridArrayCenter;                         // 09C
			float                 gridArrayLerpStart;                      // 0A4
			bool                  lodFadeInProgress;                       // 0A8
			std::uint8_t          sceneGraph;                              // 0A9
			etRenderMode          debugMode;                               // 0AC
			std::uint32_t         debugColorWrite;                         // 0B0
			NiTransform           directionalAmbientTransform;             // 0C0
			NiTransform           localDirectionalAmbientTransform;        // 100
			NiColorA              ambientSpecular;                         // 140
			bool                  ambientSpecularEnabled;                  // 150
			std::uint32_t         textureTransformCurrentBuffer;           // 154
			std::uint32_t         textureTransformFlipMode;                // 158
			std::uint32_t         cameraInWaterState;                      // 15C
			float                 cameraNear;                              // 160
			float                 cameraFar;                               // 164
			float                 waterIntersect;                          // 168
			NiColorA              menuScreenBlendParams;                   // 16C
			NiColorA              debugTintColor;                          // 17C
			float                 boneTintingTiming;                       // 18C
			NiPoint3              forwardLightOffset;                      // 190
			NiPoint3              clipVolume[2];                           // 19C
			NiPointer<BSGeometry> clipVolumeGeom;                          // 1B8
			NiColorA              maskRectParams;                          // 1C0
			NiColorA              uiMaskRects[16];                         // 1D0
			NiColorA              uiMaskRectColors[16];                    // 2D0
			NiColorA              characterLightParams;                    // 3D0
			std::uint32_t         forceDisableFrame;                       // 3E0
			bool                  effectShaderVATSHighlight;               // 3E4
			bool                  forceEffectShaderPremultAlpha;           // 3E5
			bool                  forceDisableSSR;                         // 3E6
			bool                  forceDisableGodrays;                     // 3E7
			bool                  forceDisableDirLights;                   // 3E8
			bool                  pendingForceDisableSSR;                  // 3E9
			bool                  pendingForceDisableGodrays;              // 3EA
			bool                  pendingForceDisableDirLights;            // 3EB
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(State) == 0x50);
#else
		static_assert(sizeof(State) == 0x3F0);
#endif

		/**
		 * Sets State's shadowSceneNode[a_scene], the scene's ShadowSceneNode. It takes no reference.
		 */
		static void SetShadowSceneNode(eSceneGraphEnum a_scene, ShadowSceneNode* a_node)
		{
			using func_t = decltype(&BSShaderManager::SetShadowSceneNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(325018, 2316546) };  // VR: tested
			return func(a_scene, a_node);
		}

		// The texture at a path such as "Data\Textures\Effects\Gobos\FlashlightGobo01.DDS", loaded or taken from
		// the game's texture cache, which is keyed by the path: a texture loaded here is the one the game finds
		// later under that path. Called as (path, true, texture, false, false, false).
		static void GetTexture(const char* a_path, bool a_demand, NiPointer<NiTexture>& a_texture, bool a_isCubeMap, bool a_isSRGB, bool a_allowDegrade)
		{
			using func_t = decltype(&BSShaderManager::GetTexture);
			static REL::Relocation<func_t> func{ REL::RelocationID(1375091, 2316549) };  // VR: tested
			return func(a_path, a_demand, a_texture, a_isCubeMap, a_isSRGB, a_allowDegrade);
		}

		/**
		 * Sets the emissive colour of the lighting shaders under a_root that take external emittance.
		 */
		static void SetEmittanceRecurse(NiAVObject* a_root, const NiColor& a_color)
		{
			using func_t = decltype(&BSShaderManager::SetEmittanceRecurse);
			static REL::Relocation<func_t> func{ REL::VariantID(857081, 2316544, 0x27F5460) };  // VR: tested
			return func(a_root, a_color);
		}

		/**
		 * Makes the shaders under a_root that take external emittance read it from *a_color, which has to outlive them. A
		 * color a shader owned is freed.
		 */
		static void SetExternalEmittanceRecurse(NiAVObject* a_root, NiColor* a_color)
		{
			using func_t = decltype(&BSShaderManager::SetExternalEmittanceRecurse);
			static REL::Relocation<func_t> func{ REL::RelocationID(591313, 2316545) };  // VR: checked
			return func(a_root, a_color);
		}

		/**
		 * The game's shader of a kind, null before the renderer has made it.
		 */
		[[nodiscard]] static BSShader* GetShader(ShaderEnum a_shader)
		{
			using func_t = decltype(&BSShaderManager::GetShader);
			static REL::Relocation<func_t> func{ REL::RelocationID(918107, 2316536) };  // VR: tested
			return func(a_shader);
		}

		/**
		 * Darkens the lighting and grass shaders under a_root.
		 */
		static void RecursiveSetForcedDarkness(NiAVObject* a_root, float a_darkness)
		{
			using func_t = decltype(&BSShaderManager::RecursiveSetForcedDarkness);
			static REL::Relocation<func_t> func{ REL::RelocationID(850967, 2316565) };  // VR: tested
			return func(a_root, a_darkness);
		}

		/**
		 * The accumulator whose passes are drawn right now. FO4VR has none: it hands the accumulator to each draw.
		 */
		[[nodiscard]] static BSShaderAccumulator* GetCurrentAccumulator()
		{
			using func_t = decltype(&BSShaderManager::GetCurrentAccumulator);
			static REL::Relocation<func_t> func{ REL::VariantID(1555929, 2316563, 0) };  // VR: broken (VR has none)
			return func();
		}

		/**
		 * Sets GetCurrentAccumulator, which a draw of an accumulator's passes needs. FO4VR has none.
		 */
		static void SetCurrentAccumulator(BSShaderAccumulator* a_accumulator)
		{
			using func_t = decltype(&BSShaderManager::SetCurrentAccumulator);
			static REL::Relocation<func_t> func{ REL::VariantID(412086, 2316564, 0) };  // VR: broken (VR has none)
			return func(a_accumulator);
		}

		/**
		 * Tells the shaders which part of the world is loaded, in game units (x1 west, y1 north, x2 east, y2 south): the distant land
		 * isn't drawn there.
		 */
		static void SetLoadedRange(const REX::W32::RECT& a_range)
		{
			if (REL::Module::IsVR()) {
				// FO4VR's function takes what the others work out: the middle, then half the width and height
				using func_t = void (*)(const NiColorA&);
				static REL::Relocation<func_t> func{ REL::VariantID(864616, 2316561, 0x27AE360) };  // VR: checked
				const auto                     halfWidth = (a_range.x2 - a_range.x1) / 2;
				const auto                     halfHeight = (a_range.y1 - a_range.y2) / 2;
				const NiColorA                 middleAndHalf{ static_cast<float>(a_range.x1 + halfWidth), static_cast<float>(a_range.y2 + halfHeight), static_cast<float>(halfWidth), static_cast<float>(halfHeight) };
				return func(middleAndHalf);
			}
			using func_t = decltype(&BSShaderManager::SetLoadedRange);
			static REL::Relocation<func_t> func{ REL::VariantID(864616, 2316561, 0x27AE360) };  // VR: checked
			return func(a_range);
		}

		/**
		 * The open shader package, ShadersFX/Shaders<number>.fxp, while the shaders are loaded from it. It isn't cleared after:
		 * the stream it points to is gone then.
		 */
		[[nodiscard]] static BSIStream*& GetShaderPackageStream()
		{
			static REL::Relocation<BSIStream**> data{ REL::VariantID(1160120, 2713313, 0x689B5D0) };  // VR: checked
			return *data;
		}

		/**
		 * The camera of the pass that is drawn now, which the image space effects and the shaders read. FO4VR has no such
		 * global (address 0 there): the same code takes the camera of DrawWorld.
		 */
		[[nodiscard]] static NiCamera*& GetCamera()
		{
			static REL::Relocation<NiCamera**> data{ REL::VariantID(543218, 2712461, 0) };  // VR: broken (VR has none)
			return *data;
		}

		/**
		 * Sets the ambient light that comes from the six directions, two colors for each axis, as Sky does it every frame. a_specular and
		 * a_scale are the tint and the strength of what the light reflects; FO4VR's function doesn't read them.
		 */
		static void SetDirectionalAmbientColors(const NiColor (&a_colors)[3][2], const NiColor& a_specular, float a_scale)
		{
			using func_t = decltype(&BSShaderManager::SetDirectionalAmbientColors);
			static REL::Relocation<func_t> func{ REL::VariantID(1427080, 2316552, 0x27F57A0) };  // VR: checked
			return func(a_colors, a_specular, a_scale);
		}

		/**
		 * The colors SetDirectionalAmbientColors has set, or with a_cached those it was given last.
		 */
		static void GetDirectionalAmbientColors(NiColor (&a_colors)[3][2], bool a_cached)
		{
			using func_t = decltype(&BSShaderManager::GetDirectionalAmbientColors);
			static REL::Relocation<func_t> func{ REL::VariantID(601946, 2316553, 0) };  // VR: broken (VR has none)
			return func(a_colors, a_cached);
		}
	};
}
