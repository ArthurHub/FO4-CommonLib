#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbCustomIdSelector :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomIdSelector };
		static constexpr auto VTABLE{ VTABLE::hkbCustomIdSelector };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
	};
	static_assert(sizeof(hkbCustomIdSelector) == 0x10);

	/**
	 * A hkbCustomIdSelector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbStateChooserWrapper :
		public hkbCustomIdSelector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateChooserWrapper };
		static constexpr auto VTABLE{ VTABLE::hkbStateChooserWrapper };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbStateChooserWrapper) == 0x18);

	/**
	 * A hkbCustomIdSelector of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbTestIdSelector :
		public hkbCustomIdSelector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbTestIdSelector };
		static constexpr auto VTABLE{ VTABLE::hkbTestIdSelector };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbTestIdSelector) == 0x20);
}
