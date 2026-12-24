#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IBehaviorGraphSwapSingleton
	{
	public:
		static constexpr auto RTTI{ RTTI::IBehaviorGraphSwapSingleton };
		static constexpr auto VTABLE{ VTABLE::IBehaviorGraphSwapSingleton };

		// add
		virtual ~IBehaviorGraphSwapSingleton();  // 00
		virtual void OnActivateImpl();           // 01 - PDB: BSBehaviorGraphSwapSingleton::OnActivateImpl(hkbContext&,BSBehaviorGraphSwapGenerator&)
		virtual void OnDeactivateImpl();         // 02 - PDB: BSBehaviorGraphSwapSingleton::OnDeactivateImpl(hkbContext&,BSBehaviorGraphSwapGenerator&)
	};
	static_assert(sizeof(IBehaviorGraphSwapSingleton) == 0x8);
}
