#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSMsgDialogSystemUtility
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMsgDialogSystemUtility };
		static constexpr auto VTABLE{ VTABLE::BSMsgDialogSystemUtility };

		// add
		virtual ~BSMsgDialogSystemUtility();  // 00
		virtual void Unk_01();                // 01
		virtual void Unk_02();                // 02
		virtual void Unk_03();                // 03
		virtual void Unk_04();                // 04
		virtual void Unk_05();                // 05

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSMsgDialogSystemUtility) == 0x18);
}
