#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/UIShaderFXInfo.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	namespace BSShaderUtil
	{
		struct SceneRenderState;
	}

	enum class UI_DEPTH_PRIORITY;

	class BSGeometry;
	class BSShaderAccumulator;
	class NiAVObject;
	class NiCamera;
	class NiDirectionalLight;
	class ShadowSceneNode;

	namespace Interface3D
	{
		enum class BackgroundMode
		{
			kLive,
			kStatic,
			kSolidColor
		};

		enum class PostEffect
		{
			kNone,
			kPipboy,
			kHUDGlass,
			kHUDGlassWithMod,
			kModMenu,
			kModMenuHighlightAll,
			kModMenuHighlightAllNoPulseOrScanLines
		};

		enum class HighlightEffect
		{
			kNone,
			kVATS
		};

		enum class OffscreenMenuSize
		{
			kPipboy,
			kFullFrame,
			kFullFrameText
		};

		enum class ScreenMode
		{
			kNone,
			kWorldAttached,
			kScreenAttached
		};

		enum class OffscreenMenuBlendMode
		{
			kAdditive,
			kAlpha
		};

		enum class LightType
		{
			kSpot,
			kShadowSpot,
			kPoint
		};

		class OldScreenEffectControl
		{
		public:
			// members
			NiPoint2 uvOffset;            // 00
			float    burstAmount;         // 08
			float    brightness;          // 0C
			float    vScanState;          // 10
			float    vScanRate;           // 14
			float    pulseIntensity;      // 18
			float    pulseRate;           // 1C
			float    flickerMinDelay;     // 20
			float    flickerMaxDelay;     // 24
			float    flickerMinDuration;  // 28
			float    flickerMaxDuration;  // 2C
			float    flickerFrequency;    // 30
			float    flickerBrightness;   // 34
			float    vScanDelayMin;       // 38
			float    vScanDelayMax;       // 3C
			bool     doScanlines;         // 40
			float    burstState;          // 44
			float    burstFadeRate;       // 48
			float    shudderState;        // 4C
			float    vScanDelay;          // 50
			float    flickerDelay;        // 54
			float    vHoldState;          // 58
			float    shudderScale;        // 5C
			float    shudderLength;       // 60
			float    vHoldRate;           // 64
			float    time;                // 68
			bool     flickering;          // 6C
		};
		static_assert(sizeof(OldScreenEffectControl) == 0x70);

		class Renderer
		{
		public:
			struct LightParams
			{
			public:
				// members
				REX::EnumSet<LightType, std::int32_t> type;          // 00
				float                                 spotFOV;       // 04
				NiPoint3                              lookAtPos;     // 08
				NiPointer<NiAVObject>                 lookAtObject;  // 18
				NiPointer<NiLight>                    light;         // 20
			};
			static_assert(sizeof(LightParams) == 0x28);

			static Renderer* Create(const BSFixedString& a_name, RE::UI_DEPTH_PRIORITY a_depth, float a_fov, bool a_alwaysRenderWhenEnabled)
			{
				using func_t = decltype(&Renderer::Create);
				static REL::Relocation<func_t> func{ REL::RelocationID(88488, 2222519) };
				return func(a_name, a_depth, a_fov, a_alwaysRenderWhenEnabled);
			}

			[[nodiscard]] static Renderer* GetByName(const BSFixedString& a_name)
			{
				using func_t = decltype(&Renderer::GetByName);
				static REL::Relocation<func_t> func{ REL::RelocationID(140387, 2222524) };
				return func(a_name);
			}

			void MainScreen_AddPointLight(
				NiPoint3 a_translation,
				NiColor  a_diffuse,
				float    a_radius,
				float    a_dimmerVal)
			{
				using func_t = decltype(&Renderer::MainScreen_AddPointLight);
				static REL::Relocation<func_t> func{ REL::VariantID(1335675, 2222531, 0xB00550) };  // VR: checked
				return func(this, a_translation, a_diffuse, a_radius, a_dimmerVal);
			}

			void MainScreen_AddSpotLight(
				NiPoint3    a_translation,
				NiPoint3    a_lookAtPosition,
				NiAVObject* a_lookAtObject,
				float       a_fov,
				NiColor     a_diffuse,
				float       a_radius,
				float       a_dimmerVal,
				bool        a_castShadows)
			{
				using func_t = decltype(&Renderer::MainScreen_AddSpotLight);
				static REL::Relocation<func_t> func{ REL::VariantID(1056093, 2222532, 0xB006A0) };
				return func(this, a_translation, a_lookAtPosition, a_lookAtObject, a_fov, a_diffuse, a_radius, a_dimmerVal, a_castShadows);
			}

			void MainScreen_ClearLights()
			{
				using func_t = decltype(&Renderer::MainScreen_ClearLights);
				static REL::Relocation<func_t> func{ REL::VariantID(683530, 2222533, 0xB00860) };  // VR: checked
				return func(this);
			}

			void MainScreen_EnableAO(bool a_value)
			{
				enableAO = a_value;
			}

			void MainScreen_EnableScreenAttached3DMasking(
				const char* a_maskedGeomName,
				const char* a_maskedMaterialName)
			{
				maskedGeomName = a_maskedGeomName;
				maskedMaterialName = a_maskedMaterialName;
			}

			void MainScreen_RegisterGeometryRequiringFullViewport(NiAVObject* a_geometry)
			{
				elementRequiringFullVieport = a_geometry;
			}

			void MainScreen_SetBackgroundMode(BackgroundMode a_mode)
			{
				bgmode = a_mode;
			}

			void MainScreen_SetClearDepthStencil(bool a_clear)
			{
				clearDepthStencilMainScreen = a_clear;
			}

			void MainScreen_SetMenuBlendMode(OffscreenMenuBlendMode a_mode)
			{
				menuBlend = a_mode;
			}

			void MainScreen_SetMenuIntensity(float a_diffuse, float a_emit)
			{
				menuDiffuseIntensity = a_diffuse;
				menuEmitIntensity = a_emit;
			}

			void MainScreen_SetOpacityAlpha(float a_opacityAlpha)
			{
				opacityAlpha = a_opacityAlpha;
			}

			void MainScreen_SetPostAA(bool a_value)
			{
				postAA = a_value;
			}

			void MainScreen_SetScreenAttached3D(NiAVObject* a_root3D)
			{
				using func_t = decltype(&Renderer::MainScreen_SetScreenAttached3D);
				static REL::Relocation<func_t> func{ REL::RelocationID(817727, 2222528) };
				return func(this, a_root3D);
			}

			void MainScreen_SetUseDeferredRenderer(bool a_value)
			{
				defRenderMainScreen = a_value;
			}

			void MainScreen_SetWorldAttached3D(NiAVObject* a_root3D)
			{
				using func_t = decltype(&Renderer::MainScreen_SetWorldAttached3D);
				static REL::Relocation<func_t> func{ REL::VariantID(724778, 2222529, 0xB00500) };  // VR: checked
				return func(this, a_root3D);
			}

			void MainScreen_SetWorldAttachedMenuIntensity(float a_diffuse, float a_emit)
			{
				menuDiffuseIntensityWA = a_diffuse;
				menuEmitIntensityWA = a_emit;
			}

			void MainScreen_SetHideScreenWhenDisabled(bool a_value)
			{
				hideScreenWhenDisabled = a_value;
			}

			void Offscreen_AddLight(
				NiPoint3 a_translation,
				NiColor  a_diffuse,
				NiColor  a_specular,
				float    a_dimmerVal)
			{
				using func_t = decltype(&Renderer::Offscreen_AddLight);
				static REL::Relocation<func_t> func{ REL::VariantID(1267198, 2222543, 0xB00AF0) };  // VR: checked
				return func(this, a_translation, a_diffuse, a_specular, a_dimmerVal);
			}

			void Offscreen_Clear3D()
			{
				using func_t = decltype(&Renderer::Offscreen_Clear3D);
				static REL::Relocation<func_t> func{ REL::VariantID(1533262, 2222542, 0xB00AC0) };  // VR: checked
				return func(this);
			}

			void Offscreen_ClearLights()
			{
				using func_t = decltype(&Renderer::Offscreen_ClearLights);
				static REL::Relocation<func_t> func{ REL::VariantID(1039253, 2222545, 0xB00F30) };  // VR: checked (the VR CSV's 1039253 is MainScreen_ClearLights)
				return func(this);
			}

			void Offscreen_Enable3D(bool a_value)
			{
				offscreen3DEnabled = a_value;
			}

			std::uint32_t Offscreen_GetRenderTargetHeight()
			{
				using func_t = decltype(&Renderer::Offscreen_GetRenderTargetHeight);
				static REL::Relocation<func_t> func{ REL::RelocationID(1280897, 2222538) };
				return func(this);
			}

			std::uint32_t Offscreen_GetRenderTargetWidth()
			{
				using func_t = decltype(&Renderer::Offscreen_GetRenderTargetWidth);
				static REL::Relocation<func_t> func{ REL::RelocationID(403273, 2222537) };
				return func(this);
			}

			void Offscreen_Set3D(NiAVObject* a_3D)
			{
				using func_t = decltype(&Renderer::Offscreen_Set3D);
				static REL::Relocation<func_t> func{ REL::VariantID(43983, 2222541, 0xB00A50) };
				return func(this, a_3D);
			}

			void Offscreen_SetBackgroundColor(const NiColorA& a_color)
			{
				clearColor = a_color;
			}

			void Offscreen_SetClearDepthStencil(bool a_clear)
			{
				clearDepthStencilOffscreen = a_clear;
			}

			void Offscreen_SetClearRenderTarget(bool a_clear)
			{
				clearRenderTarget = a_clear;
			}

			static void Offscreen_SetDebugMode(bool a_on, bool a_small, std::uint32_t a_target)
			{
				using func_t = decltype(&Renderer::Offscreen_SetDebugMode);
				static REL::Relocation<func_t> func{ REL::VariantID(1277879, 2222549, 0xB01140) };  // VR: checked
				return func(a_on, a_small, a_target);
			}

			void Offscreen_SetDirectionalLight(
				float   a_xyPlaneAngle,
				float   a_zAngle,
				NiColor a_diffuse,
				float   a_dimmerVal)
			{
				using func_t = decltype(&Renderer::Offscreen_SetDirectionalLight);
				static REL::Relocation<func_t> func{ REL::VariantID(987144, 2222544, 0xB00C40) };  // VR: checked
				return func(this, a_xyPlaneAngle, a_zAngle, a_diffuse, a_dimmerVal);
			}

			void Offscreen_SetDisplayMode(
				ScreenMode  a_mode,
				const char* a_screenGeomName,
				const char* a_screenMaterialName)
			{
				screenmode = a_mode;
				screenGeomName = a_screenGeomName;
				screenMaterialName = a_screenMaterialName;
			}

			void Offscreen_SetPostEffect(PostEffect a_effect)
			{
				postfx = a_effect;
			}

			void Offscreen_SetRenderTargetSize(OffscreenMenuSize a_size)
			{
				omsize = a_size;
			}

			void Offscreen_SetUseLongRangeCamera(bool a_use)
			{
				useLongRangeCamera = a_use;
			}

			// Stops every renderer while it is set; each keeps its own state.
			static void DisableAll(bool a_disableAll)
			{
				using func_t = decltype(&Renderer::DisableAll);
				static REL::Relocation<func_t> func{ REL::RelocationID(1470633, 2222521) };  // VR: tested
				return func(a_disableAll);
			}

			void Enable(bool a_unhideGeometries = false)
			{
				using func_t = decltype(&Renderer::Enable);
				static REL::Relocation<func_t> func{ REL::RelocationID(326895, 2222522) };
				return func(this, a_unhideGeometries);
			}

			void Disable()
			{
				using func_t = decltype(&Renderer::Disable);
				static REL::Relocation<func_t> func{ REL::RelocationID(938370, 2222523) };
				return func(this);
			}

			void Release()
			{
				using func_t = decltype(&Renderer::Release);
				static REL::Relocation<func_t> func{ REL::RelocationID(74749, 2222520) };
				return func(this);
			}

			void SetViewport(RE::Scaleform::GFx::Movie& a_ui, const NiRect<float>& a_renderArea)
			{
				using func_t = decltype(&Renderer::SetViewport);
				static REL::Relocation<func_t> func{ REL::RelocationID(825410, 2222552) };
				return func(this, a_ui, a_renderArea);
			}

			/**
			 * Appends a_colorFXInfos and a_backgroundFXInfos to the renderer's cached quads (colorFXInfos,
			 * backgroundFXInfos), under cachedQuadsLock. A menu's TransferCachedShaderFXQuadsForRenderer calls it.
			 */
			void TransferCachedShaderFXQuadsForRenderer(const BSTAlignedArray<UIShaderFXInfo>& a_colorFXInfos, const BSTAlignedArray<UIShaderFXInfo>& a_backgroundFXInfos)
			{
				using func_t = decltype(&Renderer::TransferCachedShaderFXQuadsForRenderer);
				static REL::Relocation<func_t> func{ REL::RelocationID(65596, 2222556) };  // VR: tested
				return func(this, a_colorFXInfos, a_backgroundFXInfos);
			}

			/**
			 * The point a_depth in front of the renderer's camera, through a point of its screen.
			 */
			void GetWorldPointFromScreenPoint(NiPoint3& a_world, const NiPoint2& a_screen, float a_depth, bool a_adjustForAspectRatio)
			{
				using func_t = decltype(&Renderer::GetWorldPointFromScreenPoint);
				static REL::Relocation<func_t> func{ REL::RelocationID(1329675, 2222554) };  // VR: tested
				return func(this, a_world, a_screen, a_depth, a_adjustForAspectRatio);
			}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			/**
			 * Draws the renderer's own 3D (screenSSN's, or offscreenElement on its screen) into a render target of the engine's. For the
			 * frame's own drawing; a_state is the state the renderers of a frame share, made without a camera or accumulator.
			 */
			void RenderMain(std::uint32_t a_renderTarget, BSShaderUtil::SceneRenderState& a_state)
			{
				using func_t = decltype(&Renderer::RenderMain);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xB035B0) };  // VR: checked
				return func(this, a_renderTarget, a_state);
			}
