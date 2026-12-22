#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) ISynchronizedAnimationSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::ISynchronizedAnimationSingleton };
		static constexpr auto VTABLE{ VTABLE::ISynchronizedAnimationSingleton };

		// add
		virtual ~ISynchronizedAnimationSingleton();  // 00
		virtual void Unk_01();                       // 01
	};
	static_assert(sizeof(ISynchronizedAnimationSingleton) == 0x8);
}
