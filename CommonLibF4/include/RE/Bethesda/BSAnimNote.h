#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSAnimNote :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAnimNote };
		static constexpr auto VTABLE{ VTABLE::BSAnimNote };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BSAnimNote) == 0x18);

	/**
	 * A BSAnimNote of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSGrabIKNote :
		public BSAnimNote  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGrabIKNote };
		static constexpr auto VTABLE{ VTABLE::BSGrabIKNote };

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(BSGrabIKNote) == 0x28);

	/**
	 * A BSAnimNote of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSLookIKNote :
		public BSAnimNote  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLookIKNote };
		static constexpr auto VTABLE{ VTABLE::BSLookIKNote };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(BSLookIKNote) == 0x20);
}
