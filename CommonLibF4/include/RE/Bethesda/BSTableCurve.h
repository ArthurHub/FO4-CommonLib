#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's.
	 */
	class __declspec(novtable) BSTableCurve :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTableCurve };
		static constexpr auto VTABLE{ VTABLE::BSTableCurve };

		// members
		float*        table;      // 10
		std::uint32_t tableSize;  // 18
	};
	static_assert(sizeof(BSTableCurve) == 0x20);
}
