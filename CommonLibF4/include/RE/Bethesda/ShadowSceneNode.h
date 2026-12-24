#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSCullingProcess;
	class BSLight;
	class BSShadowLight;
	class BSPortalGraph;

	/**
	 * The root of a scene that has lights and shadows: BSShaderManager::State keeps one per scene graph
	 * (eSceneGraphEnum). Only the arrays, locks and the layout's size are mapped.
	 */
	class __declspec(novtable) ShadowSceneNode :
		public NiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::ShadowSceneNode };
		static constexpr auto VTABLE{ VTABLE::ShadowSceneNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::ShadowSceneNode };

		/**
		 * The engine's ProcessQueuedLights (the 1.11.x PDB's name): the culling process calls it while it culls the
		 * scene, so it is for that thread only.
		 */
		void ProcessQueuedLights(BSCullingProcess* a_culler)
		{
			using func_t = decltype(&ShadowSceneNode::ProcessQueuedLights);
			static REL::Relocation<func_t> func{ REL::RelocationID(1369106, 2317467) };  // VR: tested
			return func(this, a_culler);
		}

		/**
		 * The engine's UpdateLightList (the 1.11.x PDB's name), called from culling like ProcessQueuedLights: for that
		 * thread only.
		 */
		void UpdateLightList(BSTArray<NiPointer<BSLight>>& a_lights, BSCullingProcess* a_culler)
		{
			using func_t = decltype(&ShadowSceneNode::UpdateLightList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1479977, 2317500) };  // VR: tested
			return func(this, a_lights, a_culler);
		}

		/**
		 * Sets the portal graph the scene culls with; takes the lock at unk1D0 and walks the array at unk1A0.
		 */
		void SetPortalGraph(BSPortalGraph* a_graph)
		{
			using func_t = decltype(&ShadowSceneNode::SetPortalGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(152805, 2317496) };  // VR: tested
			return func(this, a_graph);
		}

		/**
		* The light at an index of unk158 (no bounds check: the caller keeps the index below its size). ProcessQueuedLights
		* files the lights that cast no shadow there and the shadow lights in unk170. The name is ours.
		*/
		[[nodiscard]] BSLight* GetNonShadowLight(std::uint32_t a_index) const
		{
			using func_t = decltype(&ShadowSceneNode::GetNonShadowLight);
			static REL::Relocation<func_t> func{ REL::VariantID(749020, 2317482, 0x27EC150) };  // VR: checked
			return func(this, a_index);
		}

		// members (flat offsets; FO4VR's are 0x40 higher, the constructor's stores up to 2F4 prove it)
		std::uint64_t   unk140;        // 140
		std::uint64_t   unk148;        // 148
		std::uint64_t   unk150;        // 150
		BSTArray<void*> unk158;        // 158 - True Scopes loops over its size (168) for the shadowed lights
		BSTArray<void*> unk170;        // 170 - True Scopes loops over its size (180) for the queued lights
		BSTArray<void*> unk188;        // 188
		BSTArray<void*> unk1A0;        // 1A0 - SetPortalGraph walks it under unk1D0
		BSTArray<void*> unk1B8;        // 1B8
		BSSpinLock      unk1D0;        // 1D0
		BSTArray<void*> unk1D8;        // 1D8 - True Scopes reads its decals here
		std::uint32_t   unk1F0[2];     // 1F0 - True Scopes takes it as the decals' spin lock
		std::uint64_t   unk1F8;        // 1F8
		std::uint64_t   unk200;        // 200
		std::uint64_t   unk208;        // 208 - True Scopes reads the sun's light here
		std::uint64_t   unk210;        // 210
		std::uint64_t   unk218;        // 218
		std::uint32_t   unk220;        // 220
		std::uint8_t    unk224;        // 224
		std::uint8_t    unk225;        // 225
		std::uint16_t   unk226;        // 226
		std::uint8_t    unk228;        // 228
		std::uint64_t   unk230;        // 230
		std::uint64_t   unk238;        // 238
		BSTArray<void*> unk240;        // 240
		std::uint32_t   unk258;        // 258
		std::byte       unk25C[0x98];  // 25C
		std::uint32_t   unk2F4;        // 2F4
		std::byte       unk2F8[0x38];  // 2F8 - FO4VR keeps other fields here (its 338..36F)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ShadowSceneNode) == 0x370);
#else
	static_assert(sizeof(ShadowSceneNode) == 0x330);
#endif
	static_assert(offsetof(ShadowSceneNode, unk158) == (sizeof(NiNode) + 0x18));
	static_assert(offsetof(ShadowSceneNode, unk240) == (sizeof(NiNode) + 0x100));
}
