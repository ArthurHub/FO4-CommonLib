#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IDebugText
	{
	public:
		static constexpr auto RTTI{ RTTI::IDebugText };
		static constexpr auto VTABLE{ VTABLE::IDebugText };

		// add
		virtual ~IDebugText();  // 00
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F
	};
	static_assert(sizeof(IDebugText) == 0x8);

	/**
	 * A IDebugText of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) DebugText :
		public IDebugText  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DebugText };
		static constexpr auto VTABLE{ VTABLE::DebugText };

		// members
		std::uint8_t unk08[0x58];  // 08
	};
	static_assert(sizeof(DebugText) == 0x60);
}
