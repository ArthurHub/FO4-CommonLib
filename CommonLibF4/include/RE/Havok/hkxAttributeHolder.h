#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxAttributeHolder :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxAttributeHolder };
		static constexpr auto VTABLE{ VTABLE::hkxAttributeHolder };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkxAttributeHolder) == 0x20);

	/**
	 * A hkxAttributeHolder of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxMaterial :
		public hkxAttributeHolder  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxMaterial };
		static constexpr auto VTABLE{ VTABLE::hkxMaterial };

		// members
		std::uint8_t unk20[0xC0];  // 20
	};
	static_assert(sizeof(hkxMaterial) == 0xE0);
}
