#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) CCallbackBase
	{
	public:
		static constexpr auto RTTI{ RTTI::CCallbackBase };
		static constexpr auto VTABLE{ VTABLE::CCallbackBase };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
	};
	static_assert(sizeof(CCallbackBase) == 0x8);
}
