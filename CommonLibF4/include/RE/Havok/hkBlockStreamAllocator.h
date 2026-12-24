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
		virtual void BlockAllocBatch();              // 04 - PDB: hkFixedBlockStreamAllocator::blockAllocBatch(hkBlockStreamBase::Block**,int)
		virtual void Unk_05();                       // 05
		virtual void Unk_06();                       // 06
		virtual void Unk_07();                       // 07
		virtual void Unk_08();                       // 08
		virtual void FreeAllRemainingAllocations();  // 09 - PDB: bhkBlockStreamAllocator<2048>::freeAllRemainingAllocations(void)
		virtual void GetMemoryStatistics();          // 0A - PDB: hkFixedBlockStreamAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics&)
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
