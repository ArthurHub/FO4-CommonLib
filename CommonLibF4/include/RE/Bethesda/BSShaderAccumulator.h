#pragma once

#include "RE/Bethesda/BSMTAManager.h"
#include "RE/Bethesda/BSShaderManager.h"
#include "RE/Bethesda/BSShaderUtil.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSThread.h"
#include "RE/NetImmerse/NiAccumulator.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	struct GroupBatch;
	struct GroupBatchState;

	struct BSShaderProperty;
	class BSLight;
	class BSRenderPass;
	class NiCamera;
	class ShadowSceneNode;

	namespace BSGraphics
	{
		class OcclusionQuery;
	}

	class SunOcclusionTest
	{
	public:
		// members
		BSGraphics::OcclusionQuery* occlusionQuery;   // 00
		float                       percentOccluded;  // 08
		std::uint32_t               pixelCount;       // 0C
		std::uint32_t               frameCount;       // 10
		bool                        waiting;          // 14
	};
	static_assert(sizeof(SunOcclusionTest) == 0x18);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	// The geometry a camera sees, sorted into groups of render passes. FO4VR has another class here than the flat game: it
	// keeps its passes itself, in 38 groups, has no BSBatchRenderer, and is not a NiAlphaAccumulator. Laid out from
	// Fallout4VR.exe: the constructor 0x281B790, the destructor 0x281BA10 and the group functions from 0x281E400.
	class __declspec(novtable) BSShaderAccumulator :
		public NiAccumulator  // 0000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShaderAccumulator };
		static constexpr auto VTABLE{ VTABLE::BSShaderAccumulator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSShaderAccumulator };

		enum class WATER_SIDE : std::uint32_t
		{
			kAboveWater = 0x0,
			kBelowWater = 0x1
		};

		class PassGroup
		{
		public:
			struct Entry
			{
			public:
				// members
				BSRenderPass* pass;   // 00
				std::uint64_t unk08;  // 08
				std::uint64_t unk10;  // 10
			};
			static_assert(sizeof(Entry) == 0x18);

			[[nodiscard]] bool IsEmpty() const noexcept
			{
				return std::ranges::all_of(passes, [](const auto& a_list) { return a_list.empty(); });
			}

			/**
			 * Forgets the group's passes. FO4VR only; the name is ours.
			 */
			void Clear()
			{
				using func_t = decltype(&PassGroup::Clear);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281ECB0) };  // VR: checked
				return func(this);
			}

			// members
			std::byte       unk000[0x608];  // 000
			BSTArray<Entry> passes[4];      // 608
			BSRenderPass**  sortedPasses;   // 668 - while the group is drawn
			std::uint32_t   sortedCount;    // 670
		};
		static_assert(sizeof(PassGroup) == 0x678);

		static constexpr std::size_t GROUP_COUNT{ 38 };

		[[nodiscard]] ShadowSceneNode*              GetActiveShadowSceneNode() const noexcept { return activeShadowSceneNode; }
		[[nodiscard]] BSShaderManager::etRenderMode GetRenderMode() const noexcept { return *renderMode; }
		[[nodiscard]] const NiPoint3A&              GetEyePosition() const noexcept { return eyePosition; }

		/**
		 * Adds a geometry's passes for the world's own draw. The accumulator picks one of these by its render mode.
		 */
		[[nodiscard]] static bool RegisterObject_Standard(BSShaderAccumulator* a_accumulator, BSGeometry* a_geometry, BSShaderProperty* a_property, void* a_unk4)
		{
			using func_t = decltype(&BSShaderAccumulator::RegisterObject_Standard);
			static REL::Relocation<func_t> func{ REL::VariantID(289935, 2317856, 0x281C0D0) };  // VR: checked
			return func(a_accumulator, a_geometry, a_property, a_unk4);
		}

		/**
		 * Adds a geometry's passes for a shadow map; what casts no shadow is left out.
		 */
		[[nodiscard]] static bool RegisterObject_ShadowMapOrMask(BSShaderAccumulator* a_accumulator, BSGeometry* a_geometry, BSShaderProperty* a_property, void* a_unk4)
		{
			using func_t = decltype(&BSShaderAccumulator::RegisterObject_ShadowMapOrMask);
			static REL::Relocation<func_t> func{ REL::VariantID(1071289, 2317861, 0x281C730) };  // VR: checked
			return func(a_accumulator, a_geometry, a_property, a_unk4);
		}

		/**
		 * Adds a geometry's passes for the map of what shelters from the rain.
		 */
		[[nodiscard]] static bool RegisterObject_OcclusionMap(BSShaderAccumulator* a_accumulator, BSGeometry* a_geometry, BSShaderProperty* a_property, void* a_unk4)
		{
			using func_t = decltype(&BSShaderAccumulator::RegisterObject_OcclusionMap);
			static REL::Relocation<func_t> func{ REL::VariantID(1123174, 2317865, 0x281CB50) };  // VR: checked
			return func(a_accumulator, a_geometry, a_property, a_unk4);
		}

		/**
		 * Draws the passes of a group, sorted. a_state is the scene's BSShaderUtil::SceneRenderState. For the frame's draw.
		 */
		void RenderGroup(std::uint8_t a_group, void* a_state, bool a_alphaBlend)
		{
			using func_t = decltype(&BSShaderAccumulator::RenderGroup);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281E400) };  // VR: checked
			return func(this, a_group, a_state, a_alphaBlend);
		}

		using RegisterObjectFunc_t = bool (*)(BSShaderAccumulator* a_accumulator, BSGeometry* a_geometry, BSShaderProperty* a_property, void* a_unk4);

		/**
		 * The table of the functions that sort a geometry into passes, one for each render mode (the accumulator's).
		 */
		[[nodiscard]] static RegisterObjectFunc_t** GetRegisterObjectFuncs()
		{
			static REL::Relocation<RegisterObjectFunc_t**> data{ REL::VariantID(1279938, 2712707, 0x6879860) };  // VR: checked
			return data.get();
		}

		/**
		 * Forgets the passes of every group: the scene has been drawn. FO4VR only; the name is ours.
		 */
		void ClearRenderPasses()
		{
			using func_t = decltype(&BSShaderAccumulator::ClearRenderPasses);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281EC00) };  // VR: checked
			return func(this);
		}

		/**
		 * Makes the batch of a group whose passes are drawn in their sorted order, with a copy of a_state. a_batch
		 * gets it, and the caller owns it. FO4VR only; the name is ours.
		 *
		 * RETYPED: a_state was a BSShaderUtil::SceneRenderState*.
		 */
		[[nodiscard]] GroupBatch** MakeSortedGroupBatch(GroupBatch** a_batch, std::uint8_t a_group, GroupBatchState* a_state)
		{
			using func_t = decltype(&BSShaderAccumulator::MakeSortedGroupBatch);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281DF50) };  // VR: checked
			return func(this, a_batch, a_group, a_state);
		}

		/**
		 * FO4VR's constructor.
		 */
		[[nodiscard]] BSShaderAccumulator* ctorVR()
		{
			using func_t = decltype(&BSShaderAccumulator::ctorVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281B790) };  // VR: checked
			return func(this);
		}

		/**
		 * Draws the shapes with alpha blending from the far ones to the near ones, with the groups that go between
		 * them.
		 */
		void RenderAlphaGeometry()
		{
			using func_t = decltype(&BSShaderAccumulator::RenderAlphaGeometry);
			static REL::Relocation<func_t> func{ REL::VariantID(1445970, 2317903, 0) };  // VR: broken (other arguments there)
			return func(this);
		}

		/**
		 * FO4VR's RenderAlphaGeometry, with the scene's render state.
		 */
		void RenderAlphaGeometryVR(BSShaderUtil::SceneRenderState* a_state)
		{
			using func_t = decltype(&BSShaderAccumulator::RenderAlphaGeometryVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281E640) };  // VR: checked
			return func(this, a_state);
		}

		/**
		 * Draws one pass group of the accumulator's batches (BSBatchRenderer::RenderBatches), or of the geometry group
		 * a_geometryGroup's unless that is 0xFFFFFFFF. FO4VR's is RenderGroup, for its own groups.
		 */
		void RenderBatches(std::int32_t a_group, bool a_alphaTest, std::uint32_t a_geometryGroup)
		{
			using func_t = decltype(&BSShaderAccumulator::RenderBatches);
			static REL::Relocation<func_t> func{ REL::VariantID(1048494, 2317894, 0) };  // VR: broken (other arguments there)
			return func(this, a_group, a_alphaTest, a_geometryGroup);
		}

		/**
		 * Adds up the results of the queries that ask how much of the sun is covered, once they are there: the
		 * brightness of the sun's glare follows them. FO4VR has its two halves apart: 0x281DCA0 asks for
		 * the queries' results, 0x281DD70 adds them up.
		 */
		void ResetSunOcclusion()
		{
			using func_t = decltype(&BSShaderAccumulator::ResetSunOcclusion);
			static REL::Relocation<func_t> func{ REL::VariantID(371166, 2317889, 0) };  // VR: broken (VR has none)
			return func(this);
		}

		// members
		PassGroup                                                  groups[GROUP_COUNT];       // 0018
		BSTArray<void*>                                            unkF5E8;                   // F5E8
		std::uint32_t                                              unkF600;                   // F600
		std::uint32_t                                              unkF604;                   // F604
		void*                                                      unkF608;                   // F608
		std::uint32_t                                              sunPixelCount;             // F610
		bool                                                       waitingForSunQuery;        // F614
		float                                                      percentSunOccludedStored;  // F618
		SunOcclusionTest                                           sunTests[3];               // F620
		bool                                                       firstPerson;               // F668
		bool                                                       unkF669;                   // F669
		bool                                                       unkF66A;                   // F66A
		NiColorA                                                   silhouetteColor;           // F66C
		bool                                                       renderDecals;              // F67C
		ShadowSceneNode*                                           activeShadowSceneNode;     // F680
		REX::EnumSet<BSShaderManager::etRenderMode, std::uint32_t> renderMode;                // F688
		NiPoint3A                                                  eyePosition;               // F690
		NiPoint3A                                                  unkF6A0;                   // F6A0 - starts as eyePosition does
		std::uint32_t                                              unkF6B0;                   // F6B0
		void*                                                      unkF6B8;                   // F6B8
		BSTArray<BSGeometry*>                                      staticShadowCasters;       // F6C0 - the shapes that shadowRegisterMode 2 has found to stand still
		std::uint32_t                                              unkF6D8;                   // F6D8 - how many of staticShadowCasters are done
		std::uint8_t                                               shadowRegisterMode;        // F6DC - what becomes of a shape: 0 registered, 1 only when it moves, 2 sorted into moving and standing still, 3 nothing
	};
	static_assert(offsetof(BSShaderAccumulator, unkF5E8) == 0xF5E8);
	static_assert(offsetof(BSShaderAccumulator, silhouetteColor) == 0xF66C);
	static_assert(offsetof(BSShaderAccumulator, eyePosition) == 0xF690);
	static_assert(sizeof(BSShaderAccumulator) == 0xF6E0);
