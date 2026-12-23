#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/IStateMachineCallbackSingleton.h"

namespace RE
{
	/**
	 * A IStateMachineCallbackSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSStateMachineCallbackSingleton :
		public IStateMachineCallbackSingleton,                   // 00
		public BSTSingletonSDM<BSStateMachineCallbackSingleton>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSStateMachineCallbackSingleton };
		static constexpr auto VTABLE{ VTABLE::BSStateMachineCallbackSingleton };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(BSStateMachineCallbackSingleton) == 0x10);
}
