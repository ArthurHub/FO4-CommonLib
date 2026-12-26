#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkTask.h"

namespace RE
{
	class hknpSimulationContext;
	class hknpSolverData;
	class hknpWorld;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hknpSimulation
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSimulation };
		static constexpr auto VTABLE{ VTABLE::hknpSimulation };

		// add
		virtual ~hknpSimulation();                                                              // 00
		virtual void Collide(hknpSimulationContext& a_context, hknpSolverData*& a_solverData);  // 01 - CHANGED: was Collide(). The narrow phase and the constraints' jacobians; on the thread that steps the world, with its write lock
		virtual void Solve(hknpSimulationContext& a_context, hknpSolverData* a_solverData);     // 02 - CHANGED: was Solve(). The solver and the integration
		virtual void CheckConsistency(hknpWorld* a_world, std::int32_t a_flags);                // 03 - of the world's collision caches; nothing here
	};
	static_assert(sizeof(hknpSimulation) == 0x8);

	/**
	 * A hknpSimulation of the engine's. The game's: it takes the step in stages, a graph of tasks each.
	 */
	class __declspec(novtable) hknpMultithreadedSimulation :
		public hknpSimulation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMultithreadedSimulation };
		static constexpr auto VTABLE{ VTABLE::hknpMultithreadedSimulation };

		enum class Stage : std::int32_t
		{
			kIdle = 0,
			kNarrowPhase = 1,  // the tasks of the first round are out
			kSecondRound = 2,  // the tasks for the pairs that woken islands brought are out
			kCollided = 3,
			kSolving = 4
		};

		/**
		 * The constraints of the step, sorted for the solver.
		 */
		struct ConstraintStates
		{
		public:
			// members
			hkArray<std::byte> states;     // 00 - 0x18 bytes each
			std::int32_t       numActive;  // 10
			std::int32_t       numWoken;   // 14 - behind them, from the islands woken in this step
		};
		static_assert(sizeof(ConstraintStates) == 0x18);

		/**
		 * Constraints one thread builds the jacobians of.
		 */
		struct ConstraintGroup
		{
		public:
			// members
			std::int32_t unk0;  // 0
			std::int32_t unk4;  // 4
			std::int32_t unk8;  // 8
		};
		static_assert(sizeof(ConstraintGroup) == 0xC);

		// members
		Stage                                        stage;                    // 008
		std::uint32_t                                pad00C;                   // 00C
		hkBlockStreamBase::Stream                    newPairs;                 // 010 - the body pairs the broadphase found
		ConstraintStates                             constraintStates;         // 110
		hkArray<ConstraintGroup>                     constraintGroups;         // 128
		hkArray<ConstraintGroup>                     wokenConstraintGroups;    // 138
		std::uint64_t                                unk148;                   // 148
		hknpSolverData*                              solverData;               // 150
		hkRefPtr<hknpPrepareNarrowPhaseTask>         prepareNarrowPhaseTask;   // 158 - the tasks of a step under way: null between two
		hkRefPtr<hknpNarrowPhaseTask>                narrowPhaseTask;          // 160
		hkRefPtr<hknpPrepare2ndRoundNarrowPhaseTask> prepareSecondRoundTask;   // 168
		hkRefPtr<hknpNarrowPhaseTask>                secondRoundTask;          // 170
		hkRefPtr<hknpPrepareConstraintsTask>         prepareConstraintsTask;   // 178
		hkRefPtr<hknpBuildConstraintJacobiansTask>   buildJacobiansTask;       // 180
		hkRefPtr<hknpBuildConstraintJacobiansTask>   buildWokenJacobiansTask;  // 188
		hkRefPtr<hknpSolverTask>                     solverTask;               // 190
		std::uint64_t                                unk198;                   // 198
	};
	static_assert(sizeof(hknpMultithreadedSimulation) == 0x1A0);

	/**
	 * A hknpSimulation of the engine's. It adds no fields to hknpSimulation.
	 */
	class __declspec(novtable) hknpSingleThreadedSimulation :
		public hknpSimulation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSingleThreadedSimulation };
		static constexpr auto VTABLE{ VTABLE::hknpSingleThreadedSimulation };
	};
	static_assert(sizeof(hknpSingleThreadedSimulation) == 0x8);
}
