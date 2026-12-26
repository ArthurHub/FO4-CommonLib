#pragma once

#include "RE/Havok/hkMemoryAllocator.h"

namespace RE
{
	/**
	 * Hands out memory of the C runtime, aligned. The game has one, a static.
	 */
	class __declspec(novtable) hkMallocAllocator :
		public hkMemoryAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMallocAllocator };
		static constexpr auto VTABLE{ VTABLE::hkMallocAllocator };

		// override (hkMemoryAllocator)
		void*        BlockAlloc(std::int32_t a_numBytes) override;                                 // 01
		void         BlockFree(void* a_ptr, std::int32_t a_numBytes) override;                     // 02
		void         GetMemoryStatistics(MemoryStatistics& a_stats) const override;                // 08
		std::int32_t GetAllocatedSize(const void* a_obj, std::int32_t a_numBytes) const override;  // 09
		void         ResetPeakMemoryStatistics() override;                                         // 0A

		// members
		std::int32_t align;        // 08
		std::int32_t currentUsed;  // 0C - bytes
		std::int32_t peakUse;      // 10
	};
	static_assert(sizeof(hkMallocAllocator) == 0x18);
}
