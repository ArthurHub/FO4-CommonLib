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
	class hkbVariableValue;
	class hkbAnimationBindingWithTriggers;
	class NiAVObject;

	enum class IO_TASK_PRIORITY;

	struct SubgraphHandle;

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
			static REL::Relocation<func_t> func{ REL::VariantID(121579, 2256665, 0x1690240) };  // VR: tested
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

		// Gives graph i the 3D a_targets[i] to animate (BShkbAnimationGraph::SetTargetImpl, which takes a_flag), under
		// updateLock. False when the counts differ (nothing is set), or when a target is null or its graph already
		// animates other 3D (the other graphs are still set).
		bool SetTargets(BSScrapArray<NiAVObject*>& a_targets, bool a_flag)
		{
			using func_t = decltype(&BSAnimationGraphManager::SetTargets);
			static REL::Relocation<func_t> func{ REL::RelocationID(231694, 2256659) };  // VR: tested
			return func(this, a_targets, a_flag);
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
			static REL::Relocation<BSBehaviorGraphSwapSingleton**> singleton{ REL::RelocationID(153510, 2693577, 153510, 4800869) };  // VR: tested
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
	};
}
