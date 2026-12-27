#pragma once

#include "RE/Bethesda/MemoryManager.h"
#include "RE/Havok/hkMemoryAllocator.h"
#include "RE/Havok/hkMemoryRouter.h"
#include "RE/Havok/hkMemorySystem.h"
#include "RE/Havok/hkSolverAllocator.h"
#include "RE/Havok/hkThreadMemory.h"

namespace RE
{
	/**
	 * The heap behind Havok's threads: 512 MB of addresses, of which it takes what it needs. Small sizes come from rows of
	 * blocks of one size at the low end, the rest from a list of blocks. Its IMemoryHeap side counts the memory
	 * (GetHeapStats).
	 */
	class __declspec(novtable) bhkThreadMemorySource :
		public hkMemoryAllocator,  // 00
		public IMemoryHeap         // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkThreadMemorySource };
		static constexpr auto VTABLE{ VTABLE::bhkThreadMemorySource };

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

		// override (IMemoryHeap)
		std::size_t   Size(const void* a_mem) const override;                                        // 01
		void          GetMemoryStats(MemoryStats* a_stats) override;                                 // 02
		const char*   GetName() const override;                                                      // 07
		void*         Allocate(std::size_t a_size, std::uint32_t a_alignment) override;              // 08
		void          Deallocate(void* a_mem, std::uint32_t a_flags) override;                       // 09
		bool          PointerInHeap(const void* a_pointer) const override;                           // 0A
		std::size_t   TotalSize(const void* a_pointer) const override;                               // 0B
		void          GetHeapStats(HeapStats* a_stats, bool a_fullBlockInfo) override;               // 0C
		bool          ShouldTrySmallBlockPools(std::size_t a_size, MEM_CONTEXT a_context) override;  // 0D
		std::uint32_t GetPageSize() const override;                                                  // 0E

		/**
		 * The constructor: reserves a_size bytes of addresses, rounded up to 2 MB, and takes the memory as it is
		 * needed.
		 */
		[[nodiscard]] bhkThreadMemorySource* ctor(std::int32_t a_size)
		{
			using func_t = decltype(&bhkThreadMemorySource::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(760285, 2281069) };  // VR: checked
			return func(this, a_size);
		}

		// members
		REX::W32::CRITICAL_SECTION criticalSection;  // 10
		void*                      rows;             // 38 - 0x20 bytes for each size of small blocks
		std::uint16_t*             smallSizeToRow;   // 40 - by size over 16, up to 640
		std::uint16_t*             largeSizeToRow;   // 48 - by size over 1024, up to 8 KB
		std::uint64_t              unk50;            // 50
		std::uint64_t              unk58;            // 58
		std::uint64_t              unk60;            // 60
		std::uint64_t              unk68;            // 68
		std::byte*                 reserved;         // 70 - the addresses, as Windows gave them
		std::byte*                 heapBegin;        // 78 - the same from the next multiple of 256 KB
		std::byte*                 firstBlock;       // 80 - after the tables of the rows
		std::byte*                 unk88;            // 88
		std::byte*                 committedEnd;     // 90 - of the low part, which grows up
		std::byte*                 highBegin;        // 98 - of the high part, which grows down
		std::byte*                 heapEnd;          // A0
		std::uint64_t              unkA8;            // A8
		std::uint64_t              unkB0;            // B0
		std::int32_t               heapSize;         // B8 - bytes reserved
		std::uint32_t              unkBC;            // BC
		std::int32_t               numRows;          // C0
		std::int32_t               allocated;        // C4 - bytes in use
		std::uint32_t              numFreeBlocks;    // C8
		std::uint32_t              numBlocks;        // CC
		bool                       unkD0;            // D0
		std::uint8_t               padD1[7];         // D1
	};
	static_assert(sizeof(bhkThreadMemorySource) == 0xD8);

	/**
	 * The game's Havok memory: the shared heap, the main thread's cache of it and router, and the solver's buffer. A thread
	 * that isn't the game's or Havok's own needs ThreadInit before it calls Havok, and ThreadQuit after.
	 */
	class __declspec(novtable) bhkMemorySystem :
		public hkMemorySystem  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkMemorySystem };
		static constexpr auto VTABLE{ VTABLE::bhkMemorySystem };

		/**
		 * The game's, or null before Havok is started.
		 */
		[[nodiscard]] static bhkMemorySystem* GetSingleton()
		{
			static REL::Relocation<bhkMemorySystem**> singleton{ REL::RelocationID(920883, 2704783) };  // VR: tested
			return *singleton;
		}

		// members
		alignas(16) bhkThreadMemorySource heap;         // 010
		alignas(16) hkSolverAllocator solverAllocator;  // 0F0
		alignas(16) hkThreadMemory mainThread;          // 560
		alignas(16) hkMemoryRouter mainRouter;          // 720 - the main thread's
		alignas(16) FrameInfo frameInfo;                // 7A0
	};
	static_assert(sizeof(bhkMemorySystem) == 0x7B0);
	static_assert(offsetof(bhkMemorySystem, mainRouter) == 0x720);
	static_assert(offsetof(bhkMemorySystem, frameInfo) == 0x7A0);
}
