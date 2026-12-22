#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSILimbIKModifierSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::BSILimbIKModifierSingleton };
		static constexpr auto VTABLE{ VTABLE::BSILimbIKModifierSingleton };

		// add
		virtual ~BSILimbIKModifierSingleton();  // 00
		virtual void Unk_01();                  // 01
		virtual void Unk_02();                  // 02
		virtual void Unk_03();                  // 03
	};
	static_assert(sizeof(BSILimbIKModifierSingleton) == 0x8);
}
