#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hknpCollisionCacheManager.h"
#include "RE/Havok/hknpManifold.h"
#include "RE/Havok/hknpSolverData.h"

namespace RE
{
	class hknpMultithreadedSimulation;
	class hknpSimulationContext;
	class hknpWorld;
	class hkStringBuf;
	struct hknpDeactivationStepInfo;
	struct hknpHybridBroadPhaseTaskContext;
	struct hknpSpaceSplitterData;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkTask :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTask };
		static constexpr auto VTABLE{ VTABLE::hkTask };

		// add
		virtual void Process();    // 04 - PDB: hknpNarrowPhaseTask::process(void)
		virtual void GetSpuElf();  // 05
		virtual void GetName();    // 06 - PDB: hkTask::getName(hkStringBuf&,hkStringBuf*)
	};
	static_assert(sizeof(hkTask) == 0x10);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpBuildConstraintJacobiansTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBuildConstraintJacobiansTask };
		static constexpr auto VTABLE{ VTABLE::hknpBuildConstraintJacobiansTask };

		// members
		std::int32_t           inputType;          // 10 - 0 the active constraints, 1 those of the islands woken in the step
		std::uint32_t          pad14;              // 14
		hknpSimulationContext* simulationContext;  // 18
		void*                  constraintStates;   // 20 - hknpMultithreadedSimulation::constraintStates
		void*                  constraintGroups;   // 28 - the array of the same input type
		std::int32_t           nextGroup;          // 30 - the threads take the groups from it
		std::uint32_t          pad34;              // 34
		hknpSolverData**       solverData;         // 38
	};
	static_assert(sizeof(hknpBuildConstraintJacobiansTask) == 0x40);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpHBPFinishUpdateTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHBPFinishUpdateTask };
		static constexpr auto VTABLE{ VTABLE::hknpHBPFinishUpdateTask };

		// members
		hknpHybridBroadPhaseTaskContext* context;  // 10
		std::uint64_t                    unk18;    // 18
	};
	static_assert(sizeof(hknpHBPFinishUpdateTask) == 0x20);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpHBPUpdateDirtyBodiesTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHBPUpdateDirtyBodiesTask };
		static constexpr auto VTABLE{ VTABLE::hknpHBPUpdateDirtyBodiesTask };

		// members
		hknpHybridBroadPhaseTaskContext* context;  // 10
		std::uint64_t                    unk18;    // 18
	};
	static_assert(sizeof(hknpHBPUpdateDirtyBodiesTask) == 0x20);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpNarrowPhaseTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpNarrowPhaseTask };
		static constexpr auto VTABLE{ VTABLE::hknpNarrowPhaseTask };

		enum class InputType : std::int32_t
		{
			kExistingPairs = 1,
			kNewPairs = 0
		};

		/**
		 * The streams one thread writes.
		 */
		struct ThreadOutput
		{
		public:
			// members
			hkBlockStreamBase::Stream streams[7];     // 000
			bool                      isInitialized;  // 700
			std::uint8_t              pad701[0xF];    // 701
		};
		static_assert(sizeof(ThreadOutput) == 0x710);

		// members
		hknpInternalCollideSharedData sharedData;                // 010
		InputType                     inputType;                 // 0C0
		std::uint32_t                 pad0C4;                    // 0C4
		hkArray<std::byte>            existingPairs;             // 0C8 - 0x20 bytes for each sub task: the cached pairs of one cell
		hkArray<std::byte>            newPairs;                  // 0D8 - 0x80 bytes for each sub task: some of the broadphase's new pairs
		std::int32_t                  nextSubTask;               // 0E8 - the threads take the sub tasks from it
		std::uint32_t                 pad0EC;                    // 0EC
		std::int32_t*                 subTaskCounter;            // 0F0 - at E8
		hkArray<ThreadOutput>         threadOutputs;             // 0F8
		hknpSolverData*               solverData;                // 108
		hkBlockStreamBase::Stream*    caches;                    // 110 - the input
		hkBlockStreamBase::Stream*    childCaches;               // 118
		bool                          unk120;                    // 120
		bool                          unk121;                    // 121 - true from the constructor
		bool                          skipSecondRound;           // 122
		std::uint8_t                  pad123[5];                 // 123
		hkBlockStreamBase::Range*     cacheGrid;                 // 128 - of the input, by cell
		hkBlockStreamBase::Range*     crossGridCacheGrid;        // 130
		hkBlockStreamBase::Stream*    crossGridCaches;           // 138 - a second input: pairs whose bodies changed cells
		hkBlockStreamBase::Stream*    crossGridChildCaches;      // 140
		hkBlockStreamBase::Range*     outputCacheGrid;           // 148
		hkBlockStreamBase::Range*     outputCrossGridCacheGrid;  // 150
		std::uint64_t                 unk158;                    // 158
	};
	static_assert(sizeof(hknpNarrowPhaseTask) == 0x160);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpPrepare2ndRoundNarrowPhaseTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPrepare2ndRoundNarrowPhaseTask };
		static constexpr auto VTABLE{ VTABLE::hknpPrepare2ndRoundNarrowPhaseTask };

		// members
		hknpSimulationContext*         simulationContext;  // 10
		hkBlockStreamBase::Stream*     newPairs;           // 18
		void*                          constraintStates;   // 20 - hknpMultithreadedSimulation::constraintStates
		hknpNarrowPhaseTask**          secondRoundTask;    // 28 - where the task it makes goes
		hkBlockStreamBase::LinkedRange commandRange;       // 30
		void*                          constraintGroups;   // 50 - hknpMultithreadedSimulation::wokenConstraintGroups
		bool                           allowSecondRound;   // 58
		std::uint8_t                   pad59[7];           // 59
	};
	static_assert(sizeof(hknpPrepare2ndRoundNarrowPhaseTask) == 0x60);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpPrepareConstraintsTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPrepareConstraintsTask };
		static constexpr auto VTABLE{ VTABLE::hknpPrepareConstraintsTask };

		// members
		hknpSimulationContext* simulationContext;  // 10
		void*                  constraintStates;   // 18 - hknpMultithreadedSimulation::constraintStates
		void*                  constraintGroups;   // 20 - hknpMultithreadedSimulation::constraintGroups
		std::uint64_t          unk28;              // 28
	};
	static_assert(sizeof(hknpPrepareConstraintsTask) == 0x30);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpPrepareNarrowPhaseTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPrepareNarrowPhaseTask };
		static constexpr auto VTABLE{ VTABLE::hknpPrepareNarrowPhaseTask };

		// members
		hknpSimulationContext*       simulationContext;  // 10
		hknpMultithreadedSimulation* simulation;         // 18
	};
	static_assert(sizeof(hknpPrepareNarrowPhaseTask) == 0x20);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpSolverTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSolverTask };
		static constexpr auto VTABLE{ VTABLE::hknpSolverTask };

		// members
		std::int32_t                   numThreads;            // 10
		std::int32_t                   numThreadsLeft;        // 14
		std::int32_t*                  stepCounters;          // 18 - numStepCounters of them
		std::int32_t                   numStepCounters;       // 20 - hknpSolverInfo's numSteps times numMicroSteps
		std::uint32_t                  pad24;                 // 24
		std::uint64_t                  unk28;                 // 28
		hkArray<hknpIdxRange>          idxRanges;             // 30 - by cell of the space splitter
		hknpDeactivationStepInfo*      deactivationStepInfo;  // 40 - nullptr when the world doesn't deactivate
		hknpSpaceSplitterData*         spaceSplitterData;     // 48 - 0x200 bytes for each thread
		hkArray<hknpCsContactJacRange> contactJacobians;      // 50
		hkArray<hknpCsContactJacRange> secondRoundJacobians;  // 60
		hkArray<hknpCsJacRange>        constraintJacobians;   // 70
		std::uint64_t                  schedulerInfos[5];     // 80
		hkArray<std::byte>             schedulerTasks;        // A8 - 0x30 bytes each
		hknpSolverStepInfo*            stepInfo;              // B8
	};
	static_assert(sizeof(hknpSolverTask) == 0xC0);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpPostCollideTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPostCollideTask };
		static constexpr auto VTABLE{ VTABLE::hknpPostCollideTask };

		// members
		hknpWorld*      world;       // 10
		hknpSolverData* solverData;  // 18
	};
	static_assert(sizeof(hknpPostCollideTask) == 0x20);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpPostSolveTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPostSolveTask };
		static constexpr auto VTABLE{ VTABLE::hknpPostSolveTask };

		// members
		hknpWorld*      world;       // 10
		hknpSolverData* solverData;  // 18
	};
	static_assert(sizeof(hknpPostSolveTask) == 0x20);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpHBPTreeVsTreeTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHBPTreeVsTreeTask };
		static constexpr auto VTABLE{ VTABLE::hknpHBPTreeVsTreeTask };

		// members
		hknpHybridBroadPhaseTaskContext* context;    // 10
		std::int32_t                     layerPair;  // 18 - in hknpHybridBroadPhase::layerPairs
		std::uint32_t                    pad1C;      // 1C
		hkBlockStreamBase::Stream        pairs;      // 20 - the pairs it finds
	};
	static_assert(sizeof(hknpHBPTreeVsTreeTask) == 0x120);

	/**
	 * A hkTask of the engine's.
	 */
	class __declspec(novtable) hknpHBPUpdateTreeTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHBPUpdateTreeTask };
		static constexpr auto VTABLE{ VTABLE::hknpHBPUpdateTreeTask };

		// members
		hknpHybridBroadPhaseTaskContext* context;  // 10
		std::int32_t                     layer;    // 18 - of the tree
		std::uint32_t                    pad1C;    // 1C
	};
	static_assert(sizeof(hknpHBPUpdateTreeTask) == 0x20);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hknpSolverSchedulerTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSolverSchedulerTask };
		static constexpr auto VTABLE{ VTABLE::hknpSolverSchedulerTask };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hknpSolverSchedulerTask) == 0x30);
}
