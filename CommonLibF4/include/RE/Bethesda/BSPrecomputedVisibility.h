#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPreCulledObjects.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/IOTask.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSFadeNode;
	class BSShadowDirectionalLight;
	class NiCamera;

	class NiAVObject;
}

namespace RE::BSPrecomputedVisibility
{
	struct BackgroundQuery;

	/**
	 * The precomputed visibility (previs) of the loaded cells.
	 */
	class MultiCellVisibilityData
	{
	public:
		/**
		 * A cell with visibility data, and its form ID. 0x10 bytes.
		 */
		struct CellVisibilityDataRecord;

		/**
		 * A moving object to add to the data or to take out. 0x10 bytes.
		 */
		struct PendingDynamicObjectUpdate;

		class TomeCollectionBuildTask;

		/**
		 * What FO4VR's DoQuery asks, and the lists that get the answers. The game fills it for each frame with its own lists, those
		 * of BSPreCulledObjects::GetVisibleObjects, GetDynamicObjectsVR and their neighbours.
		 */
		struct QueryParams
		{
		public:
			using ObjectList = BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaHeapAlloc, 512>;

			enum class FLAG : std::uint32_t
			{
				kShadows = 1 << 0,
				kRain = 1 << 1
			};

			// members
			BSTArray<BSPreCulledObjects::VisibleShadowObject>* shadowIDs;       // 00
			ObjectList*                                        shadowObjects;   // 08
			BSShadowDirectionalLight*                          shadowLight;     // 10
			float                                              shadowDistance;  // 18 - 0 or less for no limit
			std::uint32_t                                      cascades;        // 1C - a bit for each of the light's
			BSTArray<std::uint32_t>*                           rainIDs;         // 20
			ObjectList*                                        rainObjects;     // 28
			NiPoint3                                           rainDirection;   // 30
			float                                              rainDistance;    // 3C - the rain is only asked for above 0
			BSTArray<std::uint32_t>*                           visibleIDs;      // 40
			ObjectList*                                        visibleObjects;  // 48
			NiCamera*                                          camera;          // 50
			REX::EnumSet<FLAG, std::uint8_t>                   flags;           // 58
		};
		static_assert(sizeof(QueryParams) == 0x60);

		MultiCellVisibilityData() = delete;
		MultiCellVisibilityData(const MultiCellVisibilityData&) = delete;
		MultiCellVisibilityData& operator=(const MultiCellVisibilityData&) = delete;

		[[nodiscard]] static MultiCellVisibilityData* GetSingleton()
		{
			static REL::Relocation<MultiCellVisibilityData**> singleton{ REL::RelocationID(787073, 2689095, 787073, 4796381) };  // VR: tested
			return *singleton;
		}

		/**
		 * Registers an object that moves, so that it isn't culled by the cell it was placed in.
		 */
		void RegisterDynamicObject(NiAVObject* a_object)
		{
			using func_t = decltype(&MultiCellVisibilityData::RegisterDynamicObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(272586, 2317373) };  // VR: checked
			return func(this, a_object);
		}

		void UnregisterDynamicObject(NiAVObject* a_object)
		{
			using func_t = decltype(&MultiCellVisibilityData::UnregisterDynamicObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(697930, 2317374) };  // VR: checked
			return func(this, a_object);
		}

		/**
		 * Whether the cell with this form ID is culled by its precomputed visibility now.
		 */
		[[nodiscard]] bool IsCellVisibilityActive(std::uint32_t a_cellID)
		{
			using func_t = decltype(&MultiCellVisibilityData::IsCellVisibilityActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(708710, 2317378) };  // VR: checked
			return func(this, a_cellID);
		}

		/**
		 * Starts the jobs that ask what a camera sees; DoQuery waits for them.
		 */
		void LaunchQuery(NiCamera* a_camera)
		{
			using func_t = decltype(&MultiCellVisibilityData::LaunchQuery);
			static REL::Relocation<func_t> func{ REL::VariantID(1276848, 2317367, 0x277CDB0) };  // VR: checked
			return func(this, a_camera);
		}

