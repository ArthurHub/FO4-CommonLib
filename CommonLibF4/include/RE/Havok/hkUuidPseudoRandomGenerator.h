#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkUuidPseudoRandomGenerator :
		public hkReferencedObject,                       // 00
		public hkSingleton<hkUuidPseudoRandomGenerator>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkUuidPseudoRandomGenerator };
		static constexpr auto VTABLE{ VTABLE::hkUuidPseudoRandomGenerator };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkUuidPseudoRandomGenerator) == 0x20);
}
