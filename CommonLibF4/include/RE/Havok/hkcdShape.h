#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkcdShape :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdShape };
		static constexpr auto VTABLE{ VTABLE::hkcdShape };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkcdShape) == 0x18);
}
