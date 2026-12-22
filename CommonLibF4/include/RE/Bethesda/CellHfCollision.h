#pragma once

#include "RE/NetImmerse/NiRefObject.h"

namespace RE
{
	/**
	 * A NiRefObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CellHfCollision :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CellHfCollision };
		static constexpr auto VTABLE{ VTABLE::CellHfCollision };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(CellHfCollision) == 0x28);
}
