#pragma once

#include "RE/Havok/hkLifoAllocator.h"

namespace RE
{
	class hkMemoryAllocator;

	class hkMemoryRouter
	{
	public:
		using Allocator = hkMemoryAllocator;
		using Stack = hkLifoAllocator;

		[[nodiscard]] static hkMemoryRouter& GetInstance()
		{
			return *GetInstancePtr();
		}

		[[nodiscard]] static hkMemoryRouter* GetInstancePtr()
		{
			static REL::Relocation<std::uint32_t*> slot{ REL::RelocationID(878080, 2787927) };
			return static_cast<hkMemoryRouter*>(REX::W32::TlsGetValue(*slot));
		}

		static void ReplaceInstance(hkMemoryRouter* a_router)
		{
			static REL::Relocation<std::uint32_t*> slot{ REL::RelocationID(878080, 2787927) };
			REX::W32::TlsSetValue(*slot, a_router);
		}

		/**
		 * A block of a_size bytes from a_allocator, with the size kept in front of it so that EasyFree needs none.
		 */
		[[nodiscard]] static void* EasyAlloc(hkMemoryAllocator& a_allocator, std::int32_t a_size)
		{
			using func_t = decltype(&hkMemoryRouter::EasyAlloc);
			static REL::Relocation<func_t> func{ REL::RelocationID(1247772, 2255552) };  // VR: tested
			return func(a_allocator, a_size);
		}

		static void EasyFree(hkMemoryAllocator& a_allocator, void* a_memory)
		{
			using func_t = decltype(&hkMemoryRouter::EasyFree);
			static REL::Relocation<func_t> func{ REL::RelocationID(715945, 2255554) };  // VR: tested
			return func(a_allocator, a_memory);
		}

		/**
		 * EasyAlloc's block aligned to a_alignment, a power of two. Free it with AlignedFree.
		 */
		[[nodiscard]] static void* AlignedAlloc(hkMemoryAllocator& a_allocator, std::int32_t a_size, std::int32_t a_alignment)
		{
			using func_t = decltype(&hkMemoryRouter::AlignedAlloc);
			static REL::Relocation<func_t> func{ REL::RelocationID(462960, 2255550) };  // VR: tested
			return func(a_allocator, a_size, a_alignment);
		}

		static void AlignedFree(hkMemoryAllocator& a_allocator, void* a_memory)
		{
			using func_t = decltype(&hkMemoryRouter::AlignedFree);
			static REL::Relocation<func_t> func{ REL::RelocationID(1513834, 2255551) };  // VR: tested
			return func(a_allocator, a_memory);
		}

		/**
		 * The size an EasyAlloc block was asked for: EasyAlloc keeps it 8 bytes before the block, after the
		 * allocator. a_allocator isn't read, as in the game's function.
		 */
		[[nodiscard]] static std::int32_t GetEasyAllocSize([[maybe_unused]] const hkMemoryAllocator& a_allocator, const void* a_memory) noexcept
		{
			return *reinterpret_cast<const std::int32_t*>(static_cast<const std::byte*>(a_memory) - 8);
		}

		/**
		 * Resets the peak statistics of the router's debug, heap, solver and temp allocators (each one's slot 0A).
		 */
		void ResetPeakMemoryStatistics()
		{
			using func_t = decltype(&hkMemoryRouter::ResetPeakMemoryStatistics);
			static REL::Relocation<func_t> func{ REL::VariantID(290373, 2255549, 0x1534D50) };  // VR: checked
			func(this);
		}

		void                 SetDebug(Allocator* a_val) noexcept { debug = a_val; }
		void                 SetHeap(Allocator* a_val) noexcept { heap = a_val; }
		void                 SetSolver(Allocator* a_val) noexcept { solver = a_val; }
		void                 SetTemp(Allocator* a_val) noexcept { temp = a_val; }
		[[nodiscard]] Stack& GetStack() noexcept { return stack; }

		// members
		Stack              stack;                  // 00
		hkMemoryAllocator* temp{ nullptr };        // 50
		hkMemoryAllocator* heap{ nullptr };        // 58
		hkMemoryAllocator* debug{ nullptr };       // 60
		hkMemoryAllocator* solver{ nullptr };      // 68
		void*              userData{ nullptr };    // 70
		std::uint32_t      refObjLocalStore{ 0 };  // 78
	};
	static_assert(sizeof(hkMemoryRouter) == 0x80);
}
