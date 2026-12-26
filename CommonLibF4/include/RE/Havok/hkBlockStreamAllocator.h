#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkCriticalSection.h"
#include "RE/Havok/hkMemoryAllocator.h"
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

		using Block = hkBlockStreamBase::Block;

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
	 * A hkBlockStreamAllocator of the engine's.
	 */
	class __declspec(novtable) hkFixedBlockStreamAllocator :
		public hkBlockStreamAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkFixedBlockStreamAllocator };
		static constexpr auto VTABLE{ VTABLE::hkFixedBlockStreamAllocator };

		// members
		hkCriticalSection section;                    // 10
		std::uint64_t     pad38;                      // 38
		Block*            blocks;                     // 40
		hkArray<Block*>   freeList;                   // 48
		std::int32_t      capacity;                   // 58 - in blocks
		std::int32_t      minFreeListSize;            // 5C - the least that ever were free
		hkBool            dontDeallocate;             // 60
		hkBool            enableAllocationTimerInfo;  // 61
		std::uint8_t      pad62[14];                  // 62
	};
	static_assert(sizeof(hkFixedBlockStreamAllocator) == 0x70);
}
