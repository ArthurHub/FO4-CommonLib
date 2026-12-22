#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxVertexAnimation :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxVertexAnimation };
		static constexpr auto VTABLE{ VTABLE::hkxVertexAnimation };

		// members
		std::uint8_t unk10[0xB0];  // 10
	};
	static_assert(sizeof(hkxVertexAnimation) == 0xC0);
}
