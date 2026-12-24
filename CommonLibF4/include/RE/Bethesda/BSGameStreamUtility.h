#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSGameStreamUtility
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGameStreamUtility };
		static constexpr auto VTABLE{ VTABLE::BSGameStreamUtility };

		// add
		virtual void Unk_00();                     // 00
		virtual void Unk_01();                     // 01
		virtual void Unk_02();                     // 02
		virtual void Unk_03();                     // 03
		virtual void Unk_04();                     // 04
		virtual bool DoGetAllGameDataAvailable();  // 05

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BSGameStreamUtility) == 0x18);
}
