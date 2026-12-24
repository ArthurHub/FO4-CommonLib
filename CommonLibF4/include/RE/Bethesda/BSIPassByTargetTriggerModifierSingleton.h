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
		virtual bool GetEnabledImpl(hkbContext& a_context);  // 01
		virtual void GetInfoImpl();                          // 02 - PDB: BSPassByTargetTriggerModifierInterface::GetInfoImpl(hkbContext&,hkVector4f&,hkVector4f&)
		virtual void GetMovementDirectionImpl();             // 03 - PDB: BSPassByTargetTriggerModifierInterface::GetMovementDirectionImpl(hkbContext&,hkVector4f&)
	};
	static_assert(sizeof(BSIPassByTargetTriggerModifierSingleton) == 0x8);
}
