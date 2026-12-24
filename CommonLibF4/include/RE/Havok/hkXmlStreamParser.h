#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkXmlStreamParser :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlStreamParser };
		static constexpr auto VTABLE{ VTABLE::hkXmlStreamParser };

		// members
		std::uint8_t unk10[0xA8];  // 10
	};
	static_assert(sizeof(hkXmlStreamParser) == 0xB8);
}
