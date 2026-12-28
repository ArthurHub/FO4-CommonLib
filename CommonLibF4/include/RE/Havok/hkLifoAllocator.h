#pragma once

#include "RE/Havok/hkMemoryAllocator.h"

namespace RE
{
	class __declspec(novtable) hkLifoAllocator :
		public hkMemoryAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkLifoAllocator };
		static constexpr auto VTABLE{ VTABLE::hkLifoAllocator };

		class Implementation;

		hkLifoAllocator() { stl::emplace_vtable(this); }

		// override (hkMemoryAllocator)
		void* BlockAlloc(std::int32_t a_numBytesIn) override  // 01
		{
			using func_t = decltype(&hkLifoAllocator::BlockAlloc);
			static REL::Relocation<func_t> func{ REL::VariantID(605837, 2256189, 0x158DBB0) };  // VR: checked
			return func(this, a_numBytesIn);
		}

		void BlockFree(void* a_ptr, std::int32_t a_numBytesIn) override  // 02
		{
			using func_t = decltype(&hkLifoAllocator::BlockFree);
			static REL::Relocation<func_t> func{ REL::VariantID(778687, 2256190, 0x158DBF0) };  // VR: checked
			return func(this, a_ptr, a_numBytesIn);
		}

		void* BufAlloc(std::int32_t& a_reqNumBytesInOut) override  // 03
		{
			using func_t = decltype(&hkLifoAllocator::BufAlloc);
			static REL::Relocation<func_t> func{ REL::VariantID(951267, 2256191, 0x158DC30) };  // VR: checked
			return func(this, a_reqNumBytesInOut);
		}

		void BufFree(void* a_ptr, std::int32_t a_numBytes) override  // 04
		{
			using func_t = decltype(&hkLifoAllocator::BufFree);
			static REL::Relocation<func_t> func{ REL::VariantID(1123850, 2256192, 0x158DC70) };  // VR: checked
			return func(this, a_ptr, a_numBytes);
		}

		void* BufRealloc(void* a_old, std::int32_t a_oldNumBytes, std::int32_t& a_reqNumBytesInOut) override  // 05
		{
			using func_t = decltype(&hkLifoAllocator::BufRealloc);
			static REL::Relocation<func_t> func{ REL::VariantID(1296646, 2256193, 0x158DCB0) };  // VR: checked
			return func(this, a_old, a_oldNumBytes, a_reqNumBytesInOut);
		}

		void GetMemoryStatistics(
			[[maybe_unused]] MemoryStatistics& a_stats) const override { return; }  // 08
		std::int32_t GetAllocatedSize(
			[[maybe_unused]] const void* a_obj,
			std::int32_t                 a_numBytes) const override { return a_numBytes; }  // 09

		/**
		 * BlockAlloc when the slab is full: a new slab, or the large allocator for a block larger than a slab.
		 */
		void* AllocateFromNewSlab(std::int32_t a_numBytes)
		{
			using func_t = decltype(&hkLifoAllocator::AllocateFromNewSlab);
			static REL::Relocation<func_t> func{ REL::RelocationID(1110224, 2256194) };  // VR: tested
			return func(this, a_numBytes);
		}

		/**
		 * BlockFree of a block that isn't the last one made.
		 */
		void SlowBlockFree(void* a_ptr, std::int32_t a_numBytes)
		{
			using func_t = decltype(&hkLifoAllocator::SlowBlockFree);
			static REL::Relocation<func_t> func{ REL::RelocationID(816831, 2256196) };  // VR: tested
			return func(this, a_ptr, a_numBytes);
		}

		void Init(
			hkMemoryAllocator* a_slabAllocator,
			hkMemoryAllocator* a_largeAllocator,
			hkMemoryAllocator* a_internalAllocator)
		{
			using func_t = decltype(&hkLifoAllocator::Init);
			static REL::Relocation<func_t> func{ REL::RelocationID(1417289, 2256187) };
			return func(this, a_slabAllocator, a_largeAllocator, a_internalAllocator);
		}

		void Quit(hkMemoryAllocator** a_allocators)
		{
			using func_t = decltype(&hkLifoAllocator::Quit);
			static REL::Relocation<func_t> func{ REL::RelocationID(1058127, 2256188) };  // VR: checked
			return func(this, a_allocators);
		}

		// members
		Implementation*    impl{ nullptr };               // 08
		const std::int32_t slabSize{ 0x8000 };            // 10
		void*              cur{ nullptr };                // 18
		void*              end{ nullptr };                // 20
		void*              firstNonLifoEnd{ nullptr };    // 28
		void*              cachedEmptySlab{ nullptr };    // 30
		hkMemoryAllocator* slabAllocator{ nullptr };      // 38
		hkMemoryAllocator* largeAllocator{ nullptr };     // 40
		hkMemoryAllocator* internalAllocator{ nullptr };  // 48
	};
	static_assert(sizeof(hkLifoAllocator) == 0x50);
}
