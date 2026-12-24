#pragma once

#include "RE/Havok/hkMemoryAllocator.h"

namespace RE
{
	/**
	 * The allocator of Havok's debug containers: it hands each call to the debug allocator of the calling thread's
	 * hkMemoryRouter (router +0x60), so the thread must have one.
	 */
	struct hkContainerDebugAllocator
	{
	public:
		/**
		 * The forwarder: a vtable only. 8 by Havok's constant delete on all four runtimes; the game's temp, heap and
		 * debug allocators are statics 8 bytes apart.
		 */
		class __declspec(novtable) Allocator :
			public hkMemoryAllocator  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkContainerDebugAllocator__Allocator };
			static constexpr auto VTABLE{ VTABLE::hkContainerDebugAllocator__Allocator };

			// override (hkMemoryAllocator)
			void*        BlockAlloc(std::int32_t a_numBytes) override;                                                    // 01
			void         BlockFree(void* a_ptr, std::int32_t a_numBytes) override;                                        // 02
			void*        BufAlloc(std::int32_t& a_reqNumBytesInOut) override;                                             // 03
			void         BufFree(void* a_ptr, std::int32_t a_numBytes) override;                                          // 04
			void*        BufRealloc(void* a_old, std::int32_t a_oldNumBytes, std::int32_t& a_reqNumBytesInOut) override;  // 05
			void         GetMemoryStatistics(MemoryStatistics& a_usage) const override;                                   // 08
			std::int32_t GetAllocatedSize(const void* a_obj, std::int32_t a_numBytes) const override;                     // 09
		};
		static_assert(sizeof(Allocator) == 0x8);

		[[nodiscard]] static Allocator* GetSingleton()
		{
			static REL::Relocation<Allocator*> singleton{ REL::RelocationID(629588, 2665427) };  // VR: checked
			return singleton.get();
		}
	};
	static_assert(std::is_empty_v<hkContainerDebugAllocator>);
}
