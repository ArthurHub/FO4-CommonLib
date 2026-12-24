#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkStackTracer
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStackTracer };
		static constexpr auto VTABLE{ VTABLE::hkStackTracer };

		// add
		virtual void Unk_00();  // 00
	};
	static_assert(sizeof(hkStackTracer) == 0x8);
}
