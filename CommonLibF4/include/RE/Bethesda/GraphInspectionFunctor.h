#pragma once

namespace RE
{
	namespace BShkbUtils
	{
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
			virtual void Unk_04();              // 04
			virtual void Unk_05();              // 05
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