		/**
		 * Gives the objects a camera sees by the cells' precomputed visibility, those whose shadow it sees, and those
		 * the rain map needs: the static ones by their IDs, the moving ones in lists of the culling's. False without
		 * visibility data. FO4VR's is DoQueryVR.
		 */
		[[nodiscard]] bool DoQuery(NiCamera* a_camera, BSTArray<std::uint32_t>& a_visibleIDs, void* a_visibleObjects, bool a_shadow, const NiPoint3& a_lightDirection, float a_shadowFar, BSTArray<std::uint32_t>& a_shadowIDs, void* a_shadowObjects, bool a_rain, const NiPoint3& a_rainDirection, float a_rainFar, BSTArray<std::uint32_t>& a_rainIDs, void* a_rainObjects)
		{
			using func_t = decltype(&MultiCellVisibilityData::DoQuery);
			static REL::Relocation<func_t> func{ REL::VariantID(903843, 2317368, 0) };  // VR: broken (other arguments there)
			return func(this, a_camera, a_visibleIDs, a_visibleObjects, a_shadow, a_lightDirection, a_shadowFar, a_shadowIDs, a_shadowObjects, a_rain, a_rainDirection, a_rainFar, a_rainIDs, a_rainObjects);
		}

		/**
		 * FO4VR's DoQuery: all of it in one struct.
		 */
		[[nodiscard]] bool DoQueryVR(QueryParams& a_params)
		{
			using func_t = decltype(&MultiCellVisibilityData::DoQueryVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x277D010) };  // VR: checked
			return func(this, a_params);
		}

		/**
		 * The constructor.
		 */
		[[nodiscard]] MultiCellVisibilityData* ctor()
		{
			using func_t = decltype(&MultiCellVisibilityData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1068766, 2317361) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes the visibility data over that a job has built for the cells loaded now, once it is there and no query runs.
		 */
		void TrySwapTomes()
		{
			using func_t = decltype(&MultiCellVisibilityData::TrySwapTomes);
			static REL::Relocation<func_t> func{ REL::VariantID(1377511, 2317369, 0x277DA00) };  // VR: checked
			return func(this);
		}

		// members
		std::uint64_t          unk000;             // 00
		BSCriticalSection      updateAllLock;      // 08
		BSSpinLock             updateTomeLock;     // 30
		BSNonReentrantSpinLock updateDynamicLock;  // 38
		BSEventFlag            queryDoneEvent;     // 40
		void*                  queryJobList;       // 48
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		BSEventFlag                          unk050;                       // 50 - this and the next are made and never used
		BSEventFlag                          unk058;                       // 58
		void*                                shadowQueryJobList;           // 60
		void*                                rainQueryJobList;             // 68
		std::uint8_t                         duplicateMask[0x10];          // 70
		BSTArray<CellVisibilityDataRecord>   activeCells;                  // 80
		std::uint8_t                         unk098[0x60];                 // 98 - the moving objects' set
		BSTArray<PendingDynamicObjectUpdate> pendingDynamicObjectUpdates;  // F8
		NiPointer<TomeCollectionBuildTask>   tomeCollectionBuildTask;      // 110
		const void*                          singleCellTome;               // 118
		void*                                tomeCollection;               // 120
		void*                                pendingTomeCollection;        // 128
		void*                                shadowCuller;                 // 130 - what DoQueryVR finds shadow casters with
		void*                                rainCuller;                   // 138 - the same for the rain
		std::uint32_t                        queryMode;                    // 140
		bool                                 isPaused;                     // 144
		bool                                 cellsChanged;                 // 145
		void*                                unk148;                       // VR 148 - another job of LaunchQuery's
		BackgroundQuery*                     cameraQueries;                // VR 150 - 1 or 4
		void*                                shadowQueries;                // VR 158 - 5, 0x19050 each
		void*                                rainQueries;                  // VR 160 - 5 more of the same
		void*                                occlusionBuffer;              // VR 168 - an Umbra::OcclusionBuffer: the last result, changed with cameraQueries[0]'s
		void*                                shadowSplitJobList;           // VR 170
		BSSpinLock                           unk178;                       // VR 178
#else
		BSEventFlag                          shadowQueryDoneEvent;         // 50
		void*                                shadowQueryJobList;           // 58
		std::uint8_t                         duplicateMask[0x10];          // 60
		BSTArray<CellVisibilityDataRecord>   activeCells;                  // 70
		std::uint8_t                         unk088[0x30];                 // 88 - the moving objects' set
		BSTArray<PendingDynamicObjectUpdate> pendingDynamicObjectUpdates;  // B8
		NiPointer<TomeCollectionBuildTask>   tomeCollectionBuildTask;      // D0
		const void*                          singleCellTome;               // D8
		void*                                tomeCollection;               // E0
		void*                                pendingTomeCollection;        // E8
		std::uint8_t                         unk0F0[0x10];                 // F0
		std::uint32_t                        queryMode;                    // 100
		bool                                 isPaused;                     // 104
		bool                                 cellsChanged;                 // 105
		BackgroundQuery*                     cameraQueries;                // 108 - 4
		void*                                shadowQueries;                // 110 - 5, 0x19038 each
		void*                                occlusionBuffer;              // 118 - an Umbra::OcclusionBuffer: the last result, changed with cameraQueries[0]'s
#endif
	};

