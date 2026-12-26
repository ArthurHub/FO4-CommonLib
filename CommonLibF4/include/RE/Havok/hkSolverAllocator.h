#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkCriticalSection.h"
#include "RE/Havok/hkMemoryAllocator.h"

namespace RE
{
	/**
	 * The allocator of the physics solver: one buffer that is set aside at the start, used up from its start, with a list
	 * of the blocks that were given back. The game's is in its bhkMemorySystem (+F0).
	 */
	class __declspec(novtable) hkSolverAllocator :
		public hkMemoryAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSolverAllocator };
		static constexpr auto VTABLE{ VTABLE::hkSolverAllocator };

		struct Element
		{
		public:
			// members
			std::uint8_t* start;  // 00
			std::int32_t  size;   // 08
		};
		static_assert(sizeof(Element) == 0x10);

		// override (hkMemoryAllocator)
		void*        BlockAlloc(std::int32_t a_numBytes) override;                                 // 01
		void         BlockFree(void* a_ptr, std::int32_t a_numBytes) override;                     // 02
		void*        BufAlloc(std::int32_t& a_numBytes) override;                                  // 03
		void         BufFree(void* a_ptr, std::int32_t a_numBytes) override;                       // 04
		void         GetMemoryStatistics(MemoryStatistics& a_stats) const override;                // 08
		std::int32_t GetAllocatedSize(const void* a_obj, std::int32_t a_numBytes) const override;  // 09
		void         ResetPeakMemoryStatistics() override;                                         // 0A

		// members
		std::uint8_t*        bufferStart;         // 008
		std::uint8_t*        bufferEnd;           // 010
		std::uint8_t*        currentEnd;          // 018 - what is above was never handed out
		std::int32_t         numAllocatedBlocks;  // 020
		std::uint8_t*        peakUse;             // 028
		hkArrayBase<Element> freeElements;        // 030 - over elementsBuffer
		Element              elementsBuffer[64];  // 040
		hkCriticalSection    criticalSection;     // 440
	};
	static_assert(sizeof(hkSolverAllocator) == 0x468);
}
