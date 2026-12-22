#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbProjectData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbProjectData };
		static constexpr auto VTABLE{ VTABLE::hkbProjectData };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbProjectData) == 0x30);
}