	/**
	 * A job's part of the question what the camera sees.
	 */
	struct BackgroundQuery
	{
	public:
		/**
		 * The job: asks for its part of the view. The name is ours.
		 */
		static void Run(BackgroundQuery* a_query)
		{
			using func_t = decltype(&BackgroundQuery::Run);
			static REL::Relocation<func_t> func{ REL::VariantID(868835, 2317385, 0x27871A0) };  // VR: checked
			return func(a_query);
		}

		/**
		 * The deleting destructor: with bit 0 it frees the memory, with bit 1 the object is an array.
		 */
		[[nodiscard]] void* dtor(std::uint32_t a_flags)
		{
			using func_t = decltype(&BackgroundQuery::dtor);
			static REL::Relocation<func_t> func{ REL::VariantID(1396211, 2317433, 0x27854D0) };  // VR: checked
			return func(this, a_flags);
		}

		// members
		std::uint8_t   query[0x19000];    // 00000 - an Umbra::Query
		std::uint8_t   transform[0x200];  // 19000 - the camera's matrices for the library
		std::uint32_t* visibleBits;       // 19200 - a bit for each object
		void*          occlusionBuffer;   // 19208 - an Umbra::OcclusionBuffer
		std::int32_t   error;             // 19210 - 0 for success
		std::uint32_t  part;              // 19214 - which part of the view this one looks at
		std::int32_t   objectCount;       // 19218
	};
	static_assert(sizeof(BackgroundQuery) == 0x19220);

	/**
	 * The resource database of the cells' precomputed visibility files.
	 */
	namespace BSVisDB
	{
		/**
		 * Loads a cell's precomputed visibility file, unless it is loaded, and waits for it. a_handle is the
		 * database's handle, 8 bytes that begin as zero.
		 */
		[[nodiscard]] inline BSResource::ErrorCode Demand(const char* a_path, void* a_handle)
		{
			using func_t = decltype(&Demand);
			static REL::Relocation<func_t> func{ REL::RelocationID(51152, 2318167) };  // VR: checked
			return func(a_path, a_handle);
		}

		/**
		 * Demand without the wait: the handle is filled in when the file is there.
		 */
		[[nodiscard]] inline BSResource::ErrorCode Request(const char* a_path, void* a_handle, std::uint32_t a_priority)
		{
			using func_t = BSResource::ErrorCode (*)(const char*, void*, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1474803, 2318165) };  // VR: checked
			return func(a_path, a_handle, a_priority);
		}

