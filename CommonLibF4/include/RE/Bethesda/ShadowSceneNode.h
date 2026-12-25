#pragma once

#include "RE/Bethesda/BSLight.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSFadeNode;
	class BSCullingProcess;
	class BSLight;
	class BSShadowLight;
	class BSPortalGraph;
	class BSShadowDirectionalLight;
	class NiDirectionalLight;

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

		/**
		 * The engine's AddLight(BSLight*): queues a scene light the caller made, for the next ProcessQueuedLights to file. The
		 * queue holds a reference.
		 */
		void AddSceneLight(BSLight* a_light)
		{
			using func_t = decltype(&ShadowSceneNode::AddSceneLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(867668, 2317458) };  // VR: checked
			return func(this, a_light);
		}

		/**
		 * Files a queued light in the list its kind belongs to. The caller holds lightLock, as ProcessQueuedLights does.
		 */
		void AddQueuedLight(BSLight* a_light)
		{
			using func_t = decltype(&ShadowSceneNode::AddQueuedLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1385930, 2317459) };  // VR: checked
			return func(this, a_light);
		}

		/**
		 * Puts a light on the objects it reaches, or finds a shadow light's casters. Skips one whose NiLight is culled or dark.
		 */
		void UpdateQueuedLight(BSLight* a_light)
		{
			using func_t = decltype(&ShadowSceneNode::UpdateQueuedLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(222957, 2317472) };  // VR: checked
			return func(this, a_light);
		}

		/**
		 * Takes a light out of the scene's lists at once. The caller holds lightLock, as ProcessQueuedLights does.
		 */
		void RemoveQueuedLight(const NiPointer<BSLight>& a_light)
		{
			using func_t = decltype(&ShadowSceneNode::RemoveQueuedLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(160251, 2317465) };  // VR: checked
			return func(this, a_light);
		}

		/**
		 * The scene light around a_light, null when the scene has none.
		 */
		[[nodiscard]] BSLight* GetLight(const NiLight* a_light)
		{
			using func_t = decltype(&ShadowSceneNode::GetLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(935231, 2317480) };  // VR: checked
			return func(this, a_light);
		}

		/**
		 * The scene light around a_light that still waits in queuedLightAdditions, else null.
		 */
		[[nodiscard]] BSLight* GetQueuedLight(const NiLight* a_light)
		{
			using func_t = decltype(&ShadowSceneNode::GetQueuedLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(137234, 2317481) };  // VR: checked
			return func(this, a_light);
		}

		/**
		 * Queues the removal of every light in the scene's three lists. The sun isn't in them.
		 */
		void RemoveAllLights()
		{
			using func_t = decltype(&ShadowSceneNode::RemoveAllLights);
			static REL::Relocation<func_t> func{ REL::RelocationID(1127685, 2317470) };  // VR: checked
			return func(this);
		}

		/**
		 * Replaces unk200, the light the clouds are lit with, with a new BSLight around a_light.
		 */
		void SetCloudSunLight(NiDirectionalLight* a_light)
		{
			using func_t = decltype(&ShadowSceneNode::SetCloudSunLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1574480, 2317478) };  // VR: checked
			return func(this, a_light);
		}

		/**
		 * Clears an object's render passes and takes it out of the lights that light it. a_fromPortalGraph: also out of the
		 * portal graph's always rendered objects, at once or queued (a_immediate).
		 */
		void RemoveObject(BSFadeNode* a_object, bool a_fromPortalGraph, bool a_immediate)
		{
			using func_t = decltype(&ShadowSceneNode::RemoveObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1286835, 2317471) };  // VR: checked
			return func(this, a_object, a_fromPortalGraph, a_immediate);
		}

		/**
		 * Adds a screen-space decal to decals, under decalLock.
		 */
		void AddDecal(BSDeferredDecal::BSDFDecal* a_decal)
		{
			using func_t = decltype(&ShadowSceneNode::AddDecal);
			static REL::Relocation<func_t> func{ REL::RelocationID(228988, 2317460) };  // VR: checked
			return func(this, a_decal);
		}

		/**
		 * Takes a screen-space decal out of decals, under decalLock.
		 */
		void RemoveDecal(BSDeferredDecal::BSDFDecal* a_decal)
		{
			using func_t = decltype(&ShadowSceneNode::RemoveDecal);
			static REL::Relocation<func_t> func{ REL::RelocationID(42224, 2317461) };  // VR: checked
			return func(this, a_decal);
		}

		/**
		 * ProcessQueuedLights on the scene node of every scene graph, for the culling thread only.
		 */
		static void ProcessAllQueuedLights(BSCullingProcess* a_culler)
		{
			using func_t = decltype(&ShadowSceneNode::ProcessAllQueuedLights);
			static REL::Relocation<func_t> func{ REL::VariantID(1421093, 2317469, 0x27EAE30) };  // VR: checked
			return func(a_culler);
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

		/**
		 * Makes a scene light without shadows for a_light and queues it. RemoveLight takes it out again. Keep a reference
		 * to a_light: the scene drops a light that nothing else holds, and a second one around the same a_light.
		 */
		[[nodiscard]] BSLight* AddLight(NiLight* a_light, bool a_dynamic)
		{
			using func_t = decltype(&ShadowSceneNode::AddLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1029787, 2317456) };  // VR: tested
			return func(this, a_light, a_dynamic);
		}

		/**
		 * Queues the removal of the scene light around a_light.
		 */
		void RemoveLight(NiLight* a_light)
		{
			using func_t = void (ShadowSceneNode::*)(NiLight*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1158402, 2317463) };  // VR: tested
			return func(this, a_light);
		}

		/**
		 * Queues the removal of a scene light.
		 */
		void RemoveLight(const NiPointer<BSLight>& a_light)
		{
			using func_t = void (ShadowSceneNode::*)(const NiPointer<BSLight>&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1410391, 2317464) };  // VR: tested
			return func(this, a_light);
		}

		/**
		 * Replaces sunLight with a new BSLight around a_light.
		 */
		void SetSunLight(NiDirectionalLight* a_light)
		{
			using func_t = decltype(&ShadowSceneNode::SetSunLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(803964, 2317477) };  // VR: tested
			return func(this, a_light);
		}

		/**
		 * The luminance of the scene's lights but a_excluded at a point: returns their sum, adds how many reach it to
		 * a_count and gives the ambient's and the sun's. a_shadowLights is a bit field that picks the shadow lights by
		 * index (data at +8, size at +10); null takes them all.
		 */
		[[nodiscard]] float GetLuminanceAtPoint(const NiPoint3& a_point, std::uint32_t& a_count, float& a_ambient, float& a_directional, const NiLight* a_excluded, const void* a_shadowLights)
		{
			using func_t = decltype(&ShadowSceneNode::GetLuminanceAtPoint);
			static REL::Relocation<func_t> func{ REL::VariantID(216861, 2317485, 0x27EC1B0) };  // VR: tested
			return func(this, a_point, a_count, a_ambient, a_directional, a_excluded, a_shadowLights);
		}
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
