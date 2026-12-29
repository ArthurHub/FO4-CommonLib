#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	enum class ENUM_LOD_MULT;

	class BSGeometry;
	class BSLight;
	class NiCamera;
	class ShadowSceneNode;

	class BSShaderPropertyLightData
	{
	public:
		/**
		 * Adds a light to the list; a_bound is the lit object's world bound.
		 */
		void AttachLight(BSLight* a_light, const NiBound* a_bound)
		{
			using func_t = decltype(&BSShaderPropertyLightData::AttachLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(37746, 2319060) };  // VR: tested
			return func(this, a_light, a_bound);
		}

		void RemoveLight(BSLight* a_light)
		{
			using func_t = decltype(&BSShaderPropertyLightData::RemoveLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(981017, 2319061) };  // VR: tested
			return func(this, a_light);
		}

		/**
		 * Starts filling the list anew: puts the fence at 0, so every light in the list is behind it until AttachLight brings it in
		 * front again. RemoveFencedLights ends it.
		 */
		void FenceAllLights()
		{
			using func_t = decltype(&BSShaderPropertyLightData::FenceAllLights);
			static REL::Relocation<func_t> func{ REL::VariantID(1060633, 2319065, 0x28F2060) };  // VR: tested
			return func(this);
		}

		/**
		 * Takes the lights behind the fence out, and a_node, the list's node, out of each of them. Then there is no fence until
		 * FenceAllLights; a second call does nothing.
		 */
		void RemoveFencedLights(BSFadeNode* a_node)
		{
			using func_t = decltype(&BSShaderPropertyLightData::RemoveFencedLights);
			static REL::Relocation<func_t> func{ REL::RelocationID(1499863, 2319066) };  // VR: tested
			return func(this, a_node);
		}

		/**
		 * Takes a_node, the list's node, out of every light of the list, empties the list and ends the fence. Null does nothing.
		 */
		void RemoveFromLights(BSFadeNode* a_node)
		{
			using func_t = decltype(&BSShaderPropertyLightData::RemoveFromLights);
			static REL::Relocation<func_t> func{ REL::RelocationID(51609, 2319058) };  // VR: tested
			return func(this, a_node);
		}

		// members
		std::uint32_t      lightListFence;    // 00 - lights from here on are dropped by RemoveFencedLights; -1 without a fence
		std::uint32_t      shadowAccumFlags;  // 04
		std::uint32_t      lightListChanged;  // 08
		BSTArray<BSLight*> lightList;         // 10

		/**
		 * Fills a_lights (room for a_size) with one of the shadow scene's own lights first, sunLight, or directionalShadowLight with
		 * a_useShadowLight, then the lights of lightList whose NiLight isn't app-culled; returns how many it wrote.
		 */
		std::uint32_t CreateActiveLightList(BSLight** a_lights, std::uint32_t a_size, ShadowSceneNode* a_scene, bool a_useShadowLight)
		{
			using func_t = decltype(&BSShaderPropertyLightData::CreateActiveLightList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1312870, 2319067) };  // VR: tested
			return func(this, a_lights, a_size, a_scene, a_useShadowLight);
		}
	};
	static_assert(sizeof(BSShaderPropertyLightData) == 0x28);

	class __declspec(novtable) BSFadeNode :
		public NiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFadeNode };
		static constexpr auto VTABLE{ VTABLE::BSFadeNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSFadeNode };

		struct FlattenedGeometryData
		{
		public:
			// members
			NiBound               bound;     // 00
			NiPointer<BSGeometry> geometry;  // 10
			std::uint32_t         flags;     // 18
		};
		static_assert(sizeof(FlattenedGeometryData) == 0x20);

		struct RUNTIME_DATA
		{
#define RUNTIME_DATA_CONTENT                                                                         \
	BSShaderPropertyLightData                                        lightData;              /*140*/ \
	BSTArray<FlattenedGeometryData>                                  geomArray;              /*168*/ \
	BSTArray<NiBound, BSTAlignedHeapArrayAllocator<0x10>::Allocator> mergedGeomBounds;       /*180*/ \
	float                                                            nearDistSqr;            /*198*/ \
	float                                                            farDistSqr;             /*19C*/ \
	float                                                            currentFade;            /*1A0*/ \
	float                                                            currentDecalFade;       /*1A4*/ \
	float                                                            boundRadius;            /*1A8*/ \
	float                                                            timeSinceUpdate;        /*1AC*/ \
	std::int32_t                                                     frameCounter;           /*1B0*/ \
	float                                                            previousMaxA;           /*1B4*/ \
	float                                                            currentShaderLODLevel;  /*1B8*/ \
	float                                                            previousShaderLODLevel; /*1BC*/
            RUNTIME_DATA_CONTENT
		};
		static_assert(sizeof(RUNTIME_DATA) == 0x80);

		/**
		 * Makes a fade node as the game does, with no children: keep it in a NiPointer.
		 */
		[[nodiscard]] static BSFadeNode* Create()
		{
			auto* node = static_cast<BSFadeNode*>(aligned_alloc(0x10, REL::Module::IsVR() ? 0x200 : 0x1C0));
			return node ? node->ctor() : nullptr;
		}

		// Merges the bounds of the geometry under the node into its world bound, for culling.
		void MergeWorldBounds()
		{
			using func_t = decltype(&BSFadeNode::MergeWorldBounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(1012658, 2316484) };  // VR: tested
			return func(this);
		}

		// Rebuilds the node's flattened geometry array (geomArray) from the geometry under it, for culling.
		// a_unk is compared with a field of the node first; the player's root takes 1.
		bool UpdateGeomArray(std::uint32_t a_unk)
		{
			using func_t = decltype(&BSFadeNode::UpdateGeomArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(1572609, 2316480) };  // VR: tested
			return func(this, a_unk);
		}

		/**
		 * The nearest of a_object and its parents that has flags bit 14 and is a fade node; null when there is none.
		 * 1.10.984 and later take a second pointer and write null through it unless it is null, so it is passed as null.
		 */
		[[nodiscard]] static BSFadeNode* FindParentFadeNode(NiAVObject* a_object)
		{
			using func_t = BSFadeNode* (*)(NiAVObject*, NiAVObject**);
			static REL::Relocation<func_t> func{ REL::RelocationID(709113, 2316478) };  // VR: tested
			return func(a_object, nullptr);
		}

		/**
		 * Gives a_object flags bit 49 when it is a fade node with flags bit 14; else nothing. Null is allowed.
		 */
		static void AddMovingSoundCallback(NiAVObject* a_object)
		{
			using func_t = decltype(&BSFadeNode::AddMovingSoundCallback);
			static REL::Relocation<func_t> func{ REL::VariantID(1575565, 2316474, 0x27A9280) };  // VR: tested
			return func(a_object);
		}

		/**
		 * Recomputes the fade distance globals from the fMeshLOD* settings times fMeshLODFadeScalar, as the scalar's
		 * setting handler does after a change.
		 */
		static void SetupSettings()
		{
			using func_t = decltype(&BSFadeNode::SetupSettings);
			static REL::Relocation<func_t> func{ REL::RelocationID(483812, 2316477, 0) };  // VR: broken (VR has none: VR fills its fade settings from the INI at 0x288D5A0)
			return func();
		}

		/**
		 * Rebuilds geomArray from the geometry under the node (ClearGeomArray first), clears the scenegraph change
		 * bit (29) and merges the world bounds.
		 */
		void ComputeGeomArray()
		{
			using func_t = decltype(&BSFadeNode::ComputeGeomArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(1465474, 2316482) };  // VR: tested
			return func(this);
		}

		/**
		 * Releases the geometry of geomArray and empties it.
		 */
		void ClearGeomArray()
		{
			using func_t = decltype(&BSFadeNode::ClearGeomArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(667542, 2316483) };  // VR: verified
			return func(this);
		}

		/**
		 * ComputeGeomArray when the scenegraph change bit (29) is set. True when this call rebuilt the array; false when
		 * the bit is clear or another thread was rebuilding it (it waits for that one). a_unused is not read.
		 */
		bool AtomicUpdateGeomArray(bool a_unused)
		{
			using func_t = decltype(&BSFadeNode::AtomicUpdateGeomArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(1054059, 2316479) };  // VR: tested
			return func(this, a_unused);
		}

		/**
		 * The culler's step for a node seen this frame: frameCounter takes the renderer's frame count.
		 */
		void OnVisibleFrameOnly()
		{
			using func_t = decltype(&BSFadeNode::OnVisibleFrameOnly);
			static REL::Relocation<func_t> func{ REL::RelocationID(583377, 2316461) };  // VR: tested
			return func(this);
		}

		/**
		 * The culler's step for a node that fades in: one not seen for 20 frames starts its fade again.
		 */
		void OnVisibleFadeInOnly()
		{
			using func_t = decltype(&BSFadeNode::OnVisibleFadeInOnly);
			static REL::Relocation<func_t> func{ REL::RelocationID(1460815, 2316462) };  // VR: tested
			return func(this);
		}

		/**
		 * Moves the node's mesh LOD state (NiAVObject's meshLODFadingLevel, currentMeshLODLevel) on for a camera
		 * distance a_distance.
		 */
		void DetermineMeshLODLevel(float a_distance)
		{
			using func_t = decltype(&BSFadeNode::DetermineMeshLODLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(980443, 2316464) };  // VR: tested
			return func(this, a_distance);
		}

		/**
		 * Whether the node is near enough to a_camera to be updated: farDistSqr times a global against the distance
		 * times a_scale and the camera's LOD multiplier for its multType; always with flag bit 15.
		 */
		[[nodiscard]] bool ShouldUpdate(NiCamera* a_camera, float a_scale)
		{
			using func_t = decltype(&BSFadeNode::ShouldUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(207285, 2316470) };  // VR: tested
			return func(this, a_camera, a_scale);
		}

		/**
		 * Sets the node's fade distances to their largest and its mesh LOD state from the game's fade settings.
		 */
		void Init()
		{
			using func_t = decltype(&BSFadeNode::Init);
			static REL::Relocation<func_t> func{ REL::RelocationID(1211707, 2316458) };  // VR: verified
			return func(this);
		}

		/**
		 * Sets the node's near and far fade distances from a_near and a_far, bounded by the game's fade settings.
		 */
		void SetRange(float a_near, float a_far)
		{
			using func_t = decltype(&BSFadeNode::SetRange);
			static REL::Relocation<func_t> func{ REL::RelocationID(1164193, 2316471) };  // VR: tested
			return func(this, a_near, a_far);
		}

		/**
		 * The distances at which the node's mesh LOD fades, from its bound radius and the fade settings.
		 */
		void GetMeshLODFadeDistances(float& a_near, float& a_far)
		{
			using func_t = decltype(&BSFadeNode::GetMeshLODFadeDistances);
			static REL::Relocation<func_t> func{ REL::VariantID(1219417, 2316465, 0x27A8B60) };  // VR: tested
			return func(this, a_near, a_far);
		}

		/**
		 * The culler's distance test: whether the node is within its fade radius of a_camera.
		 */
		[[nodiscard]] bool CheckFadeRadius(NiCamera* a_camera)
		{
			using func_t = decltype(&BSFadeNode::CheckFadeRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(632323, 2316473) };  // VR: tested
			return func(this, a_camera);
		}

		/**
		 * The culler's work on a fade node a_camera sees: its fade and mesh LOD state for this frame. The engine's
		 * BSFadeNode::OnVisible(NiCamera&, bool), named apart from NiAVObject's virtual OnVisible(NiCullingProcess&).
		 */
		void OnVisibleCamera(NiCamera& a_camera, bool a_arg2)
		{
			using func_t = decltype(&BSFadeNode::OnVisibleCamera);
			static REL::Relocation<func_t> func{ REL::RelocationID(531348, 2316460) };  // VR: tested
			return func(this, a_camera, a_arg2);
		}

		[[nodiscard]] inline RUNTIME_DATA& GetFadeNodeRuntimeData() noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, 0x140, 0x180);
		}

		[[nodiscard]] inline const RUNTIME_DATA& GetFadeNodeRuntimeData() const noexcept
		{
			return REL::RelocateMember<RUNTIME_DATA>(this, 0x140, 0x180);
		}

	private:
		BSFadeNode* ctor()
		{
			using func_t = decltype(&BSFadeNode::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(668955, 2316455) };  // VR: tested
			return func(this);
		}

	public:
		/**
		 * What the fade distance of every node of a type (NiAVObject::multType) is multiplied with. TES sets them from the fLODFadeOutMult
		 * settings when it starts; a change shows at once.
		 */
		[[nodiscard]] static float& GetFadeOutMultiplier(ENUM_LOD_MULT a_type)
		{
			static REL::Relocation<float*> value{ REL::RelocationID(804710, 2677769, 804710, 4784437) };  // VR: tested
			return value.get()[std::to_underlying(a_type)];
		}

		/**
		 * What every fade distance is multiplied with (fDistanceMultiplier:LOD).
		 */
		[[nodiscard]] static float& GetFadeDistanceMultiplier()
		{
			static REL::Relocation<float*> value{ REL::RelocationID(515159, 2677786, 515159, 4784454) };  // VR: tested
			return value.get()[0];
		}

		/**
		 * Whether a node past its fade distance is hidden; the local map clears it while it draws.
		 */
		[[nodiscard]] static bool& GetFadeEnabled()
		{
			static REL::Relocation<bool*> value{ REL::RelocationID(1220201, 2677766, 1220201, 4784434) };  // VR: tested
			return value.get()[0];
		}

		/**
		 * What the fade of one node is computed from: at 00 the place it is seen from, at 0C what the distance is multiplied with. Made on
		 * the caller's stack; the rest is not mapped.
		 */
		struct FadeUpdateData;

		/**
		 * How visible the node should be at its distance: 1 or less, and below 0 past its far distance. a_distance gets the distance.
		 */
		[[nodiscard]] float ComputeFadeAmount(FadeUpdateData& a_data, float& a_distance)
		{
			using func_t = decltype(&BSFadeNode::ComputeFadeAmount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1040250, 2316481) };  // VR: checked
			return func(this, a_data, a_distance);
		}

		/**
		 * Moves the fade of a node that is seen towards a_amount, a step for the frame's time, and is true. A node of the type 3 gets
		 * a_amount at once, and every node one above 1.5, less 2. With 1 the distance decides, once the amount before it has run out a step
		 * at a time, and the answer is false.
		 */
		[[nodiscard]] bool UpdateFadeAmount(float a_amount, FadeUpdateData& a_data)
		{
			using func_t = decltype(&BSFadeNode::UpdateFadeAmount);
			static REL::Relocation<func_t> func{ REL::VariantID(928617, 2316463, 0x27A8650) };  // VR: checked
			return func(this, a_amount, a_data);
		}

		// members
