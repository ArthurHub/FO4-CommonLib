#pragma once

#include "RE/Bethesda/BSIRagdollContactListenerModifierSingleton.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSIRagdollContactListenerModifierSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSRagdollContactListenerModifierInterface :
		public BSIRagdollContactListenerModifierSingleton,                 // 00
		public BSTSingletonSDM<BSRagdollContactListenerModifierInterface>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSRagdollContactListenerModifierInterface };
		static constexpr auto VTABLE{ VTABLE::BSRagdollContactListenerModifierInterface };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(BSRagdollContactListenerModifierInterface) == 0x10);
}