#elif !defined(FALLOUT_CROSS_VR)
			/**
			 * Draws the renderer's own 3D (screenSSN's, or offscreenElement on its screen) into a render target of the engine's. For the
			 * frame's own drawing.
			 */
			void RenderMain(std::uint32_t a_renderTarget)
			{
				using func_t = decltype(&Renderer::RenderMain);
				static REL::Relocation<func_t> func{ REL::VariantID(495082, 2222567, 0) };  // VR: broken (VR's takes the state too)
				return func(this, a_renderTarget);
			}
#endif

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			/**
			 * Runs the effect of postfx over the offscreen image. a_state as RenderMain has it.
			 */
			void DrawPostFX(BSShaderUtil::SceneRenderState& a_state)
			{
				using func_t = decltype(&Renderer::DrawPostFX);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xB038F0) };  // VR: checked
				return func(this, a_state);
			}
#elif !defined(FALLOUT_CROSS_VR)
			/**
			 * Runs the effect of postfx over the offscreen image.
			 */
			void DrawPostFX()
			{
				using func_t = decltype(&Renderer::DrawPostFX);
				static REL::Relocation<func_t> func{ REL::VariantID(878870, 2222569, 0) };  // VR: broken (VR's takes the state too)
				return func(this);
			}
#endif

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			/**
			 * Draws a_object forward shaded, lit by the lights of a_scene, into the render target that is set. a_state as RenderMain has it.
			 */
			void DrawModelForward(NiAVObject* a_object, ShadowSceneNode* a_scene, NiCamera* a_camera, std::uint32_t a_renderTarget, BSShaderUtil::SceneRenderState& a_state)
			{
				using func_t = decltype(&Renderer::DrawModelForward);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xB04470) };  // VR: checked
				return func(this, a_object, a_scene, a_camera, a_renderTarget, a_state);
			}
