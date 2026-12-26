#pragma once

#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSFadeNode;
	class BSCullingProcess;
	class BSGeometryListCullingProcess;
	class BSShaderAccumulator;
	class NiAVObject;
	class NiCamera;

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
		 * Gives an object a shadow map of the sun of its own, or takes it back. False when none is left
		 * (iMaxFocusShadows:Display); FO4VR allows none unless bVrAllowFocusShadows:VRDisplay is on.
		 */
		[[nodiscard]] inline bool SetSunShadowFocusTarget(BSFadeNode* a_node, bool a_focus)
		{
			using func_t = decltype(&SetSunShadowFocusTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1434230, 2318368) };  // VR: tested
			return func(a_node, a_focus);
		}

		// The stages of the frame's draw, in the order RenderPreUI runs them. Each is for the frame's own draw only: hook one to
		// draw before or after it. On FO4VR a stage records most of its commands, which run later in the frame: a draw made
		// right after the stage comes before what the stage recorded.
		using UpdateWaterFunc_t = void(BSGeometryListCullingProcess*);
		using Interface3DRenderFunc_t = void(std::int32_t a_renderTarget);
		using CompanionLocalMapRenderFunc_t = void();

		/**
		 * Prepares the frame before its stages: the cameras' updates and frusta, the clear colour and the TAA jitter.
		 */
		inline void Begin()
		{
			using func_t = decltype(&Begin);
			static REL::Relocation<func_t> func{ REL::VariantID(502840, 2318286, 0x2841530) };  // VR: tested
			return func();
		}

		/**
		 * Every stage below, in this order: the world without the menus.
		 */
		inline void RenderPreUI()
		{
			using func_t = decltype(&RenderPreUI);
			static REL::Relocation<func_t> func{ REL::VariantID(984743, 2318321, 0x284E9E0) };  // VR: tested
			return func();
		}

		/**
		 * Updates the lights of the scene for the frame.
		 */
		inline void LightUpdate()
		{
			using func_t = decltype(&LightUpdate);
			static REL::Relocation<func_t> func{ REL::VariantID(102390, 2318287, 0x2841A30) };  // VR: tested
			return func();
		}

		/**
		 * Culls the world and sorts what the camera sees into the accumulators.
		 */
		inline void MainAccumulate()
		{
			using func_t = decltype(&MainAccumulate);
			static REL::Relocation<func_t> func{ REL::VariantID(718911, 2318292, 0x28430A0) };  // VR: tested
			return func();
		}

		/**
		 * Sets the G-buffer's targets and the camera's constants.
		 */
		inline void MainRenderSetup()
		{
			using func_t = decltype(&MainRenderSetup);
			static REL::Relocation<func_t> func{ REL::VariantID(339369, 2318298, 0x2844180) };  // VR: tested
			return func();
		}

		/**
		 * Draws the opaque geometry into the G-buffer, the first-person geometry too.
		 */
		inline void DeferredPrePass()
		{
			using func_t = decltype(&DeferredPrePass);
			static REL::Relocation<func_t> func{ REL::VariantID(56596, 2318301, 0x2844B60) };  // VR: tested
			return func();
		}

		/**
		 * Draws the scene's screen-space decals (ShadowSceneNode::decals) into the G-buffer.
		 */
		inline void DeferredDecals()
		{
			using func_t = decltype(&DeferredDecals);
			static REL::Relocation<func_t> func{ REL::VariantID(631771, 2318311, 0x28467F0) };  // VR: tested
			return func();
		}

		/**
		 * Draws the ambient occlusion. On FO4VR the recorded commands call it.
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
			static REL::Relocation<func_t> func{ REL::VariantID(1108521, 2318312, 0x2846D60) };  // VR: tested
			return func();
		}

		/**
		 * Puts the G-buffer and the light together into the scene's colour.
		 */
		inline void DeferredComposite()
		{
			using func_t = decltype(&DeferredComposite);
			static REL::Relocation<func_t> func{ REL::VariantID(728427, 2318313, 0x284BD00) };  // VR: tested
			return func();
		}

		/**
		 * Draws what isn't deferred: the sky, water, effects and transparent geometry.
		 */
		inline void Forward()
		{
			using func_t = decltype(&Forward);
			static REL::Relocation<func_t> func{ REL::VariantID(656535, 2318315, 0x284D680) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::VariantID(1572250, 2318316, 0x284E060) };  // VR: tested
			return func();
		}

		/**
		 * Sets what the draw calls to update the water before it culls. The game sets its own again each frame.
		 */
		inline void SetUpdateWaterFunc(UpdateWaterFunc_t* a_function)
		{
			using func_t = decltype(&SetUpdateWaterFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(570869, 2318355, 0x284F030) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Sets what draws the 3D interface (Interface3D::Renderer) onto a render target before the last image space effects. The
		 * game sets its own again each frame.
		 */
		inline void SetInterface3DRenderFunc(Interface3DRenderFunc_t* a_function)
		{
			using func_t = decltype(&SetInterface3DRenderFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(304631, 2318358, 0x284F070) };  // VR: tested
			return func(a_function);
		}

		/**
		 * Sets what draws the companion app's local map in the frame. The game sets its own again each frame.
		 */
		inline void SetCompanionLocalMapRenderFunc(CompanionLocalMapRenderFunc_t* a_function)
		{
			using func_t = decltype(&SetCompanionLocalMapRenderFunc);
			static REL::Relocation<func_t> func{ REL::VariantID(1182240, 2318360, 0x284F090) };  // VR: tested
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
			static REL::Relocation<bool*> data{ REL::VariantID(1327954, 2677855, 0x391B168, 4784523) };  // VR: tested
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
			static REL::Relocation<NiCamera**> data{ REL::VariantID(300623, 2712879, 0x6885C90) };  // VR: checked
			return *data;
		}

		/**
		 * Ends the frame's draw after RenderUI: empties the accumulators and counts the frame.
		 */
		inline void End()
		{
			using func_t = decltype(&End);
			static REL::Relocation<func_t> func{ REL::VariantID(200894, 2318320, 0x284E950) };  // VR: checked
			return func();
		}
	}
}
