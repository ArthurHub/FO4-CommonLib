#pragma once

namespace RE
{
	/**
	 * The physics side of a trap: the contacts of its bodies.
	 */
	class __declspec(novtable) bhkTrapListener
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkTrapListener };
		static constexpr auto VTABLE{ VTABLE::bhkTrapListener };

		// add
		virtual void Unk_00() = 0;  // 00
		virtual void Unk_01();      // 01
		virtual void Unk_02();      // 02
		virtual void Unk_03() = 0;  // 03
		virtual void Unk_04() = 0;  // 04

		// members
		void* unk08;  // 08
	};
	static_assert(sizeof(bhkTrapListener) == 0x10);
}
