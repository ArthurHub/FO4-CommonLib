#pragma once

#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	inline void* NiMalloc(std::size_t a_num)
	{
		using func_t = decltype(&NiMalloc);
		static REL::Relocation<func_t> func{ REL::RelocationID(974443, 2268535) };
		return func(a_num);
	}

	inline void NiFree(void* a_ptr)
	{
		using func_t = decltype(&NiFree);
		static REL::Relocation<func_t> func{ REL::RelocationID(242362, 2268539) };
		return func(a_ptr);
	}

	template <class T>
	class NiTMallocInterface
	{
	public:
		[[nodiscard]] static T* allocate(std::size_t a_num) { return NiMalloc(sizeof(T) * a_num); }
		static void             deallocate(T* a_ptr) { NiFree(a_ptr); }
	};

	// The engine's NiNew[] / NiDelete[]: the game's heap (MemoryManager), and for a type with a destructor the element
	// count in the 8 bytes before the elements, as MSVC's new[] lays it out. The engine's arrays grow and free their
	// storage this way, so storage a mod gives an engine array has to come from here.
	template <class T>
	class NiTNewInterface
	{
	public:
		[[nodiscard]] static T* allocate(std::size_t a_num)
		{
			constexpr std::size_t header = cookie ? sizeof(std::size_t) : 0;
			auto* const           mem = static_cast<std::byte*>(RE::malloc(header + sizeof(T) * a_num));
			if (!mem) {
				return nullptr;
			}
			if constexpr (cookie) {
				*reinterpret_cast<std::size_t*>(mem) = a_num;
			}
			auto* const data = reinterpret_cast<T*>(mem + header);
			std::uninitialized_value_construct_n(data, a_num);
			return data;
		}

		static void deallocate(T* a_ptr)
		{
			if (!a_ptr) {
				return;
			}
			if constexpr (cookie) {
				auto* const mem = reinterpret_cast<std::byte*>(a_ptr) - sizeof(std::size_t);
				const auto  num = *reinterpret_cast<std::size_t*>(mem);
				for (auto i = num; i > 0; --i) {
					std::destroy_at(a_ptr + (i - 1));
				}
				RE::free(mem);
			} else {
				RE::free(a_ptr);
			}
		}

	private:
		static constexpr bool cookie = !std::is_trivially_destructible_v<T>;
	};

	/**
	 * Storage from the calling thread's scrap heap, as the engine's NiTScrapArray takes it: short-lived, and it has to be
	 * freed on the thread that took it.
	 */
	template <class T>
	class NiTScrapHeapInterface
	{
	public:
		[[nodiscard]] static T* allocate(std::size_t a_num)
		{
			auto* const heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
			return heap ? static_cast<T*>(heap->Allocate(sizeof(T) * a_num, alignof(void*))) : nullptr;
		}

		static void deallocate(T* a_ptr)
		{
			auto* const heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
			if (a_ptr && heap) {
				heap->Deallocate(a_ptr);
			}
		}
	};
}
