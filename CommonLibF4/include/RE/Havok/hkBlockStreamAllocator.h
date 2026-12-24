#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkBlockStreamAllocator :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBlockStreamAllocator };
		static constexpr auto VTABLE{ VTABLE::hkBlockStreamAllocator };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
	};
	static_assert(sizeof(hkBlockStreamAllocator) == 0x10);

	/**
	 * A hkBlockStreamAllocator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkFixedBlockStreamAllocator :
		public hkBlockStreamAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkFixedBlockStreamAllocator };
		static constexpr auto VTABLE{ VTABLE::hkFixedBlockStreamAllocator };

		// members
		std::uint8_t unk10[0x60];  // 10
	};
	static_assert(sizeof(hkFixedBlockStreamAllocator) == 0x70);
}
