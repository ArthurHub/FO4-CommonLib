#pragma once

#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	class hkMemorySnapshot;

	class __declspec(novtable) hkMemoryAllocator
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryAllocator };
		static constexpr auto VTABLE{ VTABLE::hkMemoryAllocator };

		using MemoryWalkCallback = void(void* a_start, std::size_t a_size, bool a_allocated, std::int32_t a_pool, void* a_param);

		class ExtendedInterface;

		/**
		 * An allocator's numbers, in bytes; -1 is "not known".
		 */
		struct MemoryStatistics
		{
		public:
			static constexpr std::int64_t kInfinite = -1;

			// members
			std::int64_t allocated{ kInfinite };       // 00 - taken from the system
			std::int64_t inUse{ kInfinite };           // 08
			std::int64_t peakInUse{ kInfinite };       // 10
			std::int64_t available{ kInfinite };       // 18 - free without asking the system for more
			std::int64_t totalAvailable{ kInfinite };  // 20
			std::int64_t largestBlock{ kInfinite };    // 28
		};
		static_assert(sizeof(MemoryStatistics) == 0x30);

		virtual ~hkMemoryAllocator() = default;  // 00

		// add
		virtual void* BlockAlloc(std::int32_t a_numBytesIn) = 0;                                             // 01
		virtual void  BlockFree(void* a_ptr, std::int32_t a_numBytesIn) = 0;                                 // 02
		virtual void* BufAlloc(std::int32_t& a_reqNumBytesInOut) { return BlockAlloc(a_reqNumBytesInOut); }  // 03
		virtual void  BufFree(void* a_ptr, std::int32_t a_numBytes) { BlockFree(a_ptr, a_numBytes); }        // 04

		virtual void* BufRealloc(void* a_old, std::int32_t a_oldNumBytes, std::int32_t& a_reqNumBytesInOut)  // 05
		{
			auto mem = BufAlloc(a_reqNumBytesInOut);
			if (mem) {
				std::memcpy(
					mem,
					a_old,
					std::min(a_oldNumBytes, a_reqNumBytesInOut));
			}
			BufFree(a_old, a_oldNumBytes);
			return mem;
		}

		virtual void BlockAllocBatch(void** a_ptrsOut, std::int32_t a_numPtrs, std::int32_t a_blockSize)  // 06
		{
			if (a_numPtrs > 0) {
				for (std::uint32_t i = 0; i < static_cast<std::uint32_t>(a_numPtrs); ++i) {
					a_ptrsOut[i] = BlockAlloc(a_blockSize);
				}
			}
		}

		virtual void BlockFreeBatch(void** a_ptrsIn, std::int32_t a_numPtrs, std::int32_t a_blockSize)  // 07
		{
			if (a_numPtrs > 0) {
				for (std::uint32_t i = 0; i < static_cast<std::uint32_t>(a_numPtrs); ++i) {
					BlockFree(a_ptrsIn[i], a_blockSize);
				}
			}
		}

		virtual void               GetMemoryStatistics(MemoryStatistics& a_stats) const = 0;                // 08
		virtual std::int32_t       GetAllocatedSize(const void* a_obj, std::int32_t a_numBytes) const = 0;  // 09
		virtual void               ResetPeakMemoryStatistics() { return; }                                  // 0A
		virtual ExtendedInterface* GetExtendedInterface() { return nullptr; }                               // 0B
	};
	static_assert(sizeof(hkMemoryAllocator) == 0x8);

	/**
	 * What a heap can do besides handing out memory (hkMemoryAllocator::GetExtendedInterface).
	 */
	class __declspec(novtable) hkMemoryAllocator::ExtendedInterface
	{
	public:
		virtual ~ExtendedInterface() = default;  // 00

		// add
		virtual void          GarbageCollect() = 0;                                                            // 01 - gives free memory back to the system
		virtual void          IncrementalGarbageCollect(std::int32_t a_numBlocks) = 0;                         // 02
		virtual hkResult      SetMemorySoftLimit(std::uint64_t a_maxMemory) = 0;                               // 03
		virtual std::uint64_t GetMemorySoftLimit() const = 0;                                                  // 04
		virtual bool          CanAllocTotal(std::int32_t a_numBytes) = 0;                                      // 05
		virtual hkResult      WalkMemory(MemoryWalkCallback* a_callback, void* a_param) = 0;                   // 06
		virtual std::uint64_t GetApproxTotalAllocated() const = 0;                                             // 07
		virtual void          SetScrubValues(std::uint32_t a_allocValue, std::uint32_t a_freeValue) = 0;       // 08
		virtual std::int32_t  AddToSnapshot(hkMemorySnapshot& a_snapshot, std::int32_t a_parentProvider) = 0;  // 09
	};
	static_assert(sizeof(hkMemoryAllocator::ExtendedInterface) == 0x8);
}
