#pragma once

#include "RE/Havok/hkMemoryAllocator.h"

namespace RE
{
	/**
	 * A thread's own cache of small blocks in front of the shared heap: 17 rows of one size each, with a list of free
	 * blocks. A single block of up to 640 bytes comes from its row, a batch of them up to 8 KB; the rest straight from the
	 * heap. The main thread's is in the game's bhkMemorySystem (+560).
	 */
	class __declspec(novtable) hkThreadMemory :
		public hkMemoryAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkThreadMemory };
		static constexpr auto VTABLE{ VTABLE::hkThreadMemory };

		struct FreeList
		{
		public:
			// members
			void*        head;         // 00 - each free block starts with the next one's address
			std::int32_t numElements;  // 08
		};
		static_assert(sizeof(FreeList) == 0x10);

		// override (hkMemoryAllocator)
		void*        BlockAlloc(std::int32_t a_numBytes) override;                                                  // 01
		void         BlockFree(void* a_ptr, std::int32_t a_numBytes) override;                                      // 02
		void*        BufAlloc(std::int32_t& a_numBytes) override;                                                   // 03
		void         BufFree(void* a_ptr, std::int32_t a_numBytes) override;                                        // 04
		void*        BufRealloc(void* a_old, std::int32_t a_oldNumBytes, std::int32_t& a_numBytes) override;        // 05
		void         BlockAllocBatch(void** a_ptrsOut, std::int32_t a_numPtrs, std::int32_t a_blockSize) override;  // 06
		void         BlockFreeBatch(void** a_ptrsIn, std::int32_t a_numPtrs, std::int32_t a_blockSize) override;    // 07
		void         GetMemoryStatistics(MemoryStatistics& a_stats) const override;                                 // 08
		std::int32_t GetAllocatedSize(const void* a_obj, std::int32_t a_numBytes) const override;                   // 09

		// add
		virtual void ReleaseCachedMemory();  // 0C - gives every cached block back to the shared heap

		// members
		hkMemoryAllocator* memory;                 // 008 - the shared heap
		std::int32_t       maxNumElemsOnFreeList;  // 010
		FreeList           freeLists[17];          // 018 - by row
		std::int32_t       rowToSize[17];          // 128 - bytes
		std::int8_t        smallSizeToRow[41];     // 16C - by size over 16, rounded up
		std::int32_t       largeSizeToRow[8];      // 198 - by size less 1 over 1024
	};
	static_assert(sizeof(hkThreadMemory) == 0x1B8);
}
