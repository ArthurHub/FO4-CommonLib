#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSIDirectAtModifierSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIDirectAtModifierSingleton };
		static constexpr auto VTABLE{ VTABLE::BSIDirectAtModifierSingleton };

		// add
		virtual ~BSIDirectAtModifierSingleton();  // 00
		virtual void GetTargetInfoImpl();         // 01 - PDB: BSDirectAtModifierInterface::GetTargetInfoImpl(hkbContext const &,BSDirectAtModifier::CONTEXT,hkBool &,hkVector4f &,hkQsTransformf &)
		virtual void Unk_02();                    // 02
	};
	static_assert(sizeof(BSIDirectAtModifierSingleton) == 0x8);
}