#if !defined(ENABLE_FALLOUT_VR) || ((!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)))
		RUNTIME_DATA_CONTENT
#endif
	};
#if !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSFadeNode) == 0x1C0);
#elif (!defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4))
	static_assert(sizeof(BSFadeNode) == 0x200);
#endif

	/**
	 * A BSFadeNode of the engine's.
	 */
	class __declspec(novtable) BSLeafAnimNode :
		public BSFadeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLeafAnimNode };
		static constexpr auto VTABLE{ VTABLE::BSLeafAnimNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSLeafAnimNode };

		// members
#if !defined(FALLOUT_CROSS_VR)
		float        squaredDistanceToCamera;  // 1C0
		float        leafAmplitude;            // 1C4
		float        leafFrequency;            // 1C8
		float        runningTime;              // 1CC
		float        previousTimer;            // 1D0
		std::uint8_t unk1D4[0xC];              // 1D4
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSLeafAnimNode) == 0x220);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSLeafAnimNode) == 0x1E0);
#endif

	/**
	 * A BSLeafAnimNode of the engine's.
	 */
	class __declspec(novtable) BSTreeNode :
		public BSLeafAnimNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTreeNode };
		static constexpr auto VTABLE{ VTABLE::BSTreeNode };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSTreeNode };

		// members
#if !defined(FALLOUT_CROSS_VR)
		std::uint32_t         unk1E0;                // 1E0, VR 220
		std::uint32_t         branchAnimationStart;  // 1E4, VR 224
		std::uint32_t         numBranchesToAnimate;  // 1E8, VR 228
		BSTArray<NiAVObject*> trunkBones;            // 1F0, VR 230
		BSTArray<NiAVObject*> branchBones;           // 208, VR 248
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSTreeNode) == 0x260);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BSTreeNode) == 0x220);
#endif

	/**
	 * Sets how far a fade node shows by its size, times a_mult. Without a_exact it is no less than the size asks for.
	 */
	inline void ConfigureFadeNodeRange(BSFadeNode& a_node, float a_mult, bool a_exact)
	{
		using func_t = decltype(&ConfigureFadeNodeRange);
		static REL::Relocation<func_t> func{ REL::RelocationID(1417061, 2194531) };  // VR: tested
		return func(a_node, a_mult, a_exact);
	}

}
#undef RUNTIME_DATA_CONTENT
