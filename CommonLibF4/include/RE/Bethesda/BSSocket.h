#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSocket
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSocket };
		static constexpr auto VTABLE{ VTABLE::BSSocket };

		// add
		virtual void Unk_00();  // 00 - BSSocket::Send
		virtual void Unk_01();  // 01 - BSSocket::Receive
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BSSocket) == 0x10);
}
