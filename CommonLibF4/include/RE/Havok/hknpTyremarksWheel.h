#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpTyremarksWheel :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpTyremarksWheel };
		static constexpr auto VTABLE{ VTABLE::hknpTyremarksWheel };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hknpTyremarksWheel) == 0x28);
}
