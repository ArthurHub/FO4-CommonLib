#pragma once

#include "RE/Bethesda/BSILookAtModifierSingleton.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSILookAtModifierSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSLookAtModifierInterface :
		public BSILookAtModifierSingleton,                 // 00
		public BSTSingletonSDM<BSLookAtModifierInterface>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLookAtModifierInterface };
		static constexpr auto VTABLE{ VTABLE::BSLookAtModifierInterface };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(BSLookAtModifierInterface) == 0x10);
}
