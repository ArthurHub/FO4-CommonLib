#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	struct hkbExpressionData;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbExpressionDataArray :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbExpressionDataArray };
		static constexpr auto VTABLE{ VTABLE::hkbExpressionDataArray };

		// members
		hkArray<hkbExpressionData> expressionsData;  // 10
	};
	static_assert(sizeof(hkbExpressionDataArray) == 0x20);
}
