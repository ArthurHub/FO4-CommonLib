#pragma once

#include "RE/Bethesda/BSLight.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSFogProperty;

	class BSPortal;
	class NiFrustumPlanes;
	class BSMultiBoundRoom;
	struct BSCompoundFrustum;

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
			static REL::Relocation<func_t> func{ REL::RelocationID(1479977, 2317500) };  // VR: checked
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

#if !defined(FALLOUT_CROSS_VR)
		/**
		 * What AddLightWithParams makes a light from; TESObjectLIGH::GenDynamic fills one from the form. The defaults are those of
		 * AddLight, a point light without shadows. The name is ours.
		 */
		struct LightParams
		{
		public:
			// members
			bool  dynamicLight{ false };     // 00
			bool  createShadow{ false };     // 01 - makes a BSShadowLight, of a kind that fits fieldOfView
			bool  portalStrict{ false };     // 02
			bool  affectLand{ true };        // 03
			bool  affectWater{ true };       // 04
			bool  lodFade{ true };           // 05
			float fieldOfView{ 1.0F };       // 08 - radians; for a light with shadows and for a spot
			float falloffExponent{ 1.0F };   // 0C - at least 1
			float nearDistance{ 5.0F };      // 10
			float shadowBiasScale{ 0.05F };  // 14
			float radius{ 128.0F };          // 18 - of the shape and the shadows; the light's own is the NiLight's
			void* unk20{ nullptr };          // 20
			bool  specular{ true };          // 28
			bool  attenuationOnly{ false };  // 29 - turns specular off
			bool  ignoreRoughness{ false };  // 2A
			bool  ignoreRim{ false };        // 2B
			bool  ambientLight{ false };     // 2C
#	if defined(ENABLE_FALLOUT_VR)
			float         unk30{ 1.0F };   // VR 30
			bool          unk34{ false };  // VR 34 - BSShadowLight's 1D4
			std::uint32_t unk38{ 0 };      // VR 38 - BSShadowLight's 1D8
#	else
			bool          unk2D{ false };             // 2D - BSShadowLight's 1D4
			std::uint32_t unk30{ 0 };                 // 30 - BSShadowLight's 1D8
			bool          godrayEmitter{ false };     // 34
			float         godrayIntensity{ 1.0F };    // 38
			float         godrayNearClip{ -1.0F };    // 3C
			std::uint32_t godrayGridResolution{ 1 };  // 40
#	endif
			BSLensFlareRenderData* lensFlare{ nullptr };            // 48 (VR 40)
			BSLight::Shape         shape{ BSLight::Shape::kOmni };  // 50 (VR 48)
			NiTexture*             goboTexture{ nullptr };          // 58 (VR 50)
			float                  boxExtents[6]{};                 // 60 (VR 58) - for Shape::kBox
			alignas(0x10) float boxRotation[3][4]{};                // 80 (VR 70) - for Shape::kBox
		};
#	if defined(ENABLE_FALLOUT_VR)
		static_assert(sizeof(LightParams) == 0xA0);
		static_assert(offsetof(LightParams, shape) == 0x48);
		static_assert(offsetof(LightParams, boxRotation) == 0x70);
#	else
		static_assert(sizeof(LightParams) == 0xB0);
		static_assert(offsetof(LightParams, godrayGridResolution) == 0x40);
		static_assert(offsetof(LightParams, shape) == 0x50);
		static_assert(offsetof(LightParams, boxRotation) == 0x80);
#	endif

		/**
		 * Makes a scene light for a_light and queues it as AddLight does. Only a NiPointLight or a NiDirectionalLight itself gets one,
		 * a class derived from them gets nullptr. Keep a reference to a_light, as for AddLight.
		 */
		BSLight* AddLightWithParams(NiLight* a_light, const LightParams& a_params)
		{
			using func_t = decltype(&ShadowSceneNode::AddLightWithParams);
			static REL::Relocation<func_t> func{ REL::VariantID(1109421, 2317457, 0x27E9CD0) };  // VR: tested
			return func(this, a_light, a_params);
		}
