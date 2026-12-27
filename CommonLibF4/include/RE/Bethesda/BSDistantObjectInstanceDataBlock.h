#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) BSDistantObjectInstanceDataBlock :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDistantObjectInstanceDataBlock };
		static constexpr auto VTABLE{ VTABLE::BSDistantObjectInstanceDataBlock };

		// members
		void*          instances;      // 10
		std::uint32_t* ids;            // 18
		std::uint32_t  instanceCount;  // 20
		std::uint32_t  object;         // 24
	};
	static_assert(sizeof(BSDistantObjectInstanceDataBlock) == 0x28);
}
