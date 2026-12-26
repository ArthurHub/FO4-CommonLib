#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbModifier.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbEvaluateExpressionModifierInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEvaluateExpressionModifierInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbEvaluateExpressionModifierInternalState };

		// members
		hkArray<hkbEvaluateExpressionModifier::InternalExpressionData> internalExpressionsData;  // 10
	};
	static_assert(sizeof(hkbEvaluateExpressionModifierInternalState) == 0x20);
}