		/**
		 * The same by the file's resource ID.
		 */
		[[nodiscard]] inline BSResource::ErrorCode Request(const BSResource::ID& a_id, void* a_handle, std::uint32_t a_priority)
		{
			using func_t = BSResource::ErrorCode (*)(const BSResource::ID&, void*, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(610876, 2318164) };  // VR: checked
			return func(a_id, a_handle, a_priority);
		}
	}

	/**
	 * An object to test, with its bound.
	 */
	struct VisibilityRenderData
	{
	public:
		// members
		NiPoint3                         center;  // 00
		float                            radius;  // 0C
		BSPreCulledObjects::ObjectRecord record;  // 10
	};
	static_assert(sizeof(VisibilityRenderData) == 0x20);

	/**
	 * Whether a box is visible in the shadow query's occlusion buffer, whose type isn't mapped.
	 */
	[[nodiscard]] inline bool TestShadowCasterAABB(void* a_query, const NiPoint3& a_min, const NiPoint3& a_max)
	{
		using func_t = decltype(&TestShadowCasterAABB);
		static REL::Relocation<func_t> func{ REL::VariantID(904323, 2319607, 0x28E9630) };  // VR: checked
		return func(a_query, a_min, a_max);
	}

	/**
	 * What FO4VR's TestDynamicObjectVR asks, and the lists that get the shapes. DoQueryVR makes one of MultiCellVisibilityData's
	 * members and its QueryParams. The name is ours.
	 */
	struct DynamicObjectQuery
	{
	public:
		using ObjectList = MultiCellVisibilityData::QueryParams::ObjectList;

		// members
		void*         shadowCuller;     // 00 - null when no shadows are asked for
		ObjectList*   shadowObjects;    // 08
		void*         rainCuller;       // 10 - null when no rain is asked for
		ObjectList*   rainObjects;      // 18 - the shapes below a fade node; others the rain sees go into shadowObjects
		void*         occlusionBuffer;  // 20 - with null the camera sees nothing
		ObjectList*   visibleObjects;   // 28
		NiCamera*     camera;           // 30
		std::uint32_t flags;            // 38 - bit 0: a fade node that is seen gets BSFadeNode::OnVisible, not only its fade in
	};
	static_assert(sizeof(DynamicObjectQuery) == 0x40);

	/**
	 * Whether a shape below a fade node is visible: TestDynamicObject's call for each on 1.10.163. a_functor holds what that
	 * call has set up. From 1.10.984 on it is TestFadeNodeGeometries, for all of a node's shapes. On FO4VR a_functor is a
	 * DynamicObjectQuery*, whose lists get the shape, and a bool*, set when it has something to draw; the result is always true.
	 */
	[[nodiscard]] inline bool TestFadeNodeGeometry(void* a_functor, const VisibilityRenderData& a_object)
	{
		using func_t = decltype(&TestFadeNodeGeometry);
		static REL::Relocation<func_t> func{ REL::VariantID(1379163, 0, 0x2780080) };  // VR: tested
		return func(a_functor, a_object);
	}

	/**
	 * The same for TestDynamicShadowCaster, on 1.10.163. From 1.10.984 on it is TestFadeNodeShadowCasterGeometries; FO4VR has
	 * another query.
	 */
	[[nodiscard]] inline bool TestFadeNodeShadowCasterGeometry(void* a_functor, const VisibilityRenderData& a_object)
	{
		using func_t = decltype(&TestFadeNodeShadowCasterGeometry);
		static REL::Relocation<func_t> func{ REL::VariantID(287701, 0, 0) };  // VR: broken (VR has none)
		return func(a_functor, a_object);
	}

	/**
	 * Tests each shape of a fade node's list and puts the answers where a_functor says: TestDynamicObject's call from 1.10.984 on.
	 * FO4VR has it, with TestFadeNodeGeometry's a_functor, and never calls it. The name is ours.
	 */
	inline void TestFadeNodeGeometries(BSFadeNode* a_node, void* a_functor)
	{
		using func_t = decltype(&TestFadeNodeGeometries);
		static REL::Relocation<func_t> func{ REL::VariantID(0, 2317408, 0x27820A0) };  // VR: checked
		return func(a_node, a_functor);
	}

	/**
	 * The same for TestDynamicShadowCaster. The name is ours.
	 */
	inline void TestFadeNodeShadowCasterGeometries(BSFadeNode* a_node, void* a_functor)
	{
		using func_t = decltype(&TestFadeNodeShadowCasterGeometries);
		static REL::Relocation<func_t> func{ REL::VariantID(0, 2317410, 0) };  // VR: broken (VR has none)
		return func(a_node, a_functor);
	}

	/**
	 * Whether an object that isn't part of the precomputed visibility can be seen this frame. a_occlusionBuffer is
	 * the visibility library's; a_visible gets the shapes that are seen, a_bounds their boxes, both may be null.
	 * FO4VR's is TestDynamicObjectVR.
	 */
	[[nodiscard]] inline bool TestDynamicObject(NiCamera* a_camera, NiAVObject* a_object, void* a_occlusionBuffer, bool a_updateFadeNodes, BSTArray<BSPreCulledObjects::ObjectRecord>* a_visible, void* a_bounds)
	{
		using func_t = decltype(&TestDynamicObject);
		static REL::Relocation<func_t> func{ REL::VariantID(548073, 2317412, 0) };  // VR: broken (other arguments there)
		return func(a_camera, a_object, a_occlusionBuffer, a_updateFadeNodes, a_visible, a_bounds);
	}

	/**
	 * FO4VR's TestDynamicObject, for the camera, the shadows and the rain at once. True when the camera sees the object; for a fade
	 * node the shadows or the rain are enough. The lists get the shapes: none may be null whose question is asked.
	 */
	[[nodiscard]] inline bool TestDynamicObjectVR(NiAVObject* a_object, DynamicObjectQuery* a_query)
	{
		using func_t = decltype(&TestDynamicObjectVR);
		static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x277FAC0) };  // VR: tested
		return func(a_object, a_query);
	}

	/**
	 * TestDynamicObject for every object of RegisterDynamicObject: DoQuery's part for what moves. The name is ours.
	 */
	inline void TestDynamicObjects(MultiCellVisibilityData* a_data, NiCamera* a_camera, void* a_occlusionBuffer, bool a_updateFadeNodes, BSTArray<BSPreCulledObjects::ObjectRecord>* a_visible, void* a_bounds)
	{
		using func_t = decltype(&TestDynamicObjects);
		static REL::Relocation<func_t> func{ REL::VariantID(162587, 2317383, 0) };  // VR: broken (VR has none)
		return func(a_data, a_camera, a_occlusionBuffer, a_updateFadeNodes, a_visible, a_bounds);
	}

	/**
	 * The same for a shadow caster. FO4VR's TestDynamicObjectVR tests them too.
	 */
	[[nodiscard]] inline bool TestDynamicShadowCaster(NiCamera* a_camera, NiAVObject* a_object, void* a_shadowCuller, bool a_updateFadeNodes, BSTArray<BSPreCulledObjects::ObjectRecord>* a_visible, void* a_bounds)
	{
		using func_t = decltype(&TestDynamicShadowCaster);
		static REL::Relocation<func_t> func{ REL::VariantID(904058, 2317414, 0) };  // VR: broken (VR has none)
		return func(a_camera, a_object, a_shadowCuller, a_updateFadeNodes, a_visible, a_bounds);
	}
}

