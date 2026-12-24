#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSPathingNumericIDVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathingNumericIDVisitor };
		static constexpr auto VTABLE{ VTABLE::BSPathingNumericIDVisitor };

		// add
		virtual ~BSPathingNumericIDVisitor();  // 00
		virtual void FixupNumericID();         // 01 - PDB: PathingNumericIDVisitor::FixupNumericID(uint&)
	};
	static_assert(sizeof(BSPathingNumericIDVisitor) == 0x8);

	/**
	 * A BSPathingNumericIDVisitor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) PathingNumericIDVisitor :
		public BSPathingNumericIDVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PathingNumericIDVisitor };
		static constexpr auto VTABLE{ VTABLE::PathingNumericIDVisitor };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(PathingNumericIDVisitor) == 0x10);
}
