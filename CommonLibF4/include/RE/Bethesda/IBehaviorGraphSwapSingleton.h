#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IBehaviorGraphSwapSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::IBehaviorGraphSwapSingleton };
		static constexpr auto VTABLE{ VTABLE::IBehaviorGraphSwapSingleton };

		// add
		virtual ~IBehaviorGraphSwapSingleton();  // 00
		virtual void Unk_01();                   // 01
		virtual void Unk_02();                   // 02
	};
	static_assert(sizeof(IBehaviorGraphSwapSingleton) == 0x8);
}
