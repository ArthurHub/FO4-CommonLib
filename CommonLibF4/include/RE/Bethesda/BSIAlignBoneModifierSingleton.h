#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) BSIAlignBoneModifierSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIAlignBoneModifierSingleton };
		static constexpr auto VTABLE{ VTABLE::BSIAlignBoneModifierSingleton };

		// add
		virtual ~BSIAlignBoneModifierSingleton();  // 00
		virtual void GetTargetInfoImpl();          // 01 - PDB: BSAlignBoneModifierInterface::GetTargetInfoImpl(hkbContext const &,BSAlignBoneModifier::CONTEXT,char const *,hkBool,hkQsTransformf const &,hkQsTransformf &,hkQsTransformf const &,hkBool &,hkQsTransformf &)
	};
	static_assert(sizeof(BSIAlignBoneModifierSingleton) == 0x8);
}
