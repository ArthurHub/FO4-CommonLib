#pragma once

#include "RE/Bethesda/BGSDecalManager.h"
#include "RE/Bethesda/BSShaderManager.h"
#include "RE/Bethesda/BSShaderUtil.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSShaderMaterial;

	class BSCullingGroup;
	class BSRenderPass;

	class NiNode;

	class BSFadeNode;
	class BSCullingProcess;
	class BSGeometryListCullingProcess;
	class BSShaderAccumulator;
	class NiAVObject;
	class NiCamera;

	/**
	 * What the scene is drawn into.
	 */
	namespace BSShaderRenderTargets
	{
		/**
		 * Describes every render, depth and cube target of the game to BSGraphics::RenderTargetManager. The renderer calls it by pointer,
		 * once at the start: hook it to change a target's size or format.
		 */
		inline void Create()
		{
			using func_t = decltype(&Create);
			static REL::Relocation<func_t> func{ REL::VariantID(1118299, 2318909, 0x28A4A60) };  // VR: tested
			return func();
		}

		/**
		 * Whether FO4VR's Create makes the scene's targets twice as wide as an eye, for both eyes side by side: true in the exe, and
		 * nothing changes it. The name is ours.
		 */
		[[nodiscard]] inline bool& GetDoubleWidthVR()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(0, 0, 0x3926680) };  // VR: tested
			return *data;
		}
	}

	// The world pass's globals: what Main::DrawWorld_And_UI draws the world and the first-person geometry with. They
	// are set while a world is loaded; the first-person ones are null before the player has 3D.
	namespace DrawWorld
	{
		/**
		 * The accumulator the world's main pass collects its geometry in (DrawWorld::spDrawWorldAccum).
		 */
		[[nodiscard]] inline NiPointer<BSShaderAccumulator>& GetDrawWorldAccumulator()
		{
			static REL::Relocation<NiPointer<BSShaderAccumulator>*> data{ REL::RelocationID(1211381, 2712931) };  // VR: tested
			return *data;
		}

		/**
		 * The camera the first-person geometry is drawn with.
		 */
		[[nodiscard]] inline NiCamera* GetFirstPersonCamera()
		{
			static REL::Relocation<NiCamera**> data{ REL::VariantID(380177, 2712915, 0x6885D80) };  // VR: tested
			return *data;
		}

		/**
		 * The culling process the world pass gathers visible geometry with.
		 */
		[[nodiscard]] inline BSCullingProcess* GetCullingProcess()
		{
			static REL::Relocation<BSCullingProcess**> data{ REL::VariantID(520184, 2712880, 0x6885C98) };  // VR: tested
			return *data;
		}

		/**
		 * The first of the world pass's two geometry-list culling processes.
		 */
		[[nodiscard]] inline BSGeometryListCullingProcess* GetGeometryListCullingProcess()
		{
			static REL::Relocation<BSGeometryListCullingProcess**> data{ REL::RelocationID(865470, 2712909) };  // VR: tested
			return *data;
		}

		/**
		 * The second geometry-list culling process, next to the first.
		 */
		[[nodiscard]] inline BSGeometryListCullingProcess* GetGeometryListCullingProcess2()
		{
			static REL::Relocation<BSGeometryListCullingProcess**> data{ REL::VariantID(1084947, 2712910, 0x6885D38) };  // VR: tested
			return *data;
		}

		/**
		 * The root of the first-person geometry the pass draws.
		 */
		[[nodiscard]] inline NiAVObject* GetFirstPersonRoot()
		{
			static REL::Relocation<NiAVObject**> data{ REL::VariantID(1491228, 2712870, 0x6885C28) };  // VR: tested
			return *data;
		}

		/**
		 * Whether the lights are drawn with the tiled compute pass.
		 */
		[[nodiscard]] inline bool QTiledLighting()
		{
			using func_t = decltype(&QTiledLighting);
			static REL::Relocation<func_t> func{ REL::RelocationID(1154650, 2318371) };  // VR: tested
			return func();
		}

		inline void SetDoTiledLighting(bool a_enabled)
		{
			using func_t = decltype(&SetDoTiledLighting);
			static REL::Relocation<func_t> func{ REL::VariantID(716351, 2318370, 0x284F270) };  // VR: tested
			return func(a_enabled);
		}

		/**
		 * Gives an object the next of the sun's shadow maps for single objects, when one is left. a_focus only chooses the
		 * limit that counts, iMaxFocusShadowsDialogue:Display (true) or iMaxFocusShadows:Display (false), neither above 4: it
		 * never takes one back, which ClearSunShadowFocusTargets does for all. The answer is whether another object
		 * would still get one, so the last one is answered with false. FO4VR allows none unless bVrAllowFocusShadows:VRDisplay is on.
		 */
		[[nodiscard]] inline bool SetSunShadowFocusTarget(BSFadeNode* a_node, bool a_focus)
		{
			using func_t = decltype(&SetSunShadowFocusTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1434230, 2318368) };  // VR: checked
			return func(a_node, a_focus);
		}

		// The stages of the frame's draw, in the order RenderPreUI runs them. Each is for the frame's own draw only. On 1.10.163 a
		// hook on one draws before or after it. 1.10.984 and later have Refraction, DoUmbraQuery, PrepareSunShadow and
		// ForwardAlphaImpl inside their callers: a hook on one of them never runs there. On FO4VR the stages from DeferredPrePass on
		// push most of their work to RenderSubmissionThread, which draws it later in the frame: a draw made right after such a
		// stage comes before what the stage pushed, and has to be pushed too.
		using UpdateWaterFunc_t = void(BSGeometryListCullingProcess*);
		using Interface3DRenderFunc_t = void(std::int32_t a_renderTarget);
		using CompanionLocalMapRenderFunc_t = void();
		using LandscapeCullFunc_t = void();
		using FrameStartFuncVR_t = void();
		using VATSEffectRenderFunc_t = void(NiCamera* a_camera);
		using Additional1stPersonFunc_t = void(BSTArray<NiPointer<NiAVObject>>* a_objects);
		using LensFlareRenderFunc_t = void(const NiCamera& a_camera);

		/**
		 * Prepares the frame before its stages: the cameras' updates and frusta, the clear colour and the TAA jitter.
		 */
		inline void Begin()
		{
			using func_t = decltype(&Begin);
			static REL::Relocation<func_t> func{ REL::VariantID(502840, 2318286, 0x2841530) };  // VR: checked
			return func();
		}

		/**
		 * Every stage below, in this order: the world without the menus.
		 */
		inline void RenderPreUI()
		{
			using func_t = decltype(&RenderPreUI);
			static REL::Relocation<func_t> func{ REL::VariantID(984743, 2318321, 0x284E9E0) };  // VR: checked
			return func();
		}

		/**
		 * Updates the lights of the scene for the frame.
		 */
		inline void LightUpdate()
		{
			using func_t = decltype(&LightUpdate);
			static REL::Relocation<func_t> func{ REL::VariantID(102390, 2318287, 0x2841A30) };  // VR: checked
			return func();
		}

		/**
		 * Culls the world and sorts what the camera sees into the accumulators.
		 */
		inline void MainAccumulate()
		{
			using func_t = decltype(&MainAccumulate);
			static REL::Relocation<func_t> func{ REL::VariantID(718911, 2318292, 0x28430A0) };  // VR: checked
			return func();
		}

		/**
		 * Sets the G-buffer's targets and the camera's constants.
		 */
		inline void MainRenderSetup()
		{
			using func_t = decltype(&MainRenderSetup);
			static REL::Relocation<func_t> func{ REL::VariantID(339369, 2318298, 0x2844180) };  // VR: checked
			return func();
		}

		/**
		 * Draws the opaque geometry into the G-buffer, the first-person geometry too.
		 */
		inline void DeferredPrePass()
		{
			using func_t = decltype(&DeferredPrePass);
			static REL::Relocation<func_t> func{ REL::VariantID(56596, 2318301, 0x2844B60) };  // VR: checked
			return func();
		}

		/**
		 * Draws the scene's screen-space decals (ShadowSceneNode::decals) into the G-buffer.
		 */
		inline void DeferredDecals()
		{
			using func_t = decltype(&DeferredDecals);
			static REL::Relocation<func_t> func{ REL::VariantID(631771, 2318311, 0x28467F0) };  // VR: checked
			return func();
		}

		/**
		 * Draws the ambient occlusion: image space effects 0x46 and 0x47. FO4VR has the two apart, as jobs of
		 * RenderSubmissionThread: this one is effect 0x47 there, HookSites::AmbientOcclusionJobStart is 0x46.
		 */
		inline void ImagespaceSAO()
		{
			using func_t = decltype(&ImagespaceSAO);
			static REL::Relocation<func_t> func{ REL::VariantID(39691, 2318306, 0x28456E0) };  // VR: checked
			return func();
		}

		/**
		 * Draws the shadow maps and the light of every light but the emissive one.
		 */
		inline void DeferredLightsImpl()
		{
			using func_t = decltype(&DeferredLightsImpl);
			static REL::Relocation<func_t> func{ REL::VariantID(1108521, 2318312, 0x2846D60) };  // VR: checked
			return func();
		}

		/**
		 * Puts the G-buffer and the light together into the scene's colour.
		 */
		inline void DeferredComposite()
		{
			using func_t = decltype(&DeferredComposite);
			static REL::Relocation<func_t> func{ REL::VariantID(728427, 2318313, 0x284BD00) };  // VR: checked
			return func();
		}

		/**
		 * Draws what isn't deferred: the sky, water, effects and transparent geometry.
		 */
		inline void Forward()
		{
			using func_t = decltype(&Forward);
			static REL::Relocation<func_t> func{ REL::VariantID(656535, 2318315, 0x284D680) };  // VR: checked
			return func();
		}

		/**
		 * Draws the transparent geometry; Forward calls it. FO4VR's Forward has this inside.
		 */
		inline void ForwardAlphaImpl()
		{
			using func_t = decltype(&ForwardAlphaImpl);
			static REL::Relocation<func_t> func{ REL::VariantID(338205, 2318314, 0) };  // VR: broken (VR has none)
			return func();
		}

		/**
		 * Draws what refracts the scene behind it.
		 */
		inline void Refraction()
		{
			using func_t = decltype(&Refraction);
			static REL::Relocation<func_t> func{ REL::VariantID(1572250, 2318316, 0x284E060) };  // VR: checked
			return func();
		}

		/**
		 * Sets what the draw calls to update the water before it culls. The game sets its own again each frame.
		 */
		inline void SetUpdateWaterFunc(UpdateWaterFunc_t* a_function)
		{
			using func_t = decltype(&SetUpdateWaterFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(570869, 2318355, 0x284F030) };  // VR: checked
			return func(a_function);
		}

		/**
		 * Sets what draws the 3D interface (Interface3D::Renderer) onto a render target before the last image space effects. The
		 * game sets its own again each frame.
		 */
		inline void SetInterface3DRenderFunc(Interface3DRenderFunc_t* a_function)
		{
			using func_t = decltype(&SetInterface3DRenderFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(304631, 2318358, 0x284F060) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Sets what draws the companion app's local map in the frame. The game sets its own again each frame.
		 */
		inline void SetCompanionLocalMapRenderFunc(CompanionLocalMapRenderFunc_t* a_function)
		{
			using func_t = decltype(&SetCompanionLocalMapRenderFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(1182240, 2318360, 0x284F080) };  // VR: tested
			return func(a_function);
		}

		/**
		 * GetGeometryListCullingProcess, through the engine's own function.
		 */
		[[nodiscard]] inline BSGeometryListCullingProcess* QGeometryListCullingProcess()
		{
			using func_t = decltype(&QGeometryListCullingProcess);
			static REL::Relocation<func_t> func{ REL::RelocationID(1302830, 2318325) };  // VR: tested
			return func();
		}

		/**
		 * Whether the image space effects at the end of the frame run; the console's ToggleImageSpaceEffects command flips it.
		 */
		[[nodiscard]] inline bool& GetEndOfFrameImagespaceEffectsEnabled()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(1327954, 2677855, 0x391B168, 4784523) };  // VR: checked
			return *data;
		}

		/**
		 * The end of the frame after RenderPreUI: the image space effects up to TAA, the 3D interface (SetInterface3DRenderFunc),
		 * the last effects and the menus.
		 */
		inline void RenderUI()
		{
			using func_t = decltype(&RenderUI);
			static REL::Relocation<func_t> func{ REL::VariantID(1130087, 2318322, 0x284ED20) };  // VR: checked
			return func();
		}

		/**
		 * The camera RenderUI draws the menus' and the interface's 3D with.
		 */
		[[nodiscard]] inline NiCamera*& GetUICamera()
		{
			static REL::Relocation<NiCamera**> data{ REL::VariantID(300623, 2712879, 0x6885C90) };  // VR: tested
			return *data;
		}

		/**
		 * Ends the frame's draw after RenderUI: empties the accumulators and counts the frame.
		 */
		inline void End()
		{
			using func_t = decltype(&End);
			static REL::Relocation<func_t> func{ REL::VariantID(200894, 2318323, 0x284E950) };  // VR: checked
			return func();
		}

		using Interface3DPostRenderFunc_t = void(std::int32_t a_renderTarget);

		using OcclusionMapRenderFunc_t = void();

		/**
		 * Whether screen space reflections are drawn this frame: the setting, and what else allows them. FO4VR has no
		 * such global (address 0 there): it keeps the flag at 11C of the shader manager's state.
		 */
		[[nodiscard]] inline bool& GetScreenSpaceReflectionsEnabled()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(1020332, 2712499, 0) };  // VR: broken (VR has none)
			return *data;
		}

		/**
		 * The camera whose view decides what the frame draws. Begin sets it to the world's camera.
		 */
		[[nodiscard]] inline NiCamera*& GetVisCamera()
		{
			static REL::Relocation<NiCamera**> data{ REL::VariantID(81406, 2712878, 0x6885C88) };  // VR: tested
			return *data;
		}

		/**
		 * The world's camera of this frame.
		 */
		[[nodiscard]] inline NiCamera*& GetWorldCamera()
		{
			static REL::Relocation<NiCamera**> data{ REL::VariantID(1444212, 2712877, 0x6885C80) };  // VR: tested
			return *data;
		}

		/**
		 * The world's shadow scene node of this frame: Begin sets it to the first one of the shader manager's state.
		 */
		[[nodiscard]] inline ShadowSceneNode*& GetShadowSceneNode()
		{
			static REL::Relocation<ShadowSceneNode**> data{ REL::VariantID(879298, 2712857, 0x6885D40) };  // VR: tested
			return *data;
		}

		/**
		 * Whether the first person's body is drawn with the world's depth, not in a depth range of its own: Main sets it
		 * each frame from the player's graph.
		 */
		[[nodiscard]] inline bool& GetFirstPersonInWorld()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(34473, 2712889, 0x6885CD0) };  // VR: checked
			return *data;
		}

		/**
		 * Whether Begin sets the world camera's field of view each frame (GetWorldFOV): true but while VATS plays its
		 * scene.
		 */
		[[nodiscard]] inline bool& GetForceWorldFOV()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(1147607, 2677959, 0x391FDC1, 4784627) };  // VR: checked
			return *data;
		}

		/**
		 * The world camera's field of view in degrees, which Main sets each frame.
		 */
		[[nodiscard]] inline float& GetWorldFOV()
		{
			static REL::Relocation<float*> data{ REL::VariantID(703584, 2677956, 0x391FDB8, 4784624) };  // VR: checked
			return *data;
		}

		/**
		 * Where the first person's depth range starts, 0.
		 */
		[[nodiscard]] inline float& GetFirstPersonMinDepth()
		{
			static REL::Relocation<float*> data{ REL::VariantID(1098847, 2712858, 0x6885D48) };  // VR: checked
			return *data;
		}

		/**
		 * Where the first person's depth range ends: 0.01 when the first person is drawn in front of the world, 1 when it
		 * is in it.
		 */
		[[nodiscard]] inline float& GetFirstPersonMaxDepth()
		{
			static REL::Relocation<float*> data{ REL::VariantID(483683, 2677954, 0x391FDC8, 4784622) };  // VR: checked
			return *data;
		}

		/**
		 * Where the world's depth range starts: 0.01 when the first person is drawn in front of it, 0 when it is in it.
		 */
		[[nodiscard]] inline float& GetWorldMinDepth()
		{
			static REL::Relocation<float*> data{ REL::VariantID(417116, 2712859, 0x6885D4C) };  // VR: checked
			return *data;
		}

		/**
		 * Where the world's depth range ends, 1.
		 */
		[[nodiscard]] inline float& GetWorldMaxDepth()
		{
			static REL::Relocation<float*> data{ REL::VariantID(1384353, 2677955, 0x391FDCC, 4784623) };  // VR: tested
			return *data;
		}

		/**
		 * The culling group of the first person's objects.
		 */
		[[nodiscard]] inline BSCullingGroup& GetFirstPersonCullingGroup()
		{
			static REL::Relocation<BSCullingGroup*> data{ REL::VariantID(731482, 2677993, 0x6886150, 4784661) };  // VR: checked
			return *data;
		}

		/**
		 * The accumulator of the first person's objects.
		 */
		[[nodiscard]] inline NiPointer<BSShaderAccumulator>& GetFirstPersonAccumulator()
		{
			static REL::Relocation<NiPointer<BSShaderAccumulator>*> data{ REL::VariantID(1430301, 2712932, 0x6885DE0) };  // VR: checked
			return *data;
		}

		/**
		 * The accumulator RenderUI draws the 3D interface's scene with. FO4VR has another one 8 bytes before it.
		 */
		[[nodiscard]] inline NiPointer<BSShaderAccumulator>& GetUIAccumulator()
		{
			static REL::Relocation<NiPointer<BSShaderAccumulator>*> data{ REL::VariantID(726120, 2712936, 0x6885E08) };  // VR: checked
			return *data;
		}

		/**
		 * The sky's root, which Begin moves to the camera each frame. Main sets it.
		 */
		[[nodiscard]] inline NiNode*& GetSkyRoot()
		{
			static REL::Relocation<NiNode**> data{ REL::VariantID(393899, 2712865, 0x6885C00) };  // VR: tested
			return *data;
		}

		/**
		 * The other node Begin moves to the camera each frame and updates with the frame's time: the weather's effects.
		 * Main sets it.
		 */
		[[nodiscard]] inline NiNode*& GetWeatherRoot()
		{
			static REL::Relocation<NiNode**> data{ REL::VariantID(613500, 2712866, 0x6885C08) };  // VR: tested
			return *data;
		}

		/**
		 * The first person camera's position, which Main sets each frame. FO4VR has no such global (address 0 there):
		 * the code that reads it here takes a position for each eye from an object's array.
		 */
		[[nodiscard]] inline NiPoint3& GetFirstPersonCameraPosition()
		{
			static REL::Relocation<NiPoint3*> data{ REL::VariantID(1304276, 2712911, 0) };  // VR: broken (VR has none)
			return *data;
		}

		/**
		 * What SetInterface3DRenderFunc has set.
		 */
		[[nodiscard]] inline Interface3DRenderFunc_t*& GetInterface3DRenderFunc()
		{
			static REL::Relocation<Interface3DRenderFunc_t**> data{ REL::VariantID(912279, 2712900, 0x6885CF8) };  // VR: tested
			return *data;
		}

		/**
		 * The function RenderUI calls after the last image space effects, with the render target they were drawn to: the
		 * engine draws the 3D interface's text there.
		 */
		[[nodiscard]] inline Interface3DPostRenderFunc_t*& GetInterface3DPostRenderFunc()
		{
			static REL::Relocation<Interface3DPostRenderFunc_t**> data{ REL::VariantID(1131507, 2712901, 0x6885D00) };  // VR: tested
			return *data;
		}

		/**
		 * Sets what MainAccumulate calls once it has sorted the scene into its culling groups. The game sets an empty function of the
		 * landscape's, again each frame.
		 */
		inline void SetLandscapeCullFunc(LandscapeCullFunc_t* a_function)
		{
			using func_t = decltype(&SetLandscapeCullFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(1009268, 2318356, 0x284F040) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Sets what RenderPreUI calls last, with the world's camera: the game draws the masks of VATS there. On FO4VR that is after the
		 * submission thread is done, on the game thread again. The game sets its own again each frame.
		 */
		inline void SetVATSEffectRenderFunc(VATSEffectRenderFunc_t* a_function)
		{
			using func_t = decltype(&SetVATSEffectRenderFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(1448266, 2318357, 0x284F050) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Sets GetInterface3DPostRenderFunc: what draws the 3D interface after the last image space effects. The game sets its own again
		 * each frame.
		 */
		inline void SetInterface3DPostRenderFunc(Interface3DRenderFunc_t* a_function)
		{
			using func_t = decltype(&SetInterface3DPostRenderFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(743689, 2318359, 0x284F070) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Sets what adds objects to the first person's draw: Add1stPersonGeomToCuller hands it the list to add to. The game's own adds the
		 * temporary effects of the first person, and is set again each frame. Null adds nothing.
		 */
		inline void SetAdditional1stPersonFunc(Additional1stPersonFunc_t* a_function)
		{
			using func_t = decltype(&SetAdditional1stPersonFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(38485, 2318361, 0x284F090) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Sets what Forward calls to draw the lens flares. The game sets its own again each frame. FO4VR sets it too and never calls it.
		 */
		inline void SetLensFlareRenderFunc(LensFlareRenderFunc_t* a_function)
		{
			using func_t = decltype(&SetLensFlareRenderFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(477353, 2318362, 0x284F0A0) };  // VR: checked
			return func(a_function);
		}

		/**
		 * Sets GetOcclusionMapRenderFunc. The game sets its own again each frame.
		 */
		inline void SetOcclusionMapRenderFunc(OcclusionMapRenderFunc_t* a_function)
		{
			using func_t = decltype(&SetOcclusionMapRenderFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(916141, 2318363, 0x284F0B0) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Sets what FO4VR's Begin calls first: the game updates the headset's pose there. Begin goes on without one when it is null.
		 * With the scope up it is called for the scope's picture only. The game sets its own again each frame. The name is ours.
		 */
		inline void SetFrameStartFuncVR(FrameStartFuncVR_t* a_function)
		{
			using func_t = decltype(&SetFrameStartFuncVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x284F0C0) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Sets GetFinalRenderTarget. The game sets it each frame. The name is ours.
		 */
		inline void SetFinalRenderTarget(std::int32_t a_renderTarget)
		{
			using func_t = decltype(&SetFinalRenderTarget);
			static REL::Relocation<func_t> func{ REL::VariantID(52347, 2318343, 0x284EF20) };  // VR: tested
			return func(a_renderTarget);
		}

		/**
		 * What SetUpdateWaterFunc has set.
		 */
		[[nodiscard]] inline UpdateWaterFunc_t*& GetUpdateWaterFunc()
		{
			static REL::Relocation<UpdateWaterFunc_t**> data{ REL::VariantID(254226, 2712897, 0x6885CE0) };  // VR: tested
			return *data;
		}

		/**
		 * What SetLandscapeCullFunc has set.
		 */
		[[nodiscard]] inline LandscapeCullFunc_t*& GetLandscapeCullFunc()
		{
			static REL::Relocation<LandscapeCullFunc_t**> data{ REL::VariantID(473367, 2712898, 0x6885CE8) };  // VR: tested
			return *data;
		}

		/**
		 * What SetVATSEffectRenderFunc has set.
		 */
		[[nodiscard]] inline VATSEffectRenderFunc_t*& GetVATSEffectRenderFunc()
		{
			static REL::Relocation<VATSEffectRenderFunc_t**> data{ REL::VariantID(693228, 2712899, 0x6885CF0) };  // VR: tested
			return *data;
		}

		/**
		 * What SetCompanionLocalMapRenderFunc has set. RenderUI calls it after the first image space effects.
		 */
		[[nodiscard]] inline CompanionLocalMapRenderFunc_t*& GetCompanionLocalMapRenderFunc()
		{
			static REL::Relocation<CompanionLocalMapRenderFunc_t**> data{ REL::VariantID(1350784, 2712902, 0x6885D08) };  // VR: tested
			return *data;
		}

		/**
		 * What SetAdditional1stPersonFunc has set.
		 */
		[[nodiscard]] inline Additional1stPersonFunc_t*& GetAdditional1stPersonFunc()
		{
			static REL::Relocation<Additional1stPersonFunc_t**> data{ REL::VariantID(1570634, 2712903, 0x6885D10) };  // VR: tested
			return *data;
		}

		/**
		 * What SetLensFlareRenderFunc has set.
		 */
		[[nodiscard]] inline LensFlareRenderFunc_t*& GetLensFlareRenderFunc()
		{
			static REL::Relocation<LensFlareRenderFunc_t**> data{ REL::VariantID(207644, 2712904, 0x6885D20) };  // VR: checked
			return *data;
		}

		/**
		 * What SetFrameStartFuncVR has set.
		 */
		[[nodiscard]] inline FrameStartFuncVR_t*& GetFrameStartFuncVR()
		{
			static REL::Relocation<FrameStartFuncVR_t**> data{ REL::VariantID(0, 0, 0x6885D18) };  // VR: tested
			return *data;
		}

		/**
		 * The render target the last image space effects draw to, and what GetInterface3DPostRenderFunc is given: 4 for the headset's
		 * picture on FO4VR. The name is ours.
		 */
		[[nodiscard]] inline std::int32_t& GetFinalRenderTarget()
		{
			static REL::Relocation<std::int32_t*> data{ REL::VariantID(1178284, 2712885, 0x6885CB4) };  // VR: tested
			return *data;
		}

		/**
		 * Draws NVIDIA's ambient occlusion, which RenderPreUI does after ImagespaceSAO with GetHBAOEnabled. FO4VR has none.
		 */
		inline void NvidiaHBAO()
		{
			using func_t = decltype(&NvidiaHBAO);
			static REL::Relocation<func_t> func{ REL::VariantID(253972, 2318304, 0) };  // VR: broken (VR has none)
			return func();
		}

		/**
		 * Which way the light on a decal goes: a unit vector from the nearest light with a shadow that reaches it. It looks through the first
		 * 8 lights of the object the decal is on, from the object's place, or without an object the scene's lights with a shadow, from the
		 * decal's. The sun's direction where the scene is lit by the sun alone, a fixed one where no such light reaches it.
		 */
		[[nodiscard]] inline NiPoint3 GetWorldLightDirForDecal(const BSDeferredDecal::BSDFDecal* a_decal)
		{
			using func_t = decltype(&GetWorldLightDirForDecal);
			static REL::Relocation<func_t> func{ REL::VariantID(437113, 2318398, 0x28459A0) };  // VR: checked
			return func(a_decal);
		}

		/**
		 * FO4VR's bits of the sun shadow's cascades that are drawn this frame. RenderPreUI sets them, from the shadow
		 * distance.
		 */
		[[nodiscard]] inline std::uint32_t& GetSunCascadeMaskVR()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(0, 0, 0x6885CC4) };  // VR: checked
			return *data;
		}

		/**
		 * FO4VR's objects MainAccumulate gave the first culling process, kept until DeferredLightsImpl ends.
		 */
		[[nodiscard]] inline BSTArray<NiPointer<NiAVObject>>& GetKeptObjectsVR()
		{
			static REL::Relocation<BSTArray<NiPointer<NiAVObject>>*> data{ REL::VariantID(0, 0, 0x6886450) };  // VR: checked
			return *data;
		}

		/**
		 * The same of the second culling process.
		 */
		[[nodiscard]] inline BSTArray<NiPointer<NiAVObject>>& GetKeptObjects2VR()
		{
			static REL::Relocation<BSTArray<NiPointer<NiAVObject>>*> data{ REL::VariantID(0, 0, 0x6886468) };  // VR: checked
			return *data;
		}

		/**
		 * The same of the first culling process' later pass.
		 */
		[[nodiscard]] inline BSTArray<NiPointer<NiAVObject>>& GetKeptLateObjectsVR()
		{
			static REL::Relocation<BSTArray<NiPointer<NiAVObject>>*> data{ REL::VariantID(0, 0, 0x6886480) };  // VR: checked
			return *data;
		}

		/**
		 * What RenderPreUI calls between MainAccumulate and MainRenderSetup to draw the precipitation map. Main sets it
		 * each frame, to Precipitation::RenderOcclusionMap.
		 */
		[[nodiscard]] inline OcclusionMapRenderFunc_t*& GetOcclusionMapRenderFunc()
		{
			static REL::Relocation<OcclusionMapRenderFunc_t**> data{ REL::VariantID(426737, 2712905, 0x6885D28) };  // VR: tested
			return *data;
		}

		/**
		 * FO4VR's shadow distance up to which the sun's shadow has two cascades and not four, 3000.
		 */
		[[nodiscard]] inline float& GetTwoCascadeShadowDistanceVR()
		{
			static REL::Relocation<float*> data{ REL::VariantID(0, 0, 0x3924808) };  // VR: checked
			return *data;
		}

		/**
		 * FO4VR's pass the sun's light is added to the deferred lighting with. DeferredLightsImpl makes it anew when the
		 * light has changed.
		 */
		[[nodiscard]] inline BSRenderPass& GetSunLightPassVR()
		{
			static REL::Relocation<BSRenderPass*> data{ REL::VariantID(0, 0, 0x6886758) };  // VR: checked
			return *data;
		}

		/**
		 * Starts the culling of the sun's shadow map as the frame's draw is set up, when the culling runs in batches.
		 * The name is ours.
		 */
		inline void PrepareSunShadow()
		{
			using func_t = decltype(&PrepareSunShadow);
			static REL::Relocation<func_t> func{ REL::VariantID(432406, 2318297, 0) };  // VR: broken (one argument more there)
			return func();
		}

		/**
		 * FO4VR's PrepareSunShadow.
		 */
		inline void PrepareSunShadowVR(std::uint32_t a_unk1)
		{
			using func_t = decltype(&PrepareSunShadowVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x28440C0) };  // VR: checked
			return func(a_unk1);
		}

		/**
		 * What FO4VR's DrawSunLight takes: at least 0x3D2 bytes, more than a SceneRenderState. Not known any further, so
		 * only one the engine made can be passed. The name is ours.
		 */
		struct SunLightState;

		/**
		 * The job that adds the sun's light to the deferred lighting's target. It works on a copy of part of a_state.
		 * FO4VR only; the name is ours.
		 */
		inline void DrawSunLight(const SunLightState& a_state)
		{
			using func_t = decltype(&DrawSunLight);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2849990) };  // VR: checked
			return func(a_state);
		}

		/**
		 * Adds a deferred decal to the frame's list, in the order of its textures, when the room or the shape it is on
		 * is visible. In the engine a visitor of all decals; the name is ours.
		 */
		[[nodiscard]] inline std::uint32_t AddVisibleDecal(void* a_query, BSDeferredDecal::BSDFDecal* a_decal)
		{
			using func_t = decltype(&AddVisibleDecal);
			static REL::Relocation<func_t> func{ REL::VariantID(165434, 2318386, 0x2846B10) };  // VR: tested
			return func(a_query, a_decal);
		}

		/**
		 * Draws the frame's deferred decals, as boxes, those with the same textures at once. a_decals comes sorted
		 * from AddVisibleDecal, with the number of such groups.
		 */
		inline void RenderDeferredDecals(BSScrapArray<BSDeferredDecal::BSDFDecal*>& a_decals, std::uint32_t a_groupCount, bool a_editor)
		{
			using func_t = decltype(&RenderDeferredDecals);
			static REL::Relocation<func_t> func{ REL::VariantID(223495, 2318310, 0x2845CC0) };  // VR: tested
			return func(a_decals, a_groupCount, a_editor);
		}

		/**
		 * Takes the shadow maps back that SetSunShadowFocusTarget has given, from all their objects. Main calls it each frame.
		 * The name is ours. RENAMED: was ClearDrawnMarks.
		 */
		inline void ClearSunShadowFocusTargets()
		{
			using func_t = decltype(&ClearSunShadowFocusTargets);
			static REL::Relocation<func_t> func{ REL::VariantID(1248183, 2318369, 0x284F210) };  // VR: checked
			return func();
		}

		/**
		 * Sets GetFirstPersonInWorld: whether the first person's body is drawn with the world's depth. Main calls it
		 * each frame.
		 */
		inline void SetFirstPersonInWorld(bool a_inWorld)
		{
			using func_t = decltype(&SetFirstPersonInWorld);
			static REL::Relocation<func_t> func{ REL::VariantID(664162, 2318348, 0x284EF70) };  // VR: checked
			return func(a_inWorld);
		}

		/**
		 * Adds the first person's body to its culling group. FO4VR has the function, but draws the hands with the
		 * world.
		 */
		inline void Add1stPersonGeomToCuller()
		{
			using func_t = decltype(&Add1stPersonGeomToCuller);
			static REL::Relocation<func_t> func{ REL::VariantID(414086, 2318290, 0x2842BC0) };  // VR: checked
			return func();
		}

		/**
		 * Starts the frame's occlusion queries in the precomputed visibility: the camera's and the shadow maps'.
		 */
		inline void DoUmbraQuery()
		{
			using func_t = decltype(&DoUmbraQuery);
			static REL::Relocation<func_t> func{ REL::VariantID(1264353, 2318291, 0x2842E60) };  // VR: checked
			return func();
		}

		/**
		 * Moves the first person's body and camera to the origin for its own pass, where numbers are more exact.
		 */
		inline void Move1stPersonToOrigin()
		{
			using func_t = decltype(&Move1stPersonToOrigin);
			static REL::Relocation<func_t> func{ REL::VariantID(76526, 2318293, 0x2843A70) };  // VR: checked
			return func();
		}

		/**
		 * Draws the opaque objects as wires, for the console's twf.
		 */
		inline void OpaqueWireframe()
		{
			using func_t = decltype(&OpaqueWireframe);
			static REL::Relocation<func_t> func{ REL::VariantID(1268987, 2318299, 0x2844620) };  // VR: checked
			return func();
		}

		/**
		 * Collects the scene's objects into the groups the frame is culled in: those that cast no shadow, those the
		 * precomputed visibility tests, and one group for each room and portal the camera sees.
		 */
		inline void BuildSceneLists(BSCullingProcess* a_process, BSCullingGroup& a_group, BSCullingGroup& a_noShadowGroup, BSCullingGroup& a_occlusionGroup, BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<0x10>>& a_roomGroups, bool a_excludeRooms)
		{
			using func_t = decltype(&BuildSceneLists);
			static REL::Relocation<func_t> func{ REL::VariantID(1138818, 2318289, 0x2841BE0) };  // VR: checked
			return func(a_process, a_group, a_noShadowGroup, a_occlusionGroup, a_roomGroups, a_excludeRooms);
		}

		/**
		 * Whether the frame draws NVIDIA's HBAO in place of the game's own ambient occlusion: bEnable:NVHBAO while the game runs. The
		 * Interface's 3D is drawn with it off. FO4VR has none.
		 */
		[[nodiscard]] inline bool& GetHBAOEnabled()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(713655, 2666641, 0) };  // VR: broken (VR has none)
			return *data;
		}

		/**
		 * Whether the ambient occlusion's shaders run beside the frame's other work. The Interface's 3D is drawn with it off. FO4VR has
		 * none.
		 */
		[[nodiscard]] inline bool& GetAsyncAOEnabled()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(1194431, 2712999, 0) };  // VR: broken (VR has none)
			return *data;
		}

		/**
		 * The culling group the sun's shadows are gathered with: what BSShadowDirectionalLight::AccumulateFromLists is given.
		 */
		[[nodiscard]] inline BSCullingGroup* GetSunShadowCullingGroup()
		{
			static REL::Relocation<BSCullingGroup*> data{ REL::RelocationID(1117782, 2677980, 1117782, 4784648) };  // VR: tested
			return data.get();
		}
	}

	/**
	 * Draws the distant objects many of which look the same, by instances.
	 */
	class BSDistantObjectInstanceRenderer
	{
	public:
		/**
		 * One kind of object: its handle, its shape and the blocks of its instances. 0x28 bytes.
		 */
		struct InstancedGeometry;

		/**
		 * The renderer, made at its first use.
		 */
		[[nodiscard]] static BSDistantObjectInstanceRenderer* QInstance()
		{
			using func_t = decltype(&BSDistantObjectInstanceRenderer::QInstance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1094113, 2194712) };  // VR: checked
			return func();
		}

		/**
		 * Draws the instances. FO4VR's is RenderVR.
		 */
		void Render()
		{
			using func_t = decltype(&BSDistantObjectInstanceRenderer::Render);
			static REL::Relocation<func_t> func{ REL::VariantID(148163, 2317917, 0) };  // VR: broken (one argument more there)
			return func(this);
		}

		/**
		 * FO4VR's Render, with the scene's render state.
		 */
		void RenderVR(BSShaderUtil::SceneRenderState* a_state)
		{
			using func_t = decltype(&BSDistantObjectInstanceRenderer::RenderVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x28273E0) };  // VR: checked
			return func(this, a_state);
		}

		// members
		BSTArray<InstancedGeometry> objectTypes;    // 00
		std::uint32_t               nextHandle;     // 18
		BSRenderPass*               pass;           // 20
		BSShaderMaterial*           material;       // 28
		std::uint32_t               geometryCount;  // 30
		NiPoint3                    worldOffset;    // 34
		NiMatrix3                   worldRotate;    // 40
		bool                        enabled;        // 70
	};
	static_assert(sizeof(BSDistantObjectInstanceRenderer) == 0x80);
}
