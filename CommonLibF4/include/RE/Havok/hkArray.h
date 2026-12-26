#pragma once

#include "RE/Havok/hkContainerHeapAllocator.h"

namespace RE
{
	struct hkArrayUtil
	{
		/**
		 * Grows the array at a_array (any hkArrayBase) to room for twice its size, or for one element when it is empty (the
		 * engine reads the size, not the capacity), moving the elements; the old storage goes back to a_allocator unless the
		 * array doesn't own it. The capacity is what the allocator gave, in a_elementSize-byte elements.
		 */
		static void ReserveMore(hkMemoryAllocator& a_allocator, void* a_array, std::int32_t a_elementSize)
		{
			using func_t = decltype(&hkArrayUtil::ReserveMore);
			static REL::Relocation<func_t> func{ REL::RelocationID(92548, 2255914) };  // VR: tested
			return func(a_allocator, a_array, a_elementSize);
		}
	};

	/**
	 * Havok's array. It has no destructor, since most are the game's own: an array of a mod's that has grown is freed with
	 * clear_and_deallocate.
	 */
	template <class T>
	class hkArrayBase
	{
	public:
		using size_type = std::int32_t;
		using value_type = T;
		using pointer = value_type*;
		using reference = value_type&;
		using const_reference = const value_type&;
		using iterator = value_type*;
		using const_iterator = const value_type*;

		enum : std::uint32_t
		{
			kCapacityMask = 0x3FFFFFFF,
			kFlagMask = 0xC0000000,
			kDontDeallocateFlag = 0x80000000  // the memory isn't the heap's: it is inline, or there is none
		};

		[[nodiscard]] T*             data() noexcept { return _data; }
		[[nodiscard]] const T*       data() const noexcept { return _data; }
		[[nodiscard]] size_type      size() const noexcept { return _size; }
		[[nodiscard]] size_type      capacity() const noexcept { return static_cast<size_type>(static_cast<std::uint32_t>(_capacityAndFlags) & kCapacityMask); }
		[[nodiscard]] bool           empty() const noexcept { return _size == 0; }
		[[nodiscard]] iterator       begin() noexcept { return _data; }
		[[nodiscard]] const_iterator begin() const noexcept { return _data; }
		[[nodiscard]] const_iterator cbegin() const noexcept { return _data; }
		[[nodiscard]] iterator       end() noexcept { return _data + _size; }
		[[nodiscard]] const_iterator end() const noexcept { return _data + _size; }
		[[nodiscard]] const_iterator cend() const noexcept { return _data + _size; }

		[[nodiscard]] reference operator[](size_type a_pos) noexcept
		{
			assert(a_pos >= 0 && a_pos < _size);
			return _data[a_pos];
		}

		[[nodiscard]] const_reference operator[](size_type a_pos) const noexcept
		{
			assert(a_pos >= 0 && a_pos < _size);
			return _data[a_pos];
		}

		[[nodiscard]] reference       front() noexcept { return operator[](0); }
		[[nodiscard]] const_reference front() const noexcept { return operator[](0); }
		[[nodiscard]] reference       back() noexcept { return operator[](_size - 1); }
		[[nodiscard]] const_reference back() const noexcept { return operator[](_size - 1); }

		/**
		 * Makes room for a_count elements, as the engine's hkArrayUtil does: from the container heap, with the elements
		 * copied byte by byte. The calling thread needs a hkMemoryRouter, which the game's threads have.
		 */
		void reserve(size_type a_count) { reserve(*hkContainerHeapAllocator::GetSingleton(), a_count); }

		/**
		 * The same from a_allocator, which has to be the one the array's memory is from. hkArray uses its own.
		 */
		void reserve(hkMemoryAllocator& a_allocator, size_type a_count)
		{
			if (a_count <= capacity()) {
				return;
			}
			std::int32_t bytes = a_count * static_cast<std::int32_t>(sizeof(T));
			void*        memory = nullptr;
			if ((static_cast<std::uint32_t>(_capacityAndFlags) & kDontDeallocateFlag) != 0) {
				memory = a_allocator.BufAlloc(bytes);
				if (memory && _size > 0) {
					std::memcpy(memory, static_cast<const void*>(_data), static_cast<std::size_t>(_size) * sizeof(T));
				}
			} else {
				memory = a_allocator.BufRealloc(_data, capacity() * static_cast<std::int32_t>(sizeof(T)), bytes);
			}
			assert(memory);
			_data = static_cast<T*>(memory);
			_capacityAndFlags = bytes / static_cast<std::int32_t>(sizeof(T));
		}

