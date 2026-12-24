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
		virtual void ConstructPickCacheImpl();  // 02 - PDB: BSLimbIKModifierUtility::ConstructPickCacheImpl(BSLimbIKModifierCastInfo*&,hkbContext&,hkVector4f&,hkVector4f&)
		virtual void CastRayImpl();             // 03 - PDB: BSLimbIKModifierUtility::CastRayImpl(BSLimbIKModifierCastInfo*,hkVector4f&,hkVector4f&,float&,hkVector4f&)
	};
	static_assert(sizeof(BSILimbIKModifierSingleton) == 0x8);
}