#else
	// The geometry a camera sees, sorted into render passes. FO4VR's is another class, 0xF6E0 bytes long: in a build that
	// runs on both, only the accessors are right there.
	class __declspec(novtable) BSShaderAccumulator :
		public NiAlphaAccumulator  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSShaderAccumulator };
		static constexpr auto VTABLE{ VTABLE::BSShaderAccumulator };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSShaderAccumulator };

		enum class WATER_SIDE : std::uint32_t
		{
			kAboveWater = 0x0,
			kBelowWater = 0x1
		};

#	if !defined(ENABLE_FALLOUT_VR)
		// add
		void FinishAccumulatingPreResolveDepth()  // 2E
		{
			REL::RelocateVirtual<decltype(&BSShaderAccumulator::FinishAccumulatingPreResolveDepth)>(0x2E, 0x2E, this);
		}

		void FinishAccumulatingPostResolveDepth()  // 2F
		{
			REL::RelocateVirtual<decltype(&BSShaderAccumulator::FinishAccumulatingPostResolveDepth)>(0x2F, 0x2F, this);
		}
#	endif

		[[nodiscard]] ShadowSceneNode* GetActiveShadowSceneNode() const noexcept
		{
			return REL::RelocateMember<ShadowSceneNode* const>(this, 0x558, 0xF680);
		}
		[[nodiscard]] BSShaderManager::etRenderMode GetRenderMode() const noexcept { return REL::RelocateMember<const BSShaderManager::etRenderMode>(this, 0x560, 0xF688); }
		[[nodiscard]] const NiPoint3A&              GetEyePosition() const noexcept { return REL::RelocateMember<const NiPoint3A>(this, 0x570, 0xF690); }

		/**
		 * Adds a geometry's passes for the world's own draw. The accumulator picks one of these by its render mode.
		 */
		[[nodiscard]] static bool RegisterObject_Standard(BSShaderAccumulator* a_accumulator, BSGeometry* a_geometry, BSShaderProperty* a_property, void* a_unk4)
		{
			using func_t = decltype(&BSShaderAccumulator::RegisterObject_Standard);
			static REL::Relocation<func_t> func{ REL::VariantID(289935, 2317856, 0x281C0D0) };  // VR: checked
			return func(a_accumulator, a_geometry, a_property, a_unk4);
		}

		/**
		 * Adds a geometry's passes for a shadow map; what casts no shadow is left out.
		 */
		[[nodiscard]] static bool RegisterObject_ShadowMapOrMask(BSShaderAccumulator* a_accumulator, BSGeometry* a_geometry, BSShaderProperty* a_property, void* a_unk4)
		{
			using func_t = decltype(&BSShaderAccumulator::RegisterObject_ShadowMapOrMask);
			static REL::Relocation<func_t> func{ REL::VariantID(1071289, 2317861, 0x281C730) };  // VR: checked
			return func(a_accumulator, a_geometry, a_property, a_unk4);
		}

		/**
		 * Adds a geometry's passes for the map of what shelters from the rain.
		 */
		[[nodiscard]] static bool RegisterObject_OcclusionMap(BSShaderAccumulator* a_accumulator, BSGeometry* a_geometry, BSShaderProperty* a_property, void* a_unk4)
		{
			using func_t = decltype(&BSShaderAccumulator::RegisterObject_OcclusionMap);
			static REL::Relocation<func_t> func{ REL::VariantID(1123174, 2317865, 0x281CB50) };  // VR: checked
			return func(a_accumulator, a_geometry, a_property, a_unk4);
		}

		/**
		 * Forgets the passes that were registered and not drawn, of every pass list and geometry group. a_force also does it while the
		 * batch renderer keeps its passes. FO4VR has ClearRenderPasses.
		 */
		void ClearActivePasses(bool a_force)
		{
			using func_t = decltype(&BSShaderAccumulator::ClearActivePasses);
			static REL::Relocation<func_t> func{ REL::VariantID(596187, 2317896, 0) };  // VR: broken (VR has none)
			return func(this, a_force);
		}

		/**
		 * Sorts the shapes with alpha blending by how far they are from the accumulator's camera, for RenderAlphaGeometry.
		 */
		void SortAlphaPasses()
		{
			using func_t = decltype(&BSShaderAccumulator::SortAlphaPasses);
			static REL::Relocation<func_t> func{ REL::VariantID(582406, 2317898, 0) };  // VR: broken (VR has none)
			return func(this);
		}

		/**
		 * Draws a geometry group, or forgets its passes without drawing them. The name is ours.
		 */
		void RenderOrClearGeometryGroup(std::uint32_t a_group, bool a_render)
		{
			using func_t = decltype(&BSShaderAccumulator::RenderOrClearGeometryGroup);
			static REL::Relocation<func_t> func{ REL::VariantID(226148, 2317884, 0) };  // VR: broken (VR has none)
			return func(this, a_group, a_render);
		}

		/**
		 * Draws the passes of a geometry group (BSBatchRenderer::geometryGroups). FO4VR's groups are its own class's.
		 */
		void RenderGeometryGroup(std::uint32_t a_group, bool a_alphaBlend)
		{
			using func_t = decltype(&BSShaderAccumulator::RenderGeometryGroup);
			static REL::Relocation<func_t> func{ REL::VariantID(1379976, 2317897, 0) };  // VR: broken (VR has none)
			return func(this, a_group, a_alphaBlend);
		}

		/**
		 * Draws one of batchRenderer's 13 pass lists, in the order of its passes' techniques. FO4VR has none.
		 */
		void RenderBatchesInOrder(std::uint32_t a_passIndex, bool a_alphaBlend)
		{
			using func_t = decltype(&BSShaderAccumulator::RenderBatchesInOrder);
			static REL::Relocation<func_t> func{ REL::VariantID(1127844, 2317895, 0) };  // VR: broken (VR has none)
			return func(this, a_passIndex, a_alphaBlend);
		}

		/**
		 * Draws every opaque pass of the accumulator. FO4VR has none.
		 */
		void RenderAllBatches()
		{
			using func_t = decltype(&BSShaderAccumulator::RenderAllBatches);
			static REL::Relocation<func_t> func{ REL::VariantID(703478, 2317893, 0) };  // VR: broken (VR has none)
			return func(this);
		}

		using RegisterObjectFunc_t = bool (*)(BSShaderAccumulator* a_accumulator, BSGeometry* a_geometry, BSShaderProperty* a_property, void* a_unk4);

		/**
		 * The table of the functions that sort a geometry into passes, one for each render mode (the accumulator's).
		 */
		[[nodiscard]] static RegisterObjectFunc_t** GetRegisterObjectFuncs()
		{
			static REL::Relocation<RegisterObjectFunc_t**> data{ REL::VariantID(1279938, 2712707, 0x6879860) };  // VR: checked
			return data.get();
		}

		/**
		 * Forgets the passes of every group: the scene has been drawn. FO4VR only; the name is ours.
		 */
		void ClearRenderPasses()
		{
			using func_t = decltype(&BSShaderAccumulator::ClearRenderPasses);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281EC00) };  // VR: checked
			return func(this);
		}

		/**
		 * Makes the batch of a group whose passes are drawn in their sorted order, with a copy of a_state. a_batch
		 * gets it, and the caller owns it. FO4VR only; the name is ours.
		 *
		 * RETYPED: a_state was a BSShaderUtil::SceneRenderState*.
		 */
		[[nodiscard]] GroupBatch** MakeSortedGroupBatch(GroupBatch** a_batch, std::uint8_t a_group, GroupBatchState* a_state)
		{
			using func_t = decltype(&BSShaderAccumulator::MakeSortedGroupBatch);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281DF50) };  // VR: checked
			return func(this, a_batch, a_group, a_state);
		}

		/**
		 * FO4VR's constructor.
		 */
		[[nodiscard]] BSShaderAccumulator* ctorVR()
		{
			using func_t = decltype(&BSShaderAccumulator::ctorVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281B790) };  // VR: checked
			return func(this);
		}

		/**
		 * Draws the shapes with alpha blending from the far ones to the near ones, with the groups that go between
		 * them.
		 */
		void RenderAlphaGeometry()
		{
			using func_t = decltype(&BSShaderAccumulator::RenderAlphaGeometry);
			static REL::Relocation<func_t> func{ REL::VariantID(1445970, 2317903, 0) };  // VR: broken (other arguments there)
			return func(this);
		}

		/**
		 * FO4VR's RenderAlphaGeometry, with the scene's render state.
		 */
		void RenderAlphaGeometryVR(BSShaderUtil::SceneRenderState* a_state)
		{
			using func_t = decltype(&BSShaderAccumulator::RenderAlphaGeometryVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x281E640) };  // VR: checked
			return func(this, a_state);
		}

		/**
		 * Draws what refracts the scene into the refraction normals, each of its two groups in a depth range of its own: the first only
		 * when the frame has drawn into them before. Always false. For the frame's draw; Refraction calls it. FO4VR draws them with
		 * RenderSubmissionThread::QueueRefraction, and nothing calls its RenderNormals, which takes the scene's render state too.
		 */
		bool RenderNormals(NiCamera* a_camera, float a_firstDepthMin, float a_firstDepthMax, float a_depthMin, float a_depthMax)
		{
			using func_t = decltype(&BSShaderAccumulator::RenderNormals);
			static REL::Relocation<func_t> func{ REL::VariantID(346618, 2317883, 0) };  // VR: broken (another argument there, and no caller)
			return func(this, a_camera, a_firstDepthMin, a_firstDepthMax, a_depthMin, a_depthMax);
		}

		/**
		 * Draws one pass group of the accumulator's batches (BSBatchRenderer::RenderBatches), or of the geometry group
		 * a_geometryGroup's unless that is 0xFFFFFFFF. FO4VR draws another way.
		 */
		void RenderBatches(std::int32_t a_group, bool a_alphaTest, std::uint32_t a_geometryGroup)
		{
			using func_t = decltype(&BSShaderAccumulator::RenderBatches);
			static REL::Relocation<func_t> func{ REL::VariantID(1048494, 2317894, 0) };  // VR: broken (other arguments there)
			return func(this, a_group, a_alphaTest, a_geometryGroup);
		}

		/**
		 * Adds up the results of the queries that ask how much of the sun is covered, once they are there: the
		 * brightness of the sun's glare follows them. FO4VR has its two halves apart: 0x281DCA0 asks for
		 * the queries' results, 0x281DD70 adds them up.
		 */
		void ResetSunOcclusion()
		{
			using func_t = decltype(&BSShaderAccumulator::ResetSunOcclusion);
			static REL::Relocation<func_t> func{ REL::VariantID(371166, 2317889, 0) };  // VR: broken (VR has none)
			return func(this);
		}

		// members
		std::uint32_t                                              sunPixelCount;             // 058
		bool                                                       waitingForSunQuery;        // 05C
		float                                                      percentSunOccludedStored;  // 060
		SunOcclusionTest                                           sunTests[3];               // 068
		bool                                                       firstPerson;               // 0B0
		bool                                                       zPrePass;                  // 0B1
		NiColorA                                                   silhouetteColor;           // 0B4
		bool                                                       renderDecals;              // 0C4
		BSBatchRenderer                                            batchRenderer;             // 0C8
		std::uint32_t                                              currentPass;               // 548
		std::uint32_t                                              currentBucket;             // 54C
		bool                                                       currentActive;             // 550
		ShadowSceneNode*                                           activeShadowSceneNode;     // 558
		REX::EnumSet<BSShaderManager::etRenderMode, std::uint32_t> renderMode;                // 560
		NiPointer<BSLight>                                         shadowLight;               // 568
		NiPoint3A                                                  eyePosition;               // 570
		std::uint32_t                                              depthPassIndex;            // 580
	};
	static_assert(sizeof(BSShaderAccumulator) == 0x590);
