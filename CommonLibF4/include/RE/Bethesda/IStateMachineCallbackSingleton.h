#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IStateMachineCallbackSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::IStateMachineCallbackSingleton };
		static constexpr auto VTABLE{ VTABLE::IStateMachineCallbackSingleton };

		// add
		virtual ~IStateMachineCallbackSingleton();  // 00
		virtual void OnActivateImpl();              // 01 - PDB: BSStateMachineCallbackSingleton::OnActivateImpl(hkbContext&,hkbStateMachine&)
		virtual void OnDeactivateImpl();            // 02 - PDB: BSStateMachineCallbackSingleton::OnDeactivateImpl(hkbContext&,hkbStateMachine&)
	};
	static_assert(sizeof(IStateMachineCallbackSingleton) == 0x8);
}
