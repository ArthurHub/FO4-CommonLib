#pragma once

#include "RE/Bethesda/BSLight.h"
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
	class BSShadowDirectionalLight;

	namespace BSDeferredDecal
	{
		struct BSDFDecal;
	}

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
		 * thread only. Returns how many of the lights light the scene in this frame.
		 */
		std::uint32_t UpdateLightList(BSTArray<NiPointer<BSLight>>& a_lights, BSCullingProcess* a_culler)
		{
			using func_t = decltype(&ShadowSceneNode::UpdateLightList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1479977, 2317500) };  // VR: tested
			return func(this, a_lights, a_culler);
		}

		/**
		 * Sets the portal graph the scene culls with; under lightLock it empties both light queues.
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
			static REL::Relocation<func_t> func{ REL::VariantID(749020, 2317482, 0x27EC150) };  // VR: tested
			return func(this, a_index);
		}

		// members (flat offsets; FO4VR's are 0x40 higher, the constructor's stores up to 2F4 prove it)
		std::uint64_t unk140;  // 140
		std::uint64_t unk148;  // 148
		std::uint64_t unk150;  // 150
		// ProcessQueuedLights moves each queued light into one of the next three lists: shadowLights when
		// IsShadowLight(), else specialLights when the light's byte at 171 is set, else nonShadowLights.
		BSTArray<NiPointer<BSLight>>                    nonShadowLights;          // 158
		BSTArray<NiPointer<BSLight>>                    shadowLights;             // 170
		BSTArray<NiPointer<BSLight>>                    specialLights;            // 188
		BSTArray<NiPointer<BSLight>>                    queuedLightAdditions;     // 1A0
		BSTArray<NiPointer<BSLight>>                    queuedLightRemovals;      // 1B8
		BSSpinLock                                      lightLock;                // 1D0 - guards the two queues
		BSTArray<NiPointer<BSDeferredDecal::BSDFDecal>> decals;                   // 1D8 - a screen-space decal adds itself on load, removes itself on destruction
		BSNonReentrantSpinLock                          decalLock;                // 1F0
		std::uint32_t                                   unk1F4;                   // 1F4
		BSLight*                                        sunLight;                 // 1F8 - owned: a BSLight around a directional NiLight
		BSLight*                                        unk200;                   // 200 - owned, set the same way as sunLight
		BSShadowDirectionalLight*                       directionalShadowLight;   // 208 - owned: gets sunLight's NiLight too
		BSLight*                                        unk210;                   // 210 - owned, set the same way as sunLight
		std::uint64_t                                   unk218;                   // 218
		std::uint32_t                                   unk220;                   // 220
		std::uint8_t                                    sceneIndex;               // 224 - its index in BSShaderManager::State::shadowSceneNode
		bool                                            suppressLightListUpdate;  // 225 - ProcessQueuedLights skips UpdateLightList while set
		std::uint16_t                                   unk226;                   // 226
		std::uint8_t                                    unk228;                   // 228
		std::uint64_t                                   unk230;                   // 230
		BSPortalGraph*                                  portalGraph;              // 238 - see SetPortalGraph
		BSTArray<void*>                                 unk240;                   // 240
		std::uint32_t                                   unk258;                   // 258
		std::byte                                       unk25C[0x98];             // 25C
		std::uint32_t                                   unk2F4;                   // 2F4
		std::byte                                       unk2F8[0x38];             // 2F8 - FO4VR keeps other fields here (its 338..36F)
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ShadowSceneNode) == 0x370);
#else
	static_assert(sizeof(ShadowSceneNode) == 0x330);
#endif
	static_assert(offsetof(ShadowSceneNode, nonShadowLights) == (sizeof(NiNode) + 0x18));
	static_assert(offsetof(ShadowSceneNode, queuedLightAdditions) == (sizeof(NiNode) + 0x60));
	static_assert(offsetof(ShadowSceneNode, lightLock) == (sizeof(NiNode) + 0x90));
	static_assert(offsetof(ShadowSceneNode, decals) == (sizeof(NiNode) + 0x98));
	static_assert(offsetof(ShadowSceneNode, decalLock) == (sizeof(NiNode) + 0xB0));
	static_assert(offsetof(ShadowSceneNode, sunLight) == (sizeof(NiNode) + 0xB8));
	static_assert(offsetof(ShadowSceneNode, directionalShadowLight) == (sizeof(NiNode) + 0xC8));
	static_assert(offsetof(ShadowSceneNode, sceneIndex) == (sizeof(NiNode) + 0xE4));
	static_assert(offsetof(ShadowSceneNode, portalGraph) == (sizeof(NiNode) + 0xF8));
	static_assert(offsetof(ShadowSceneNode, unk240) == (sizeof(NiNode) + 0x100));
}
