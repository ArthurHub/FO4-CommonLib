#pragma once

#include "RE/Bethesda/BSILimbIKModifierSingleton.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSILimbIKModifierSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSLimbIKModifierUtility :
		public BSILimbIKModifierSingleton,               // 00
		public BSTSingletonSDM<BSLimbIKModifierUtility>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLimbIKModifierUtility };
		static constexpr auto VTABLE{ VTABLE::BSLimbIKModifierUtility };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(BSLimbIKModifierUtility) == 0x10);
}
