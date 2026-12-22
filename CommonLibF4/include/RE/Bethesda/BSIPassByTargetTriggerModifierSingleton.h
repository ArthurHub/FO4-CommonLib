#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSIPassByTargetTriggerModifierSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIPassByTargetTriggerModifierSingleton };
		static constexpr auto VTABLE{ VTABLE::BSIPassByTargetTriggerModifierSingleton };

		// add
		virtual ~BSIPassByTargetTriggerModifierSingleton();  // 00
		virtual void Unk_01();                               // 01
		virtual void Unk_02();                               // 02
		virtual void Unk_03();                               // 03
	};
	static_assert(sizeof(BSIPassByTargetTriggerModifierSingleton) == 0x8);
}
