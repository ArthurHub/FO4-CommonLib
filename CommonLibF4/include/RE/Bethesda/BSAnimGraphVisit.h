#pragma once

namespace RE
{
	namespace BSAnimGraphVisit
	{
		/**
		 * A class of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) BShkbVisitor
		{
		public:
			static constexpr auto RTTI{ RTTI::BSAnimGraphVisit__BShkbVisitor };
			static constexpr auto VTABLE{ VTABLE::BSAnimGraphVisit__BShkbVisitor };

			// add
			virtual ~BShkbVisitor();                     // 00
			virtual void TraverseAnimationGraphNodes();  // 01 - PDB: BSAnimGraphVisit::BShkbVisitor::TraverseAnimationGraphNodes(hkbNode*)
			virtual void Unk_02();                       // 02

			// members
			std::uint8_t unk08[0x10];  // 08
		};
		static_assert(sizeof(BShkbVisitor) == 0x18);
	}
}
