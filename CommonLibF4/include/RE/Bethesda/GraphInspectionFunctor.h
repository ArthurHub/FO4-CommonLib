#pragma once

#include "RE/Bethesda/BSTArray.h"

namespace RE
{
	class hkbContext;
	class hkbStateMachine;

	namespace BShkbUtils
	{
		/**
		 * What the search through a behavior graph hands down to each node. Its fields are not mapped.
		 */
		struct RecursionParameters;

		/**
		 * A state the search has still to look into. Its fields are not mapped.
		 */
		struct StateRecursionData;

		/**
		 * A class of the engine's.
		 */
		class __declspec(novtable) GraphInspectionFunctor
		{
		public:
			static constexpr auto RTTI{ RTTI::BShkbUtils__GraphInspectionFunctor };
			static constexpr auto VTABLE{ VTABLE::BShkbUtils__GraphInspectionFunctor };

			// add
			virtual ~GraphInspectionFunctor();  // 00
			virtual void Unk_01();              // 01
			virtual void Unk_02();              // 02
			virtual void Unk_03();              // 03
			// What the functor does with a state machine it meets; true goes on into its states
			virtual bool operator()(const hkbContext& a_context, hkbStateMachine& a_machine, RecursionParameters& a_parameters, BSScrapArray<StateRecursionData>& a_states);  // 04
			virtual void Unk_05();                                                                                                                                            // 05
		};
		static_assert(sizeof(GraphInspectionFunctor) == 0x8);
	}

	namespace BShkbUtils
	{
		/**
		 * A BShkbUtils::GraphInspectionFunctor of the engine's. It adds no fields to BShkbUtils::GraphInspectionFunctor.
		 */
		class __declspec(novtable) SearchAllStateMachineChildrenFunctor :
			public BShkbUtils::GraphInspectionFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BShkbUtils__SearchAllStateMachineChildrenFunctor };
			static constexpr auto VTABLE{ VTABLE::BShkbUtils__SearchAllStateMachineChildrenFunctor };

			// add
			virtual void Unk_06();  // 06
		};
		static_assert(sizeof(SearchAllStateMachineChildrenFunctor) == 0x8);
	}
}
