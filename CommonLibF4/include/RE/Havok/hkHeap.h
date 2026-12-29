#pragma once

#include "RE/Havok/hkMemoryAllocator.h"
#include "RE/Havok/hkMemoryRouter.h"
#include "RE/Havok/hkRefPtr.h"

namespace RE
{
	/**
	 * The Havok heap of the calling thread, 16-byte aligned. A block is freed by the size it was asked for, on any thread
	 * that has a hkMemoryRouter (the game's threads and Havok's workers do).
	 */
	struct hkHeap
	{
	public:
		[[nodiscard]] static void* Alloc(std::int32_t a_size) { return hkMemoryRouter::GetInstance().heap->BlockAlloc(a_size); }

		static void Free(void* a_memory, std::int32_t a_size)
		{
			if (a_memory) {
				hkMemoryRouter::GetInstance().heap->BlockFree(a_memory, a_size);
			}
		}
	};

	/**
	 * Makes a counted object of a mod's own class with one reference, which the pointer returned holds: what a Havok
	 * object needs before the engine may keep it. T has HK_HEAP_REDEFINE_NEW, so that the last reference frees it where it
	 * came from.
	 */
	template <class T, class... Args>
	[[nodiscard]] hkRefPtr<T> hkMakeReferenced(Args&&... a_args)
	{
		static_assert(std::is_base_of_v<hkReferencedObject, T>);
		static_assert(
			requires { typename T::hkHeapObject; }, "T needs HK_HEAP_REDEFINE_NEW()");
		hkRefPtr<T> result;
		result._ptr = new T(std::forward<Args>(a_args)...);
		result._ptr->memSizeAndRefCount = 0xFFFF0001;
		return result;
	}
}

/**
 * Puts a class's objects on the Havok heap, with their own size: for the classes whose virtual destructor is the game's, and
 * for a mod's own that derive from hkReferencedObject and that the engine deletes. new and delete need a thread with a
 * hkMemoryRouter: no thread has one before Havok has started, as at plugin load.
 */
#define HK_HEAP_REDEFINE_NEW()                                                                                                                 \
	using hkHeapObject = void;                                                                                                                 \
	[[nodiscard]] void* operator new(std::size_t a_size) { return RE::hkHeap::Alloc(static_cast<std::int32_t>(a_size)); }                      \
	[[nodiscard]] void* operator new(std::size_t, void* a_memory) noexcept { return a_memory; }                                                \
	void                operator delete(void* a_memory, std::size_t a_size) { RE::hkHeap::Free(a_memory, static_cast<std::int32_t>(a_size)); } \
	void                operator delete(void*, void*) noexcept {}
