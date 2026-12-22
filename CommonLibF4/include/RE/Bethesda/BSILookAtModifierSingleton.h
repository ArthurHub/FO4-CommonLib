#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSILookAtModifierSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::BSILookAtModifierSingleton };
		static constexpr auto VTABLE{ VTABLE::BSILookAtModifierSingleton };

		// add
		virtual ~BSILookAtModifierSingleton();  // 00
		virtual void Unk_01();                  // 01
		virtual void Unk_02();                  // 02
	};
	static_assert(sizeof(BSILookAtModifierSingleton) == 0x8);
}
