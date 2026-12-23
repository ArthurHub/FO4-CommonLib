#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hclWorldListener
	{
	public:
		static constexpr auto RTTI{ RTTI::hclWorldListener };
		static constexpr auto VTABLE{ VTABLE::hclWorldListener };

		// add
		virtual ~hclWorldListener();  // 00
		virtual void Unk_01();        // 01
		virtual void Unk_02();        // 02
		virtual void Unk_03();        // 03
		virtual void Unk_04();        // 04
		virtual void Unk_05();        // 05
		virtual void Unk_06();        // 06
	};
	static_assert(sizeof(hclWorldListener) == 0x8);
}