#endif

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
		 * Files a queued light in the list its kind belongs to and gives null, or the light that list already has around the same
		 * NiLight. The caller holds lightLock, as ProcessQueuedLights does.
		 */
		BSLight* AddQueuedLight(BSLight* a_light)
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
			static REL::Relocation<func_t> func{ REL::RelocationID(222957, 2317472) };  // VR: tested
			return func(this, a_light);
		}

		/**
		 * Takes a light out of the scene's lists at once. The caller holds lightLock, as ProcessQueuedLights does.
		 */
		void RemoveQueuedLight(const NiPointer<BSLight>& a_light)
		{
			using func_t = decltype(&ShadowSceneNode::RemoveQueuedLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(160251, 2317465) };  // VR: tested
			return func(this, a_light);
		}

		/**
		 * The scene light around a_light, null when the scene has none.
		 */
		[[nodiscard]] BSLight* GetLight(const NiLight* a_light)
		{
			using func_t = decltype(&ShadowSceneNode::GetLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(935231, 2317480) };  // VR: tested
			return func(this, a_light);
		}

		/**
		 * The scene light around a_light that still waits in queuedLightAdditions, else null.
		 */
		[[nodiscard]] BSLight* GetQueuedLight(const NiLight* a_light)
		{
			using func_t = decltype(&ShadowSceneNode::GetQueuedLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(137234, 2317481) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1574480, 2317478) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(42224, 2317461) };  // VR: tested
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

		/**
		 * Finds the rooms that the camera sees from a_room through the portals, null standing for the outside.
		 * a_simple leaves the occluders out.
		 */
		void UpdateRoomAndPortalVisibility(BSMultiBoundRoom* a_room, BSCullingProcess* a_culler, const NiFrustumPlanes& a_planes, bool a_firstRoom, bool a_simple)
		{
			using func_t = decltype(&ShadowSceneNode::UpdateRoomAndPortalVisibility);
			static REL::Relocation<func_t> func{ REL::VariantID(759713, 2317489, 0x27EC780) };  // VR: checked
			return func(this, a_room, a_culler, a_planes, a_firstRoom, a_simple);
		}

		/**
		 * The view through a portal, made of what is seen of the two rooms it joins. The object isn't read.
		 */
		[[nodiscard]] BSCompoundFrustum* BuildSharedCompoundFrustum(BSCullingProcess* a_culler, BSPortal* a_portal)
		{
			using func_t = decltype(&ShadowSceneNode::BuildSharedCompoundFrustum);
			static REL::Relocation<func_t> func{ REL::VariantID(742952, 2317490, 0x27ED010) };  // VR: checked
			return func(this, a_culler, a_portal);
		}

		/**
		 * Works out which lights reach a node, when its light list is out of date: the first of the two steps for a node that
		 * was queued for it. False when there was nothing to do.
		 */
		static bool UpdateQueuedObjectLightingStart(BSFadeNode* a_node, const ShadowSceneNode* a_scene, bool a_unused, bool a_activeLightsOnly, bool a_singleLightList, bool a_lockLightAdd)
		{
			using func_t = decltype(&ShadowSceneNode::UpdateQueuedObjectLightingStart);
			static REL::Relocation<func_t> func{ REL::RelocationID(1311210, 2317475) };  // VR: checked
			return func(a_node, a_scene, a_unused, a_activeLightsOnly, a_singleLightList, a_lockLightAdd);
		}

		// A light and how far it is from an object (BSLight::CalculateLuminanceToBound), as UpdateQueuedObjectLightingStart sorts them.
		struct LightListEntry
		{
		public:
			// members
			BSLight* light;      // 00 - null ends a list
			float    luminance;  // 08
		};
		static_assert(sizeof(LightListEntry) == 0x10);

		/**
		 * The order of two LightListEntry, as qsort wants it: the larger value first, so the light that is farthest off comes first. The
		 * name is ours.
		 */
		[[nodiscard]] static int CompareLightListEntries(const void* a_left, const void* a_right)
		{
			using func_t = decltype(&ShadowSceneNode::CompareLightListEntries);
			static REL::Relocation<func_t> func{ REL::VariantID(426179, 2317502, 0x27EEAF0) };  // VR: tested
			return func(a_left, a_right);
		}

		/**
		 * Gives a_node the lights of a sorted list, up to the entry without a light, and takes the others away. Holds each light's lock.
		 * Always true. 1.10.984 and later have it inside UpdateQueuedObjectLightingStart.
		 */
		static bool UpdateQueuedObjectLightingListLocked(BSFadeNode* a_node, LightListEntry* a_lights)
		{
			using func_t = decltype(&ShadowSceneNode::UpdateQueuedObjectLightingListLocked);
			static REL::Relocation<func_t> func{ REL::RelocationID(932395, 0) };  // VR: tested
			return func(a_node, a_lights);
		}

		/**
		 * The same without the locks.
		 */
		static bool UpdateQueuedObjectLightingList(BSFadeNode* a_node, LightListEntry* a_lights)
		{
			using func_t = decltype(&ShadowSceneNode::UpdateQueuedObjectLightingList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1450808, 0) };  // VR: tested
			return func(a_node, a_lights);
		}

		/**
		 * UpdateQueuedObjectLightingStart without a sorted list: gives a_node the lights of its room, else of the portal it is in, else
		 * of the whole scene, those that reach it and in that list's order. Lights with a shadow are skipped, so they leave the list; a
		 * NiDirectionalLight is taken wherever the node is. Holds each light's lock. Always true.
		 */
		static bool UpdateQueuedObjectLightingLocked(BSFadeNode* a_node, const ShadowSceneNode* a_scene, BSMultiBoundRoom* a_room, BSPortalSharedNode* a_portal)
		{
			using func_t = decltype(&ShadowSceneNode::UpdateQueuedObjectLightingLocked);
			static REL::Relocation<func_t> func{ REL::RelocationID(386650, 2317508) };  // VR: tested
			return func(a_node, a_scene, a_room, a_portal);
		}

		/**
		 * The same without the locks.
		 */
		static bool UpdateQueuedObjectLighting(BSFadeNode* a_node, const ShadowSceneNode* a_scene, BSMultiBoundRoom* a_room, BSPortalSharedNode* a_portal)
		{
			using func_t = decltype(&ShadowSceneNode::UpdateQueuedObjectLighting);
			static REL::Relocation<func_t> func{ REL::RelocationID(1395467, 2317509) };  // VR: tested
			return func(a_node, a_scene, a_room, a_portal);
		}

		// members (flat offsets; FO4VR's are 0x40 higher, the constructor's stores up to 2F4 prove it)
		std::uint64_t unk140;                  // 140
		std::uint32_t visibleNonShadowLights;  // 148
		std::uint32_t visibleShadowLights;     // 14C
		std::uint32_t visibleAmbientLights;    // 150
		std::uint32_t unk154;                  // 154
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
		BSLight*                                        cloudSunLight;            // 200 - owned, set the same way as sunLight
		BSShadowDirectionalLight*                       directionalShadowLight;   // 208 - owned: gets sunLight's NiLight too
		BSLight*                                        localSunLight;            // 210 - owned, set the same way as sunLight
		std::uint64_t                                   unk218;                   // 218
		std::uint32_t                                   unk220;                   // 220
		std::uint8_t                                    sceneIndex;               // 224 - its index in BSShaderManager::State::shadowSceneNode
		bool                                            suppressLightListUpdate;  // 225 - ProcessQueuedLights skips UpdateLightList while set
		std::uint16_t                                   unk226;                   // 226
		bool                                            alwaysUpdateLights;       // 228
		NiPointer<BSFogProperty>                        fog;                      // 230
		BSPortalGraph*                                  portalGraph;              // 238 - see SetPortalGraph
		BSTArray<BSShadowLight*>                        shadowLightAccumulator;   // 240
		std::uint32_t                                   unk258;                   // 258
		std::byte                                       unk25C[0x98];             // 25C
		std::uint32_t                                   unk2F4;                   // 2F4
		std::byte                                       unk2F8[0x38];             // 2F8 - FO4VR keeps other fields here (its 338..36F)

		/**
		 * Makes a scene light without shadows for a_light and queues it. RemoveLight takes it out again. Keep a reference
		 * to a_light: the scene drops a light that nothing else holds, and a second one around the same a_light. Null for a
		 * light that is neither exactly a NiPointLight nor a NiDirectionalLight.
		 */
		[[nodiscard]] BSLight* AddLight(NiLight* a_light, bool a_dynamic)
		{
			using func_t = decltype(&ShadowSceneNode::AddLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1029787, 2317456) };  // VR: verified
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1410391, 2317464) };  // VR: verified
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
	static_assert(offsetof(ShadowSceneNode, shadowLightAccumulator) == (sizeof(NiNode) + 0x100));
}
