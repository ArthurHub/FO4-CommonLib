#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbExpressionDataArray :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbExpressionDataArray };
		static constexpr auto VTABLE{ VTABLE::hkbExpressionDataArray };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbExpressionDataArray) == 0x20);
}
