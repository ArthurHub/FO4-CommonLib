#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSShaderUtil.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmallIndexScatterTable.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class BSShaderMaterial;

	class BSShader;

	class BSShaderAccumulator;

	class BSRenderPass;

	struct PersistentPassList
	{
	public:
		// members
		BSRenderPass* head;  // 00
		BSRenderPass* tail;  // 08
	};
	static_assert(sizeof(PersistentPassList) == 0x10);

	class BSBatchRenderer
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBatchRenderer };
		static constexpr auto VTABLE{ VTABLE::BSBatchRenderer };

		enum class GEOMETRY_GROUP_ENUM : std::uint32_t
		{
			kNone = static_cast<std::underlying_type_t<GEOMETRY_GROUP_ENUM>>(-1),

			kLODLand = 0x0,
			kLODObjects = 0x1,
			kMultiIndexDecal = 0x2,
			kOpaqueDecal = 0x3,
			kBlendedDecal = 0x4,
			kRefrActive = 0x5,
			k1stPersonNonRefractive = 0x6,
			kFading = 0x7,
			kNoShadow = 0x8,
			kLowAniso = 0x9,
			kUnderwaterFog = 0xA,
			kSSLR = 0xB,
			kZOnly = 0xC,
			kPostZOnly = 0xD,
			kSkyClouds = 0xE,
			kSmoothAlphaTest = 0xF,
			kVATSMaskDepthOnly = 0x10,
			kVATSMask = 0x11,
			kSunGlare = 0x12,
			kBloodSpatter = 0x13,
			kZPrepass = 0x14,
			kWaterStencil = 0x15,
			kWaterDepth = 0x16,

			kTotal
		};

		struct CommandBufferPassesMapAccess;
		struct RenderPassMapAccess;

		struct CommandBufferPassesData
		{
		public:
			// members
			std::byte*               buffer[1u << 13];  // 00000
			std::byte**              currentBuffer;     // 10000
			CommandBufferPassesData* next;              // 10008
			std::uint32_t            frame;             // 10010
			std::uint32_t            ownerIndex;        // 10014
		};
		static_assert(sizeof(CommandBufferPassesData) == 0x10018);

		struct CommandBufferPassesDataEntry
		{
		public:
			// members
			CommandBufferPassesData* data;          // 00
			std::uint64_t            groupAndPass;  // 08
		};
		static_assert(sizeof(CommandBufferPassesDataEntry) == 0x10);

		class GeometryGroup
		{
		public:
			// members
			BSBatchRenderer*   batchRenderer;  // 00
			PersistentPassList passList;       // 08
			float              depth;          // 18
			std::uint32_t      count;          // 1C
			std::uint8_t       flags;          // 20
			std::int8_t        group;          // 21
		};
		static_assert(sizeof(GeometryGroup) == 0x28);

		class PassGroup
		{
		public:
			// members
			BSRenderPass* passHead;             // 00
			std::uint32_t passEnum;             // 08
			std::uint16_t nextPassGroup;        // 0C
			std::uint16_t commandBufferPasses;  // 0E
		};
		static_assert(sizeof(PassGroup) == 0x10);

		virtual ~BSBatchRenderer();  // 00

		BSTArray<PassGroup>                                                                             renderPasses[13];                                                 // 008
		BSTSmallIndexScatterTable<BSTArray<PassGroup>, RenderPassMapAccess>                             renderPassMap[13];                                                // 140
		std::uint32_t                                                                                   activePassIndexLists[13][2];                                      // 2E0
		std::uint32_t                                                                                   currentFirstPass;                                                 // 348
		std::uint32_t                                                                                   currentLastPass;                                                  // 34C
		bool                                                                                            autoClearPasses;                                                  // 350
		GeometryGroup*                                                                                  geometryGroups[std::to_underlying(GEOMETRY_GROUP_ENUM::kTotal)];  // 358
		GeometryGroup*                                                                                  alphaGroup;                                                       // 410
		std::uint32_t                                                                                   groupingAlphasGroupCount;                                         // 418
		GeometryGroup*                                                                                  groupingAlphasGroup;                                              // 420
		BSTArray<CommandBufferPassesDataEntry>                                                          commandBufferPasses;                                              // 428
		BSTSmallIndexScatterTable<BSTArray<CommandBufferPassesDataEntry>, CommandBufferPassesMapAccess> commandBufferPassMap;                                             // 440
		CommandBufferPassesData*                                                                        bufferPassesCurr;                                                 // 460
		CommandBufferPassesData*                                                                        bufferPassesHead;                                                 // 468
		CommandBufferPassesData**                                                                       bufferPassesTail;                                                 // 470
		std::uint32_t                                                                                   bufferPassesCurrAllocFrame;                                       // 478

		/**
		 * Ends the technique that is set and sets another. False when the shader can't: a_state has none then. FO4VR
		 * only; the name is ours.
		 */
		[[nodiscard]] static bool BeginPass(std::uint32_t a_technique, BSShader* a_shader, BSShaderUtil::SceneRenderState* a_state)
		{
			using func_t = decltype(&BSBatchRenderer::BeginPass);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2891280) };  // VR: checked
			return func(a_technique, a_shader, a_state);
		}

		/**
		 * Ends the technique that BeginPass has set. FO4VR only; the name is ours.
		 */
		static void EndPass(BSShaderUtil::SceneRenderState* a_state)
		{
			using func_t = decltype(&BSBatchRenderer::EndPass);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2891300) };  // VR: checked
			return func(a_state);
		}

		/**
		 * Draws one pass at once: the technique, unless it is set already, the material and the shape. False when the
		 * shader can't. For the frame's own draw.
		 */
		[[nodiscard]] static bool RenderPassImmediately(BSRenderPass* a_pass, std::uint32_t a_technique, bool a_alphaTest)
		{
			using func_t = decltype(&BSBatchRenderer::RenderPassImmediately);
			static REL::Relocation<func_t> func{ REL::VariantID(244233, 2318699, 0) };  // VR: broken (other arguments there)
			return func(a_pass, a_technique, a_alphaTest);
		}

		/**
		 * FO4VR's RenderPassImmediately: the technique is the pass' own.
		 */
		[[nodiscard]] static bool RenderPassImmediatelyVR(BSRenderPass* a_pass, bool a_alphaTest, BSShaderUtil::SceneRenderState* a_state)
		{
			using func_t = decltype(&BSBatchRenderer::RenderPassImmediatelyVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2891040) };  // VR: checked
			return func(a_pass, a_alphaTest, a_state);
		}

		/**
		 * How deep the next shape with alpha blending lies in the view, or the lowest float when none is left.
		 */
		[[nodiscard]] float GetNextAlphaDepth(const NiPoint3& a_viewDirection, float a_radiusMultiplier)
		{
			using func_t = decltype(&BSBatchRenderer::GetNextAlphaDepth);
			static REL::Relocation<func_t> func{ REL::VariantID(950597, 2318726, 0) };  // VR: broken (VR has none)
			return func(this, a_viewDirection, a_radiusMultiplier);
		}

		/**
		 * Draws the passes of one of the 13 pass groups, in the order they came in. a_geometryGroup is the
		 * geometry group whose command buffers are used, 0xFFFFFFFF for none. FO4VR draws another way.
		 */
		void RenderBatches(std::int32_t a_group, bool a_alphaTest, std::uint32_t a_geometryGroup)
		{
			using func_t = decltype(&BSBatchRenderer::RenderBatches);
			static REL::Relocation<func_t> func{ REL::VariantID(1083446, 2318697, 0) };  // VR: broken (VR has none)
			return func(this, a_group, a_alphaTest, a_geometryGroup);
		}

		/**
		 * The same, but in the order of the passes' techniques. FO4VR draws another way.
		 */
		void RenderBatchesInOrder(std::int32_t a_group, bool a_alphaTest)
		{
			using func_t = decltype(&BSBatchRenderer::RenderBatchesInOrder);
			static REL::Relocation<func_t> func{ REL::VariantID(1242640, 2318698, 0) };  // VR: broken (VR has none)
			return func(this, a_group, a_alphaTest);
		}

		/**
		 * Draws one pass and the passes chained behind it, and ends the shader's technique. The first argument isn't
		 * read. FO4VR draws another way.
		 */
		static void RenderPassImpl(void* a_unused, BSRenderPass* a_pass, std::uint32_t a_technique, bool a_alphaTest)
		{
			using func_t = decltype(&BSBatchRenderer::RenderPassImpl);
			static REL::Relocation<func_t> func{ REL::VariantID(1543785, 2318710, 0) };  // VR: broken (VR has none)
			return func(a_unused, a_pass, a_technique, a_alphaTest);
		}

		/**
		 * Ends the technique that is set (GetCurrentShader): the next pass sets its own. The engine's name is EndPass, as that of FO4VR's
		 * function above, which takes the draw state.
		 */
		static void EndCurrentPass()
		{
			using func_t = decltype(&BSBatchRenderer::EndCurrentPass);
			static REL::Relocation<func_t> func{ REL::VariantID(15937, 2318704, 0) };  // VR: broken (VR has none)
			return func();
		}

		/**
		 * RenderPassImmediately for a pass whose technique is set already: the material, unless it is set too, and the shape.
		 */
		static void RenderPassImmediatelySameTechnique(BSRenderPass* a_pass, bool a_alphaTest)
		{
			using func_t = decltype(&BSBatchRenderer::RenderPassImmediatelySameTechnique);
			static REL::Relocation<func_t> func{ REL::VariantID(403067, 2318700, 0) };  // VR: broken (VR has none)
			return func(a_pass, a_alphaTest);
		}

		/**
		 * The recorded command buffers of a pass in a group, null when there are none. With a_group -1 those of a_passGroup, by its own
		 * index. 1.10.984 and later never call it: RenderBatches has it inlined, so a hook on it sees nothing there.
		 */
		[[nodiscard]] CommandBufferPassesData* GetCommandBufferPasses(std::uint32_t a_group, std::uint32_t a_pass, const PassGroup* a_passGroup) const
		{
			using func_t = decltype(&BSBatchRenderer::GetCommandBufferPasses);
			static REL::Relocation<func_t> func{ REL::VariantID(481249, 2318733, 0) };  // VR: broken (VR has none)
			return func(this, a_group, a_pass, a_passGroup);
		}

		/**
		 * Adds a pass' command buffer to those of its pass in a group, which it makes or empties for this frame first. What finds no room
		 * is left out. The arguments but a_commandBuffer are GetCommandBufferPasses'. The game calls it on every flat version.
		 */
		void UpdateCommandBufferPasses(std::uint32_t a_group, std::uint32_t a_pass, std::byte* a_commandBuffer, PassGroup* a_passGroup)
		{
			using func_t = decltype(&BSBatchRenderer::UpdateCommandBufferPasses);
			static REL::Relocation<func_t> func{ REL::VariantID(336069, 2318732, 0) };  // VR: broken (VR has none)
			return func(this, a_group, a_pass, a_commandBuffer, a_passGroup);
		}

		/**
		 * The shader whose technique is set now, null after EndCurrentPass. A draw of one's own puts these three back as they were. FO4VR
		 * keeps them in the draw state.
		 */
		[[nodiscard]] static BSShader*& GetCurrentShader()
		{
			static REL::Relocation<BSShader**> data{ REL::VariantID(631319, 2713106, 0) };  // VR: broken (VR has none)
			return *data;
		}

		/**
		 * The technique that is set now.
		 */
		[[nodiscard]] static std::uint32_t& GetCurrentTechnique()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(850419, 2713107, 0) };  // VR: broken (VR has none)
			return *data;
		}

		/**
		 * The material that is set now.
		 */
		[[nodiscard]] static const BSShaderMaterial*& GetCurrentMaterial()
		{
			static REL::Relocation<const BSShaderMaterial**> data{ REL::VariantID(1069742, 2713109, 0) };  // VR: broken (VR has none)
			return *data;
		}
	};
	static_assert(sizeof(BSBatchRenderer) == 0x480);

	namespace BSMTAManager
	{
		enum class MODE
		{
			kIdle,
			kCollecting,
			kExecuting,
			kReplaying  // the threads are done, what they put off is registered. The name is ours
		};

		class CalculateBoneMatricesTask
		{
		public:
			// members
			BSGeometry* geometry;  // 0
		};
		static_assert(sizeof(CalculateBoneMatricesTask) == 0x8);

		class RegisterBatchRendererPassTask
		{
		public:
			// members
			BSBatchRenderer* batchRenderer;  // 00
			BSRenderPass*    renderPass;     // 08
		};
		static_assert(sizeof(RegisterBatchRendererPassTask) == 0x10);

		struct RegisterGeometryGroupPassTask
		{
		public:
			// members
			BSBatchRenderer*                                                  batchRenderer;  // 00
			BSRenderPass*                                                     renderPass;     // 08
			BSBatchRenderer::GeometryGroup*                                   geometryGroup;  // 10
			REX::EnumSet<BSBatchRenderer::GEOMETRY_GROUP_ENUM, std::uint32_t> group;          // 18
			bool                                                              addToFront;     // 1C
		};
		static_assert(sizeof(RegisterGeometryGroupPassTask) == 0x20);

		class JobData
		{
		public:
			// members
			BSTArray<RegisterBatchRendererPassTask> registerBatchRendererPasses;  // 00
			BSTArray<RegisterGeometryGroupPassTask> registerGeometryGroupPasses;  // 18
			BSEventFlag                             finishedEvent;                // 30
		};
		static_assert(sizeof(JobData) == 0x38);

		class RegisterObjectTask
		{
		public:
			// members
			BSGeometry*                     geometry;                        // 00
			std::int32_t                    groupingAlphas;                  // 08
			BSBatchRenderer::GeometryGroup* currentAlphaGroup;               // 10
			bool                            alphaGroupZPrePass;              // 18
			JobData*                        owner;                           // 20
			std::uint32_t                   registerBatchRendererPassIndex;  // 28
			std::uint32_t                   registerBatchRendererPassCount;  // 2C
			std::uint32_t                   registerGeometryGroupPassIndex;  // 30
			std::uint32_t                   registerGeometryGroupPassCount;  // 34
		};
		static_assert(sizeof(RegisterObjectTask) == 0x38);

		/**
		 * The accumulator the threads fill. Null outside the threaded accumulation.
		 */
		[[nodiscard]] inline BSShaderAccumulator*& GetShaderAccumulator()
		{
			static REL::Relocation<BSShaderAccumulator**> data{ REL::VariantID(1301235, 2712963, 0x6886C70) };  // VR: checked
			return *data;
		}

		/**
		 * The registrations the threads could not do themselves, which RegisterObjects works off.
		 */
		[[nodiscard]] inline BSTArray<RegisterObjectTask>& GetProxyRegisterObjectTasks()
		{
			static REL::Relocation<BSTArray<RegisterObjectTask>*> data{ REL::VariantID(377203, 2712969, 0x6886C90) };  // VR: checked
			return *data;
		}

		/**
		 * Registers the objects of one job's culling group with the job's accumulator. A job calls it.
		 */
		inline void RegisterObjects(JobData& a_data)
		{
			using func_t = decltype(&RegisterObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(883019, 2318478) };  // VR: checked
			return func(a_data);
		}

		/**
		 * Whether shapes are registered on threads.
		 */
		[[nodiscard]] inline bool QEnabled()
		{
			using func_t = decltype(&QEnabled);
			static REL::Relocation<func_t> func{ REL::VariantID(1497973, 2318467, 0x28751D0) };  // VR: checked
			return func();
		}

		/**
		 * Starts to collect a_accumulator's shapes for the threads: the counterpart of EndAccumulation. The name is ours.
		 */
		inline void StartAccumulation(BSShaderAccumulator* a_accumulator)
		{
			using func_t = decltype(&StartAccumulation);
			static REL::Relocation<func_t> func{ REL::VariantID(312795, 2318473, 0x28755C0) };  // VR: checked
			return func(a_accumulator);
		}

		/**
		 * How far the threaded registration is. kIdle outside of BSCullingGroup::AccumulatePasses.
		 */
		[[nodiscard]] inline MODE& GetMode()
		{
			static REL::Relocation<MODE*> data{ REL::RelocationID(181368, 2712965) };  // VR: tested
			return *data;
		}
	}
}
