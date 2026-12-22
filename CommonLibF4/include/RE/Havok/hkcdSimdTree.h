#pragma once

#include "RE/Havok/hkBaseObject.h"

namespace RE
{
	/**
	 * A hkBaseObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkcdSimdTree :
		public hkBaseObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdSimdTree };
		static constexpr auto VTABLE{ VTABLE::hkcdSimdTree };

		// add
		virtual void Unk_02();  // 02 - hkcdSimdTree::checkIntegrity

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(hkcdSimdTree) == 0x18);
}
