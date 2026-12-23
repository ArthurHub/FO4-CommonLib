#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSCloneReserver :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCloneReserver };
		static constexpr auto VTABLE{ VTABLE::BSCloneReserver };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(BSCloneReserver) == 0x20);
}