#elif !defined(FALLOUT_CROSS_VR)
			/**
			 * Draws a_object forward shaded, lit by the lights of a_scene, into the render target that is set.
			 */
			void DrawModelForward(NiAVObject* a_object, ShadowSceneNode* a_scene, NiCamera* a_camera, std::uint32_t a_renderTarget)
			{
				using func_t = decltype(&Renderer::DrawModelForward);
				static REL::Relocation<func_t> func{ REL::VariantID(1525882, 2222571, 0) };  // VR: broken (VR's takes the state too)
				return func(this, a_object, a_scene, a_camera, a_renderTarget);
			}
#endif

			/**
			 * Moves the lights of a_lights to where their parameters say. With a_needsSetup it first takes every light out of
			 * a_scene and puts these in, and clears it.
			 */
			void UpdateLights(BSTArray<LightParams>& a_lights, ShadowSceneNode* a_scene, bool& a_needsSetup)
			{
				using func_t = decltype(&Renderer::UpdateLights);
				static REL::Relocation<func_t> func{ REL::VariantID(990334, 2222580, 0xB04D60) };  // VR: checked
				return func(this, a_lights, a_scene, a_needsSetup);
			}

			/**
			 * The lock of GetRenderers.
			 */
			[[nodiscard]] static BSReadWriteLock& GetRenderersLock()
			{
				static REL::Relocation<BSReadWriteLock*> data{ REL::VariantID(778095, 2696454, 0x5AC8C00, 4803745) };  // VR: checked
				return *data;
			}

			/**
			 * Every renderer there is, which Create adds to and Release takes from. Read it under GetRenderersLock.
			 */
			[[nodiscard]] static BSTArray<Renderer*>& GetRenderers()
			{
				static REL::Relocation<BSTArray<Renderer*>*> data{ REL::VariantID(996993, 2696455, 0x5AC8C08, 4803746) };  // VR: tested
				return *data;
			}

			/**
			 * Empties the renderer: its models, names and effects. Create does it to one that it finds by name. The name
			 * is ours.
			 */
			void Reset()
			{
				using func_t = decltype(&Renderer::Reset);
				static REL::Relocation<func_t> func{ REL::VariantID(445986, 2222564, 0xB02980) };  // VR: checked
				return func(this);
			}

			/**
			 * Forgets the passes made for the renderer's shapes, so that they are made anew. The name is ours.
			 */
			void ClearShapePasses()
			{
				using func_t = decltype(&Renderer::ClearShapePasses);
				static REL::Relocation<func_t> func{ REL::VariantID(659185, 2222577, 0xB04BC0) };  // VR: checked
				return func(this);
			}

			/**
			 * Draws a renderer's models after the frame's antialiasing.
			 */
			static void RenderPostAA(Interface3D::Renderer* a_renderer)
			{
				using func_t = decltype(&Renderer::RenderPostAA);
				static REL::Relocation<func_t> func{ REL::VariantID(386550, 2222551, 0xB01550) };  // VR: checked
				return func(a_renderer);
			}

			// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			BSFixedString unk000;  // VR 000
			std::uint64_t unk008;  // VR 008
