#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	class AnimVariableCacheInfo;
	class BSAnimationGraphChannel;
	class BShkbAnimationGraph;
	class bhkWorld;
	class hkbVariableValue;
	class hkbAnimationBindingWithTriggers;
	class NiAVObject;

	enum class IO_TASK_PRIORITY;

	struct SubgraphHandle;
	struct SubgraphIdentifier;

	/**
	 * The functors the engine runs over a manager's graphs (BSAnimationGraphManager::ForEachAnimationGraph). Each calls one
	 * BSIRagdollDriver function of a graph. The doc of each says which.
	 */
	namespace RagdollSystemUtils
	{
		/**
		 * Sets hasRagdoll when a graph has a ragdoll (HasRagdollImpl) and stops there.
		 */
		struct HasRagdollFunctor
		{
		public:
			/**
			 * Runs on one graph (a null one is skipped). Returns true to go on to the next graph.
			 */
			bool operator()(BSTSmartPointer<BShkbAnimationGraph>& a_graph)
			{
				using func_t = bool (*)(HasRagdollFunctor*, BSTSmartPointer<BShkbAnimationGraph>&);
				static REL::Relocation<func_t> func{ REL::VariantID(1399095, 2214608, 0x8118A0) };  // VR: tested
				return func(this, a_graph);
			}

			// members
			bool hasRagdoll{ false };  // 0
		};
		static_assert(sizeof(HasRagdollFunctor) == 0x1);

		/**
		 * Adds each graph's ragdoll to its physics world (AddRagdollToPhysicsWorldImpl); added is set once any call returns true.
		 */
		struct AddRagdollToWorldFunctor
		{
		public:
			/**
			 * Runs on one graph (a null one is skipped). Returns true to go on to the next graph.
			 */
			bool operator()(BSTSmartPointer<BShkbAnimationGraph>& a_graph)
			{
				using func_t = bool (*)(AddRagdollToWorldFunctor*, BSTSmartPointer<BShkbAnimationGraph>&);
				static REL::Relocation<func_t> func{ REL::VariantID(1039942, 2214610, 0x811940) };  // VR: tested
				return func(this, a_graph);
			}

			// members
			bool added{ false };  // 0
		};
		static_assert(sizeof(AddRagdollToWorldFunctor) == 0x1);

		/**
		 * Takes each graph's ragdoll out of its physics world (RemoveRagdollFromPhysicsWorldImpl); removed is set once any call returns true.
		 */
		struct RemoveRagdollFromWorldFunctor
		{
		public:
			/**
			 * Runs on one graph (a null one is skipped). Returns true to go on to the next graph.
			 */
			bool operator()(BSTSmartPointer<BShkbAnimationGraph>& a_graph)
			{
				using func_t = bool (*)(RemoveRagdollFromWorldFunctor*, BSTSmartPointer<BShkbAnimationGraph>&);
				static REL::Relocation<func_t> func{ REL::VariantID(428366, 2214609, 0x8118F0) };  // VR: tested
				return func(this, a_graph);
			}

			// members
			bool removed{ false };  // 0
		};
		static_assert(sizeof(RemoveRagdollFromWorldFunctor) == 0x1);

		/**
		 * Gives each graph the physics world `world` (SetPhysicsWorldImpl) and sets done. A graph without a world can't take its ragdoll out of one.
		 */
		struct SetPhysicsWorldFunctor
		{
		public:
			/**
			 * Runs on one graph (a null one is skipped). Returns true to go on to the next graph.
			 */
			bool operator()(BSTSmartPointer<BShkbAnimationGraph>& a_graph)
			{
				using func_t = bool (*)(SetPhysicsWorldFunctor*, BSTSmartPointer<BShkbAnimationGraph>&);
				static REL::Relocation<func_t> func{ REL::VariantID(69396, 2214611, 0x811990) };  // VR: tested
				return func(this, a_graph);
			}

			// members
			bhkWorld* world{ nullptr };  // 0
			bool      done{ false };     // 8
		};
		static_assert(sizeof(SetPhysicsWorldFunctor) == 0x10);

		/**
		 * Resets each graph's ragdoll driver (ResetDriversImpl) and sets done.
		 */
		struct ResetDriversFunctor
		{
		public:
			/**
			 * Runs on one graph (a null one is skipped). Returns true to go on to the next graph.
			 */
			bool operator()(BSTSmartPointer<BShkbAnimationGraph>& a_graph)
			{
				using func_t = bool (*)(ResetDriversFunctor*, BSTSmartPointer<BShkbAnimationGraph>&);
				static REL::Relocation<func_t> func{ REL::VariantID(1385332, 2214612, 0x8119C0) };  // VR: checked
				return func(this, a_graph);
			}

			// members
			bool done{ false };  // 0
		};
		static_assert(sizeof(ResetDriversFunctor) == 0x1);

		/**
		 * Calls each graph's UpdateRagdollConstraintsImpl and sets done.
		 */
		struct UpdateRagdollConstraints
		{
		public:
			/**
			 * Runs on one graph (a null one is skipped). Returns true to go on to the next graph.
			 */
			bool operator()(BSTSmartPointer<BShkbAnimationGraph>& a_graph)
			{
				using func_t = bool (*)(UpdateRagdollConstraints*, BSTSmartPointer<BShkbAnimationGraph>&);
				static REL::Relocation<func_t> func{ REL::VariantID(853503, 2214614, 0x811A20) };  // VR: checked
				return func(this, a_graph);
			}

			// members
			bool done{ false };  // 0
		};
		static_assert(sizeof(UpdateRagdollConstraints) == 0x1);

		/**
		 * Calls each graph's RemoveAttachmentsFromWorldImpl and sets done.
		 */
		struct RemoveAttachmentsFromWorldFunctor
		{
		public:
			/**
			 * Runs on one graph (a null one is skipped). Returns true to go on to the next graph.
			 */
			bool operator()(BSTSmartPointer<BShkbAnimationGraph>& a_graph)
			{
				using func_t = bool (*)(RemoveAttachmentsFromWorldFunctor*, BSTSmartPointer<BShkbAnimationGraph>&);
				static REL::Relocation<func_t> func{ REL::VariantID(55454, 2214617, 0x811AB0) };  // VR: checked
				return func(this, a_graph);
			}

			// members
			bool done{ false };  // 0
		};
		static_assert(sizeof(RemoveAttachmentsFromWorldFunctor) == 0x1);

		/**
		 * Calls each graph's RestoreOriginalMassInRagdollImpl and sets done.
		 */
		struct RestoreOriginalMassInRagdollFunctor
		{
		public:
			/**
			 * Runs on one graph (a null one is skipped). Returns true to go on to the next graph.
			 */
			bool operator()(BSTSmartPointer<BShkbAnimationGraph>& a_graph)
			{
				using func_t = bool (*)(RestoreOriginalMassInRagdollFunctor*, BSTSmartPointer<BShkbAnimationGraph>&);
				static REL::Relocation<func_t> func{ REL::VariantID(1371542, 2214618, 0x811AE0) };  // VR: checked
				return func(this, a_graph);
			}

			// members
			bool done{ false };  // 0
		};
		static_assert(sizeof(RestoreOriginalMassInRagdollFunctor) == 0x1);
	}

	struct BSAnimationGraphEvent
	{
	public:
		// members
		const std::uint64_t holderID;  // 00
		const BSFixedString tag;       // 08
		const BSFixedString payload;   // 10
	};
	static_assert(sizeof(BSAnimationGraphEvent) == 0x18);

	struct BSAnimationGraphVariableCache
	{
	public:
		// members
		BSTArray<AnimVariableCacheInfo>      variableCache;        // 00
		BSTArray<hkbVariableValue*>          variableQuickLookup;  // 18
		BSSpinLock*                          lock;                 // 30
		BSTSmartPointer<BShkbAnimationGraph> graphToCacheFor;      // 38
	};
	static_assert(sizeof(BSAnimationGraphVariableCache) == 0x40);

	class BSAnimationGraphManager :
		public BSTEventSink<BSAnimationGraphEvent>,  //00
		public BSIntrusiveRefCounted                 //08
	{
	public:
		struct DependentManagerSmartPtr
		{
		public:
			// members
			std::uint64_t ptrAndFlagsStorage;  // 00
		};
		static_assert(sizeof(DependentManagerSmartPtr) == 0x08);

		/**
		 * Sends an animation event to the active graph and to the managers that depend on this one: 1 when the active graph took it (as
		 * BShkbAnimationGraph::ReceiveRequestImpl says), else 0.
		 */
		[[nodiscard]] std::uint32_t ProcessGraphEvent(const BSFixedString& a_event)
		{
			using func_t = decltype(&BSAnimationGraphManager::ProcessGraphEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1199489, 2256664) };  // VR: checked
			return func(this, a_event);
		}

		/**
		 * Starts the active graph. False when the graph refuses, true when there is no graph.
		 */
		[[nodiscard]] bool Activate()
		{
			using func_t = decltype(&BSAnimationGraphManager::Activate);
			static REL::Relocation<func_t> func{ REL::RelocationID(950096, 0) };  // VR: checked
			return func(this);
		}

		// members
		BSTArray<BSTSmartPointer<BSAnimationGraphChannel>>     boundChannel;          // 10
		BSTArray<BSTSmartPointer<BSAnimationGraphChannel>>     bumpedChannel;         // 28
		BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph>, 1> graph;                 // 40
		BSTArray<DependentManagerSmartPtr>                     subManagers;           // 58
		BSTArray<BSTTuple<BSFixedString, BSFixedString>>       eventQueuea;           // 70
		BSAnimationGraphVariableCache                          variableCache;         // 88
		BSSpinLock                                             updateLock;            // C8
		BSSpinLock                                             dependentManagerLock;  // D0
		std::uint32_t                                          activeGraph;           // D8
		std::uint32_t                                          generateDepth;         // DC

		// Switches the manager to the graph at a_index (see activeGraph). The return, if any, is not mapped.
		void SetActiveGraph(std::int32_t a_index)
		{
			using func_t = decltype(&BSAnimationGraphManager::SetActiveGraph);
			static REL::Relocation<func_t> func{ REL::VariantID(121579, 2256665, 0x1690240) };  // VR: checked
			return func(this, a_index);
		}

		// Makes a_dependent a sub-manager of this one (subManagers), once. With a_registerChannels, also registers this
		// manager's channels (boundChannel, bumpedChannel) with it, and RemoveDependentManager undoes that. True when
		// a_dependent is a sub-manager afterwards.
		bool AddDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& a_dependent, bool a_registerChannels)
		{
			using func_t = decltype(&BSAnimationGraphManager::AddDependentManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(1503899, 2256666) };  // VR: tested
			return func(this, a_dependent, a_registerChannels);
		}

		// Takes a_dependent off the sub-managers. False when it wasn't one.
		bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager>& a_dependent)
		{
			using func_t = decltype(&BSAnimationGraphManager::RemoveDependentManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(771484, 2256669) };  // VR: tested
			return func(this, a_dependent);
		}

		// Gives graph i the 3D a_targets[i] to animate (BShkbAnimationGraph::SetTargetImpl, which takes a_mapBones), under
		// updateLock. False when the counts differ (nothing is set), or when a target is null or its graph already
		// animates other 3D (the other graphs are still set).
		bool SetTargets(BSScrapArray<NiAVObject*>& a_targets, bool a_mapBones)
		{
			using func_t = decltype(&BSAnimationGraphManager::SetTargets);
			static REL::Relocation<func_t> func{ REL::RelocationID(231694, 2256659) };  // VR: tested
			return func(this, a_targets, a_mapBones);
		}

		/**
		 * Runs a_functor on each graph, under updateLock, until it returns false. a_functor takes a
		 * BSTSmartPointer<BShkbAnimationGraph>& (null for an empty slot) and returns bool. The engine's own instances,
		 * the overloads below, are the same loop; 1.10.984 and later have them only inlined into their callers, so there
		 * the overloads run this one. ResetDriversFunctor and the "is any graph physics driven" test (IsPhysicsDrivenImpl)
		 * have no instance of their own on any runtime.
		 */
		template <class F>
		void ForEachAnimationGraph(F&& a_functor)
		{
			const BSAutoLock locker(updateLock);
			for (auto& entry : graph) {
				if (!a_functor(entry)) {
					break;
				}
			}
		}

		/**
		 * The engine's ForEachAnimationGraph with RagdollSystemUtils::HasRagdollFunctor.
		 */
		void ForEachAnimationGraph(RagdollSystemUtils::HasRagdollFunctor& a_functor)
		{
			if (REL::Module::IsNG()) {
				return ForEachAnimationGraph<RagdollSystemUtils::HasRagdollFunctor&>(a_functor);
			}
			using func_t = void (*)(BSAnimationGraphManager*, RagdollSystemUtils::HasRagdollFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(378824, 0) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		 * The engine's ForEachAnimationGraph with RagdollSystemUtils::AddRagdollToWorldFunctor.
		 */
		void ForEachAnimationGraph(RagdollSystemUtils::AddRagdollToWorldFunctor& a_functor)
		{
			if (REL::Module::IsNG()) {
				return ForEachAnimationGraph<RagdollSystemUtils::AddRagdollToWorldFunctor&>(a_functor);
			}
			using func_t = void (*)(BSAnimationGraphManager*, RagdollSystemUtils::AddRagdollToWorldFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(258136, 0) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		 * The engine's ForEachAnimationGraph with RagdollSystemUtils::RemoveRagdollFromWorldFunctor.
		 */
		void ForEachAnimationGraph(RagdollSystemUtils::RemoveRagdollFromWorldFunctor& a_functor)
		{
			if (REL::Module::IsNG()) {
				return ForEachAnimationGraph<RagdollSystemUtils::RemoveRagdollFromWorldFunctor&>(a_functor);
			}
			using func_t = void (*)(BSAnimationGraphManager*, RagdollSystemUtils::RemoveRagdollFromWorldFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(385024, 0) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		 * The engine's ForEachAnimationGraph with RagdollSystemUtils::SetPhysicsWorldFunctor.
		 */
		void ForEachAnimationGraph(RagdollSystemUtils::SetPhysicsWorldFunctor& a_functor)
		{
			if (REL::Module::IsNG()) {
				return ForEachAnimationGraph<RagdollSystemUtils::SetPhysicsWorldFunctor&>(a_functor);
			}
			using func_t = void (*)(BSAnimationGraphManager*, RagdollSystemUtils::SetPhysicsWorldFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(683498, 0) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		 * The engine's ForEachAnimationGraph with RagdollSystemUtils::UpdateRagdollConstraints.
		 */
		void ForEachAnimationGraph(RagdollSystemUtils::UpdateRagdollConstraints& a_functor)
		{
			if (REL::Module::IsNG()) {
				return ForEachAnimationGraph<RagdollSystemUtils::UpdateRagdollConstraints&>(a_functor);
			}
			using func_t = void (*)(BSAnimationGraphManager*, RagdollSystemUtils::UpdateRagdollConstraints&);
			static REL::Relocation<func_t> func{ REL::RelocationID(502807, 0) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		 * The engine's ForEachAnimationGraph with RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor.
		 */
		void ForEachAnimationGraph(RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor& a_functor)
		{
			if (REL::Module::IsNG()) {
				return ForEachAnimationGraph<RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor&>(a_functor);
			}
			using func_t = void (*)(BSAnimationGraphManager*, RagdollSystemUtils::RemoveAttachmentsFromWorldFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1542452, 0) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		 * The engine's ForEachAnimationGraph with RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor.
		 */
		void ForEachAnimationGraph(RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor& a_functor)
		{
			if (REL::Module::IsNG()) {
				return ForEachAnimationGraph<RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor&>(a_functor);
			}
			using func_t = void (*)(BSAnimationGraphManager*, RagdollSystemUtils::RestoreOriginalMassInRagdollFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1053928, 0) };  // VR: tested
			return func(this, a_functor);
		}
	};
	static_assert(sizeof(BSAnimationGraphManager) == 0xE0);

	// Loads and keeps the behavior sub-graphs (a weapon's animations) that graphs swap in. Its members aren't mapped.
	class BSBehaviorGraphSwapSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::BSBehaviorGraphSwapSingleton };
		static constexpr auto VTABLE{ VTABLE::BSBehaviorGraphSwapSingleton };

		BSBehaviorGraphSwapSingleton() = delete;
		BSBehaviorGraphSwapSingleton(const BSBehaviorGraphSwapSingleton&) = delete;
		BSBehaviorGraphSwapSingleton& operator=(const BSBehaviorGraphSwapSingleton&) = delete;

		[[nodiscard]] static BSBehaviorGraphSwapSingleton* GetSingleton()
		{
			static REL::Relocation<BSBehaviorGraphSwapSingleton**> singleton{ REL::RelocationID(153510, 2693577, 153510, 4800869) };  // VR: checked
			return *singleton;
		}

		// The binding of the clip a_clipName in the graph's loaded sub-graph a_subgraphID (a SubgraphIdentifier), null
		// when there is none. The sub-graph keeps it: the pointer holds no reference.
		[[nodiscard]] hkbAnimationBindingWithTriggers* GetClipGeneratorBinding(BShkbAnimationGraph& a_graph, std::uint64_t a_subgraphID, const char* a_clipName)
		{
			using func_t = decltype(&BSBehaviorGraphSwapSingleton::GetClipGeneratorBinding);
			static REL::Relocation<func_t> func{ REL::RelocationID(221748, 2257937) };  // VR: tested
			return func(this, a_graph, a_subgraphID, a_clipName);
		}

		// Where the graph's sub-graph a_handle is: 0 the graph doesn't have it, 1 asked for and not loaded yet (this
		// call queues the load at a_priority), 2 loaded.
		[[nodiscard]] std::uint32_t IsSubGraphLoaded(BShkbAnimationGraph& a_graph, SubgraphHandle& a_handle, IO_TASK_PRIORITY& a_priority)
		{
			using func_t = decltype(&BSBehaviorGraphSwapSingleton::IsSubGraphLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(10120, 2257934) };  // VR: tested
			return func(this, a_graph, a_handle, a_priority);
		}

		/**
		 * Swaps the sub-graphs in that a manager's graphs wait for, those that are loaded by now.
		 */
		void UpdateForManager(const BSAnimationGraphManager& a_manager)
		{
			using func_t = decltype(&BSBehaviorGraphSwapSingleton::UpdateForManager);
			static REL::Relocation<func_t> func{ REL::RelocationID(186714, 2257931) };  // VR: checked
			return func(this, a_manager);
		}

		/**
		 * Gives up one use of a graph's sub-graph; the last one takes it out of the graph. a_identifier gets its identifier. False when the graph
		 * doesn't have it. Without a_relinkNow the graph links its global transitions again later.
		 */
		bool ReleaseSubGraph(BShkbAnimationGraph& a_graph, const SubgraphHandle& a_handle, SubgraphIdentifier& a_identifier, bool a_relinkNow)
		{
			using func_t = decltype(&BSBehaviorGraphSwapSingleton::ReleaseSubGraph);
			static REL::Relocation<func_t> func{ REL::VariantID(874306, 2257935, 0x17744F0) };  // VR: checked
			return func(this, a_graph, a_handle, a_identifier, a_relinkNow);
		}
	};

	/**
	 * The loaded sub-graphs (a weapon's animations), which the graphs that swap them in share. Its fields are not mapped.
	 */
	class BSSubBehaviorGraphSingleton
	{
	public:
		BSSubBehaviorGraphSingleton() = delete;
		BSSubBehaviorGraphSingleton(const BSSubBehaviorGraphSingleton&) = delete;
		BSSubBehaviorGraphSingleton& operator=(const BSSubBehaviorGraphSingleton&) = delete;

		[[nodiscard]] static BSSubBehaviorGraphSingleton* GetSingleton()
		{
			static REL::Relocation<BSSubBehaviorGraphSingleton**> singleton{ REL::RelocationID(992609, 2702806) };  // VR: tested
			return *singleton;
		}

		/**
		 * The shared data of a sub-graph that has finished loading (BSSubBehaviorGraphSingletonData::sharedData), else null. One that still
		 * waits is moved up to a_priority.
		 */
		[[nodiscard]] void* GetDataIfLoaded(const SubgraphHandle& a_handle, const IO_TASK_PRIORITY& a_priority) const
		{
			using func_t = decltype(&BSSubBehaviorGraphSingleton::GetDataIfLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(604010, 2258156) };  // VR: checked
			return func(this, a_handle, a_priority);
		}

		/**
		 * Gives up one use of a sub-graph. The last one takes it out of the map, stops its load and lets it go later.
		 */
		void RemoveSubGraph(const SubgraphHandle& a_handle)
		{
			using func_t = decltype(&BSSubBehaviorGraphSingleton::RemoveSubGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(99403, 2258155) };  // VR: checked
			return func(this, a_handle);
		}
	};

	/**
	 * The behavior projects' and sub-graphs' animation file lists, as the game read them from its animation data.
	 * The engine keeps the lists; the arrays these return are never null, empty when nothing is known.
	 */
	class AnimationFileLookupSingleton
	{
	public:
		AnimationFileLookupSingleton() = delete;

		/**
		 * The animation files of a sub-graph (a weapon's or furniture's animations).
		 */
		[[nodiscard]] static const BSTArray<BSFixedString>* GetSubgraphFilenames(const SubgraphIdentifier& a_subgraph)
		{
			using func_t = decltype(&AnimationFileLookupSingleton::GetSubgraphFilenames);
			static REL::Relocation<func_t> func{ REL::RelocationID(522222, 2257796) };  // VR: tested
			return func(a_subgraph);
		}

		/**
		 * The animation files of a behavior project, by its project file name.
		 */
		[[nodiscard]] static const BSTArray<BSFixedString>* GetBehaviorProjectFilenames(const BSFixedString& a_project)
		{
			using func_t = decltype(&AnimationFileLookupSingleton::GetBehaviorProjectFilenames);
			static REL::Relocation<func_t> func{ REL::RelocationID(1227139, 2257795) };  // VR: tested
			return func(a_project);
		}

		/**
		 * Sets a_rootBehavior to the project's first file, its root behavior; false, leaving it, when the project has none.
		 */
		static bool GetProjectRootBehavior(const BSFixedString& a_project, BSFixedString& a_rootBehavior)
		{
			using func_t = decltype(&AnimationFileLookupSingleton::GetProjectRootBehavior);
			static REL::Relocation<func_t> func{ REL::RelocationID(349285, 2257794) };  // VR: tested
			return func(a_project, a_rootBehavior);
		}

		/**
		 * The engine's lookup object the three lookups read (kAnimationFileLookupSingleton): an anonymous-namespace
		 * AnimationFileLookupSingletonHelper whose layout isn't mapped.
		 */
		[[nodiscard]] static void* GetHelper()
		{
			static REL::Relocation<void**> singleton{ REL::RelocationID(296332, 2702780) };  // VR: tested
			return *singleton;
		}
	};

	/**
	 * The behavior file names the game remaps to others.
	 */
	class BehaviorNameRemappingSingleton
	{
	public:
		BehaviorNameRemappingSingleton() = delete;

		/**
		 * Replaces a_name with the behavior name the game uses in its place, as often as that one has another in turn. False when it has
		 * none. Only names with "Wrapping" in them are looked up.
		 */
		static bool GetRemappedBehaviorName(BSFixedString& a_name)
		{
			using func_t = decltype(&BehaviorNameRemappingSingleton::GetRemappedBehaviorName);
			static REL::Relocation<func_t> func{ REL::RelocationID(478319, 2188800) };  // VR: checked
			return func(a_name);
		}
	};
}
