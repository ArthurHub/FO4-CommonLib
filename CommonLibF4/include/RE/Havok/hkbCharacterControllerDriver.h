#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterControllerDriver :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterControllerDriver };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterControllerDriver };

		// members
		std::uint8_t unk10[0x80];  // 10
	};
	static_assert(sizeof(hkbCharacterControllerDriver) == 0x90);
}
