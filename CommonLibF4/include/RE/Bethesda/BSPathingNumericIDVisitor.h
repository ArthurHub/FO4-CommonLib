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
		virtual void Unk_01();                 // 01
	};
	static_assert(sizeof(BSPathingNumericIDVisitor) == 0x8);
}
