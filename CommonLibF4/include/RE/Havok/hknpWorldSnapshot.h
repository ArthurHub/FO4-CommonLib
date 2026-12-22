#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpWorldSnapshot :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpWorldSnapshot };
		static constexpr auto VTABLE{ VTABLE::hknpWorldSnapshot };

		// members
		std::uint8_t unk10[0x140];  // 10
	};
	static_assert(sizeof(hknpWorldSnapshot) == 0x150);
}
