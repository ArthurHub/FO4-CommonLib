#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSAnimNotes :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAnimNotes };
		static constexpr auto VTABLE{ VTABLE::BSAnimNotes };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(BSAnimNotes) == 0x20);
}
