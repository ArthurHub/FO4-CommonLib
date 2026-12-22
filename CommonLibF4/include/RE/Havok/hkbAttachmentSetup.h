#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbAttachmentSetup :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAttachmentSetup };
		static constexpr auto VTABLE{ VTABLE::hkbAttachmentSetup };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbAttachmentSetup) == 0x30);
}
