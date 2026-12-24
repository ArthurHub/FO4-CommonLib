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
		virtual void GetTargetInfoImpl();       // 01 - PDB: BSLookAtModifierInterface::GetTargetInfoImpl(hkbContext&,hkBool&,hkVector4f&)
		virtual void Unk_02();                  // 02
	};
	static_assert(sizeof(BSILookAtModifierSingleton) == 0x8);
}