		void push_back(const T& a_value) { push_back(*hkContainerHeapAllocator::GetSingleton(), a_value); }

		void push_back(hkMemoryAllocator& a_allocator, const T& a_value)
		{
			const T value(a_value);  // a_value may be an element of this array
			if (_size == capacity()) {
				reserve(a_allocator, _size > 0 ? _size * 2 : 1);
			}
			std::construct_at(_data + _size, value);
			++_size;
		}

		/**
		 * Makes the array a_count elements long: new ones are copies of a_value, the ones past the new end are destroyed. The
		 * memory is never made smaller.
		 */
		void resize(size_type a_count, const T& a_value = T{}) { resize(*hkContainerHeapAllocator::GetSingleton(), a_count, a_value); }

		void resize(hkMemoryAllocator& a_allocator, size_type a_count, const T& a_value = T{})
		{
			const T value(a_value);
			if (a_count > capacity()) {
				reserve(a_allocator, std::max(a_count, capacity() * 2));
			}
			for (; _size < a_count; ++_size) {
				std::construct_at(_data + _size, value);
			}
			while (_size > a_count) {
				pop_back();
			}
		}

		void pop_back()
		{
			assert(_size > 0);
			--_size;
			std::destroy_at(_data + _size);
		}

		/**
		 * Empties the array and keeps its memory.
		 */
		void clear()
		{
			while (_size > 0) {
				pop_back();
			}
		}

		/**
		 * Empties the array and gives its memory back to the container heap, if it is from there. The elements aren't
		 * destroyed: call clear first when they own something.
		 */
		void clear_and_deallocate() { clear_and_deallocate(*hkContainerHeapAllocator::GetSingleton()); }

		void clear_and_deallocate(hkMemoryAllocator& a_allocator)
		{
			if ((static_cast<std::uint32_t>(_capacityAndFlags) & kDontDeallocateFlag) == 0 && _data) {
				a_allocator.BufFree(_data, capacity() * static_cast<std::int32_t>(sizeof(T)));
			}
			_data = nullptr;
			_size = 0;
			_capacityAndFlags = static_cast<size_type>(kDontDeallocateFlag);
		}

		// members
		pointer   _data{ nullptr };                                                  // 00
		size_type _size{ 0 };                                                        // 08
		size_type _capacityAndFlags{ static_cast<size_type>(kDontDeallocateFlag) };  // 0C
	};

	/**
	 * An array that grows from the memory of Allocator: hkContainerHeapAllocator, hkContainerTempAllocator or
	 * hkContainerDebugAllocator.
	 */
	template <class T, class Allocator = hkContainerHeapAllocator>
	class hkArray :
		public hkArrayBase<T>  // 00
	{
	public:
		using size_type = typename hkArrayBase<T>::size_type;

		void reserve(size_type a_count) { hkArrayBase<T>::reserve(*Allocator::GetSingleton(), a_count); }
		void push_back(const T& a_value) { hkArrayBase<T>::push_back(*Allocator::GetSingleton(), a_value); }
		void resize(size_type a_count, const T& a_value = T{}) { hkArrayBase<T>::resize(*Allocator::GetSingleton(), a_count, a_value); }
		void clear_and_deallocate() { hkArrayBase<T>::clear_and_deallocate(*Allocator::GetSingleton()); }
	};

	template <class T, std::uint32_t N, class Allocator = hkContainerHeapAllocator>
	class hkInplaceArray :
		public hkArray<T, Allocator>  // 00
	{
	public:
		using value_type = T;

	private:
		value_type _buffer[N];  // 10
	};

	template <class T, std::uint32_t N, class Allocator = hkContainerHeapAllocator>
	class hkInplaceArrayAligned16 :
		public hkArray<T, Allocator>  // 00
	{
	public:
		using value_type = T;

	private:
		std::int32_t _padding;                                    // 10
		alignas(0x10) std::byte _buffer[N * sizeof(value_type)];  // 20
	};
	static_assert(sizeof(hkInplaceArrayAligned16<void*, 24>) == 0xE0);
}
