#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpRefWorldCinfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRefWorldCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpRefWorldCinfo };

		// members
		std::uint8_t unk10[0x100];  // 10
	};
	static_assert(sizeof(hknpRefWorldCinfo) == 0x110);
}
