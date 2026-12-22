#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hknpCharacterProxyCinfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCharacterProxyCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpCharacterProxyCinfo };

		// members
		std::uint8_t unk10[0xA0];  // 10
	};
	static_assert(sizeof(hknpCharacterProxyCinfo) == 0xB0);
}
