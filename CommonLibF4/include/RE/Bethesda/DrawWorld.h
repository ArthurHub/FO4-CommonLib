#pragma once

#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1154650, 2318371) };  // VR: checked
			return func();
		}

		inline void SetDoTiledLighting(bool a_enabled)
		{
			using func_t = decltype(&SetDoTiledLighting);
			static REL::Relocation<func_t> func{ REL::VariantID(716351, 2318370, 0x284F270) };  // VR: checked
			return func(a_enabled);
		}
	}
}