namespace RE
{
	namespace BSPrecomputedVisibility
	{
		/**
		 * An IOTask of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) MultiCellVisibilityData::TomeCollectionBuildTask :
			public IOTask  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSPrecomputedVisibility__MultiCellVisibilityData__TomeCollectionBuildTask };
			static constexpr auto VTABLE{ VTABLE::BSPrecomputedVisibility__MultiCellVisibilityData__TomeCollectionBuildTask };

			// override (IOTask)
			~TomeCollectionBuildTask() override;  // 00
			void Run() override;                  // 02
			void Finish() override;               // 03
			void GenerateKey() override;          // 08

			// members
			std::uint8_t unk40[0x28];  // 40
		};
		static_assert(sizeof(MultiCellVisibilityData::TomeCollectionBuildTask) == 0x68);
	}

	/**
	 * The library that answers the precomputed visibility's queries.
	 */
	namespace Umbra
	{

		/**
		 * The depth the visibility library has drawn the scene's occluders with. The object starts at the next multiple of 16; its byte at 598
		 * is false until a query has filled it, and every box counts as visible then. The other fields are not mapped.
		 */
		class OcclusionBuffer
		{
		public:
			/**
			 * Whether a box may be seen past the occluders: 0 when it is hidden. With bit 0 of a_flags a result of 3 says
			 * that nothing covers any of it.
			 */
			[[nodiscard]] std::uint32_t TestAABBVisibility(const NiPoint3& a_min, const NiPoint3& a_max, std::uint32_t a_flags, float* a_contribution)
			{
				using func_t = decltype(&OcclusionBuffer::TestAABBVisibility);
				static REL::Relocation<func_t> func{ REL::VariantID(29920, 2319633, 0x28F1000) };  // VR: checked
				return func(this, a_min, a_max, a_flags, a_contribution);
			}

			/**
			 * The constructor. The game gives it 0x10800 bytes.
			 */
			[[nodiscard]] OcclusionBuffer* ctor()
			{
				using func_t = decltype(&OcclusionBuffer::ctor);
				static REL::Relocation<func_t> func{ REL::VariantID(844204, 2319557, 0x28E0420) };  // VR: checked
				return func(this);
			}
		};

		/**
		 * A query of the visibility library. Its fields are not mapped.
		 */
		class QueryExt
		{
		public:
			/**
			 * Fills the shadow culler with what the camera sees, so that casters whose shadow falls elsewhere are left
			 * out. 0 for success.
			 */
			[[nodiscard]] std::int32_t queryShadowCullerInternal(void* a_culler, const void* a_visibility, const void* a_camera, const NiPoint3& a_lightDirection, const void* a_receivers, std::int32_t a_receiverCount, const float* a_maxDistance, std::int32_t a_flags, const void* a_cascades, std::int32_t a_cascadeCount)
			{
				using func_t = decltype(&QueryExt::queryShadowCullerInternal);
				static REL::Relocation<func_t> func{ REL::RelocationID(507955, 2319587) };  // VR: checked
				return func(this, a_culler, a_visibility, a_camera, a_lightDirection, a_receivers, a_receiverCount, a_maxDistance, a_flags, a_cascades, a_cascadeCount);
			}
		};

