#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclWorld :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclWorld };
		static constexpr auto VTABLE{ VTABLE::hclWorld };

		// members
		std::uint8_t unk10[0x90];  // 10
	};
	static_assert(sizeof(hclWorld) == 0xA0);

	/**
	 * A hclWorld of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBSWorld :
		public hclWorld  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBSWorld };
		static constexpr auto VTABLE{ VTABLE::hclBSWorld };

		// members
		std::uint8_t unkA0[0x8];  // A0
	};
	static_assert(sizeof(hclBSWorld) == 0xA8);
}
