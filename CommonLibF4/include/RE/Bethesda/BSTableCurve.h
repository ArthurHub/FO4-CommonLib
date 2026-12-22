#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSTableCurve :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTableCurve };
		static constexpr auto VTABLE{ VTABLE::BSTableCurve };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(BSTableCurve) == 0x20);
}
