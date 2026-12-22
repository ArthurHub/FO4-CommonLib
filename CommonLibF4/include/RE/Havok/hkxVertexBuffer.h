#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxVertexBuffer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkxVertexBuffer };

		// members
		std::uint8_t unk10[0x78];  // 10
	};
	static_assert(sizeof(hkxVertexBuffer) == 0x88);
}
