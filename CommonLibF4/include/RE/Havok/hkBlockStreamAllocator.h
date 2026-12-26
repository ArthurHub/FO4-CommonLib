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

		using Block = hkBlockStreamBase::Block;

		// add
		virtual void         BlockAllocBatch(Block** a_blocksOut, std::int32_t a_numBlocks);              // 04
		virtual void         BlockFreeBatch(Block** a_blocks, std::int32_t a_numBlocks);                  // 05
		virtual std::int32_t GetBytesUsed() const;                                                        // 06
		virtual std::int32_t GetMaxBytesUsed() const;                                                     // 07
		virtual std::int32_t GetCapacity() const;                                                         // 08
		virtual void         FreeAllRemainingAllocations();                                               // 09
		virtual void         GetMemoryStatistics(hkMemoryAllocator::MemoryStatistics& a_statsOut) const;  // 0A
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
