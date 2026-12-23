#pragma once

#include "RE/Bethesda/BSIDirectAtModifierSingleton.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSIDirectAtModifierSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSDirectAtModifierInterface :
		public BSIDirectAtModifierSingleton,                 // 00
		public BSTSingletonSDM<BSDirectAtModifierInterface>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDirectAtModifierInterface };
		static constexpr auto VTABLE{ VTABLE::BSDirectAtModifierInterface };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(BSDirectAtModifierInterface) == 0x10);
}
