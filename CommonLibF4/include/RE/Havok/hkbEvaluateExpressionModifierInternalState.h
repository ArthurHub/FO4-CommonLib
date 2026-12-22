#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEvaluateExpressionModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEvaluateExpressionModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbEvaluateExpressionModifierInternalState };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbEvaluateExpressionModifierInternalState) == 0x20);
}
