#pragma once

#include "RE/NetImmerse/NiObjectNET.h"

namespace RE
{
	/**
	 * A NiObjectNET of the engine's. It adds no fields to NiObjectNET.
	 */
	class __declspec(novtable) NiSequenceStreamHelper :
		public NiObjectNET  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSequenceStreamHelper };
		static constexpr auto VTABLE{ VTABLE::NiSequenceStreamHelper };
	};
	static_assert(sizeof(NiSequenceStreamHelper) == 0x28);
}
