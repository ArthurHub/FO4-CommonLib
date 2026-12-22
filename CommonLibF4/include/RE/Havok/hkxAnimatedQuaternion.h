#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxAnimatedQuaternion :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxAnimatedQuaternion };
		static constexpr auto VTABLE{ VTABLE::hkxAnimatedQuaternion };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkxAnimatedQuaternion) == 0x20);
}