#endif

	/**
	 * What the passes of a GroupBatch are recorded with: the camera and the accumulator they belong to. The game makes one on its
	 * stack, and each batch keeps a copy. FO4VR only; it is not a BSShaderUtil::SceneRenderState. The name is ours.
	 */
	struct alignas(0x10) GroupBatchState
	{
	public:
		/**
		 * The game's constructor: the state for what a_accumulator holds, seen by a_camera. FO4VR only.
		 */
		GroupBatchState(NiCamera* a_camera, BSShaderAccumulator* a_accumulator)
		{
			using func_t = GroupBatchState* (*)(GroupBatchState*, NiCamera*, BSShaderAccumulator*);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2813060) };  // VR: checked
			func(this, a_camera, a_accumulator);
		}

		// members
		void*                unk000;         // 000
		BSShaderAccumulator* accumulator;    // 008
		float                unk010[3];      // 010
		std::uint32_t        unk01C;         // 01C
		std::uint32_t        unk020;         // 020
		std::uint32_t        unk024[2];      // 024
		std::uint8_t         unk02C[0x220];  // 02C
		bool                 alphaBlend;     // 24C - QueueGroup's third argument
		std::uint8_t         pad24D[3];      // 24D
		std::uint8_t         unk250[0x170];  // 250 - 16-byte vectors at first, so the state has to be aligned
		NiCamera*            camera;         // 3C0
		bool                 unk3C8;         // 3C8
	};
	static_assert(sizeof(GroupBatchState) == 0x3D0);

	/**
	 * The recorded draw of a group's passes: FO4VR records them in jobs and plays them back in the frame's draw. The
	 * name is ours.
	 */
	struct GroupBatch
	{
	public:
		/**
		 * Waits for the jobs that record the passes. Before the batch is drawn or its arrays are read. FO4VR only; the
		 * name is ours.
		 */
		void WaitForPackets()
		{
			using func_t = decltype(&GroupBatch::WaitForPackets);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x28AAD50) };  // VR: checked
			return func(this);
		}

		/**
		 * Records one pass, unless its shader has recorded it before, and hands the record to the shader. The jobs
		 * call it. FO4VR only; the name is ours.
		 */
		void RecordPass(std::int32_t a_index)
		{
			using func_t = decltype(&GroupBatch::RecordPass);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x28AAE20) };  // VR: checked
			return func(this, a_index);
		}

		/**
		 * Draws a run of recorded passes that have the same shaders. FO4VR only; the name is ours.
		 */
		static void DrawPackets(void** a_commandBuffers, std::uint32_t a_count, BSShaderUtil::SceneRenderState* a_state)
		{
			using func_t = decltype(&GroupBatch::DrawPackets);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x28AAF00) };  // VR: checked
			return func(a_commandBuffers, a_count, a_state);
		}

		// members
		GroupBatchState state;           // 000
		BSRenderPass**  passes;          // 3D0
		std::uint8_t    unk3D8[0x48];    // 3D8
		void**          commandBuffers;  // 420 - one for each pass, null while it isn't recorded
		std::uint8_t    unk428[0x18];    // 428
		void*           job;             // 440 - what WaitForPackets waits for
		std::uint8_t    unk448[0x38];    // 448
	};
	static_assert(sizeof(GroupBatch) == 0x480);

	/**
	 * What QueueGroup is called on is FO4VR's thread that draws, not a queue of batches.
	 *
	 * CHANGED: was a class of its own with QueueGroup alone.
	 */
	using GroupBatchQueue = RenderSubmissionThread;
}