		/**
		 * A camera's matrices for the visibility library. Its fields are not mapped.
		 */
		class CameraTransform
		{
		public:
			/**
			 * The constructor.
			 */
			[[nodiscard]] CameraTransform* ctor()
			{
				using func_t = decltype(&CameraTransform::ctor);
				static REL::Relocation<func_t> func{ REL::VariantID(66055, 2319545, 0x28DF490) };  // VR: checked
				return func(this);
			}
		};

		/**
		 * The work space of a question to the visibility library. Its fields are not mapped.
		 */
		class Query
		{
		public:
			/**
			 * The constructor for a question without data yet. The game gives it 0x19000 bytes, aligned to 16. 1.10.163
			 * has it inlined.
			 */
			[[nodiscard]] Query* ctor()
			{
				using func_t = decltype(&Query::ctor);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 2319564, 0) };  // VR: broken (VR has none)
				return func(this);
			}
		};

		/**
		 * Which parts of the shadow map the camera needs. Its fields are not mapped.
		 */
		class ReceiverMask
		{
		public:
			/**
			 * Marks where on the shadow map a box the camera sees gets shadows. False when it lies outside. The name is
			 * ours.
			 */
			[[nodiscard]] bool AddReceiver(const NiPoint3& a_min, const NiPoint3& a_max)
			{
				using func_t = decltype(&ReceiverMask::AddReceiver);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 2319582, 0) };  // VR: broken (VR has none)
				return func(this, a_min, a_max);
			}
		};
	}

	class BSLight;

	/**
	 * Runs the queries of the precomputed visibility for moving objects as jobs. While they run, the lights' lists are changed
	 * through it: each thread notes its changes, and one thread makes them afterwards.
	 */
	class BSDynamicObjectQueryManager
	{
	public:
		/**
		 * Whether the queries run as jobs. Main::StartUp sets it.
		 */
		[[nodiscard]] static bool QEnabled()
		{
			using func_t = decltype(&BSDynamicObjectQueryManager::QEnabled);
			static REL::Relocation<func_t> func{ REL::VariantID(342533, 2318556, 0x288A360) };  // VR: checked
			return func();
		}

		/**
		 * Whether queries are running now, so that a change of a light list has to be queued.
		 */
		[[nodiscard]] static bool QActive()
		{
			using func_t = decltype(&BSDynamicObjectQueryManager::QActive);
			static REL::Relocation<func_t> func{ REL::VariantID(781609, 2318557, 0x288A370) };  // VR: checked
			return func();
		}

		/**
		 * Notes on this thread's list that a_node gets a_light (BSLight::AddFadeNode). For the job threads while QActive.
		 */
		static void AddFadeNodeToLight(BSLight* a_light, BSFadeNode* a_node)
		{
			using func_t = decltype(&BSDynamicObjectQueryManager::AddFadeNodeToLight);
			static REL::Relocation<func_t> func{ REL::VariantID(1524569, 2318562, 0x288A630) };  // VR: checked
			return func(a_light, a_node);
		}

		/**
		 * Notes on this thread's list that a_node's light list ends (BSShaderPropertyLightData::RemoveFencedLights). For the job threads
		 * while QActive.
		 */
		static void RemoveFencedLights(BSFadeNode* a_node)
		{
			using func_t = decltype(&BSDynamicObjectQueryManager::RemoveFencedLights);
			static REL::Relocation<func_t> func{ REL::VariantID(553844, 2318563, 0x288A690) };  // VR: checked
			return func(a_node);
		}

		/**
		 * Makes the noted changes of every thread, once the queries are done: all the additions, then the removals. FO4VR's is
		 * FinishQueriesVR.
		 */
		static void ProcessDeferredTasks()
		{
			using func_t = decltype(&BSDynamicObjectQueryManager::ProcessDeferredTasks);
			static REL::Relocation<func_t> func{ REL::VariantID(1548960, 2318569, 0) };  // VR: broken (VR has none)
			return func();
		}

		/**
		 * FO4VR's last job of the queries: takes over their results, makes the noted changes as ProcessDeferredTasks does, frees the lists
		 * and ends QActive. The name is ours.
		 */
		static void FinishQueriesVR(void* a_unused)
		{
			using func_t = decltype(&BSDynamicObjectQueryManager::FinishQueriesVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x288ACD0) };  // VR: checked
			return func(a_unused);
		}
	};
}