#endif
			BSTAlignedArray<UIShaderFXInfo>                    colorFXInfos;                 // 000, VR 010
			BSTAlignedArray<UIShaderFXInfo>                    backgroundFXInfos;            // 018, VR 028
			BSReadWriteLock                                    cachedQuadsLock;              // 030, VR 040
			NiColorA                                           clearColor;                   // 038, VR 048
			float                                              opacityAlpha;                 // 048, VR 058
			bool                                               enabled;                      // 04C, VR 05C
			bool                                               offscreen3DEnabled;           // 04D, VR 05D
			bool                                               hideScreenWhenDisabled;       // 04E, VR 05E
			bool                                               usePremultAlpha;              // 04F, VR 05F
			bool                                               clearRenderTarget;            // 050, VR 060
			bool                                               clearDepthStencilMainScreen;  // 051, VR 061
			bool                                               clearDepthStencilOffscreen;   // 052, VR 062
			bool                                               postAA;                       // 053, VR 063
			bool                                               useFullPremultAlpha;          // 054, VR 064
			bool                                               alwaysRenderWhenEnabled;      // 055, VR 065
			bool                                               defRenderMainScreen;          // 056, VR 066
			bool                                               enableAO;                     // 057, VR 067
			bool                                               useLongRangeCamera;           // 058, VR 068
			bool                                               needsLightSetup;              // 059, VR 069
			bool                                               needsLightSetupOffscreen;     // 05A, VR 06A
			REX::EnumSet<BackgroundMode, std::int32_t>         bgmode;                       // 05C, VR 06C
			REX::EnumSet<PostEffect, std::int32_t>             postfx;                       // 060, VR 070
			REX::EnumSet<HighlightEffect, std::int32_t>        highlightfx;                  // 064, VR 074
			REX::EnumSet<OffscreenMenuSize, std::int32_t>      omsize;                       // 068, VR 078
			REX::EnumSet<ScreenMode, std::int32_t>             screenmode;                   // 06C, VR 07C
			REX::EnumSet<OffscreenMenuBlendMode, std::int32_t> menuBlend;                    // 070, VR 080
			REX::EnumSet<UI_DEPTH_PRIORITY, std::int32_t>      depth;                        // 074, VR 084
			NiPointer<NiAVObject>                              worldAttachedElementRoot;     // 078, VR 088
			NiPointer<NiAVObject>                              screenAttachedElementRoot;    // 080, VR 090
			NiPointer<NiAVObject>                              offscreenElement;             // 088, VR 098
			BSTArray<NiPointer<BSGeometry>>                    displayGeometry;              // 090, VR 0A0
			NiAVObject*                                        elementRequiringFullVieport;  // 0A8, VR 0B8
			NiAVObject*                                        highlightedElement;           // 0B0, VR 0C0
			bool                                               highlightOffscreen;           // 0B8, VR 0C8
			OldScreenEffectControl                             pipfx;                        // 0BC, VR 0CC
			OldScreenEffectControl                             vatsfx;                       // 12C, VR 13C
			NiPointer<BSShaderAccumulator>                     accum;                        // 1A0, VR 1B0
			NiPointer<NiCamera>                                pipboyAspect;                 // 1A8, VR 1B8
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			NiPointer<NiCamera> worldSpaceUICamera;  // VR 1C0 - "UI Camera (World Space UI)"
#endif
			NiPointer<NiCamera>        nativeAspect;            // 1B0, VR 1C8
			NiPointer<NiCamera>        nativeAspectLongRange;   // 1B8, VR 1D0
			std::int32_t               customRenderTarget;      // 1C0, VR 1D8
			std::int32_t               customSwapTarget;        // 1C4, VR 1DC
			BSTArray<LightParams>      mainLights;              // 1C8, VR 1E0
			BSTArray<LightParams>      offscreenLights;         // 1E0, VR 1F8
			float                      menuDiffuseIntensity;    // 1F8, VR 210
			float                      menuEmitIntensity;       // 1FC, VR 214
			float                      menuDiffuseIntensityWA;  // 200, VR 218
			float                      menuEmitIntensityWA;     // 204, VR 21C
			BSFixedString              name;                    // 208, VR 220
			BSFixedString              screenGeomName;          // 210, VR 228
			BSFixedString              screenMaterialName;      // 218, VR 230
			BSFixedString              maskedGeomName;          // 220, VR 238
			BSFixedString              maskedMaterialName;      // 228, VR 240
			NiDirectionalLight*        directionalLight;        // 230, VR 248
			NiPointer<ShadowSceneNode> screenSSN;               // 238, VR 250
			NiPointer<ShadowSceneNode> offscreenSSN;            // 240, VR 258
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(Renderer) == 0x260);
#else
		static_assert(sizeof(Renderer) == 0x248);
#endif
	}
}
