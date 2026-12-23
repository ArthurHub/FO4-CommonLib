#pragma once

#include "RE/Bethesda/BSIPassByTargetTriggerModifierSingleton.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSIPassByTargetTriggerModifierSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPassByTargetTriggerModifierInterface :
		public BSIPassByTargetTriggerModifierSingleton,                 // 00
		public BSTSingletonSDM<BSPassByTargetTriggerModifierInterface>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPassByTargetTriggerModifierInterface };
		static constexpr auto VTABLE{ VTABLE::BSPassByTargetTriggerModifierInterface };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(BSPassByTargetTriggerModifierInterface) == 0x10);
}
