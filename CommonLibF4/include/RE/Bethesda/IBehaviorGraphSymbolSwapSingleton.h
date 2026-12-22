#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IBehaviorGraphSymbolSwapSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::IBehaviorGraphSymbolSwapSingleton };
		static constexpr auto VTABLE{ VTABLE::IBehaviorGraphSymbolSwapSingleton };

		// add
		virtual ~IBehaviorGraphSymbolSwapSingleton();  // 00
		virtual void Unk_01();                         // 01
		virtual void Unk_02();                         // 02
		virtual void Unk_03();                         // 03
		virtual void Unk_04();                         // 04
	};
	static_assert(sizeof(IBehaviorGraphSymbolSwapSingleton) == 0x8);
}
