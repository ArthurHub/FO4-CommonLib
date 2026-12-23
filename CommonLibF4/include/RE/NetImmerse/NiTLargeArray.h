#pragma once

#include "RE/NetImmerse/NiTCollection.h"

namespace RE
{
	template <class T, class Allocator>
	class NiTLargeArray
	{
	public:
		using value_type = T;
		using allocator_type = Allocator;
		using size_type = std::uint32_t;
		using pointer = value_type*;

		virtual ~NiTLargeArray();

		/**
		 * The element in slot a_pos; a slot below capacity() that holds nothing reads as a default value (null).
		 */
		[[nodiscard]] value_type& operator[](size_type a_pos) noexcept
		{
			assert(a_pos < _capacity);
			return _data[a_pos];
		}

		[[nodiscard]] const value_type& operator[](size_type a_pos) const noexcept
		{
			assert(a_pos < _capacity);
			return _data[a_pos];
		}

		[[nodiscard]] pointer           data() noexcept { return _data; }
		[[nodiscard]] const value_type* data() const noexcept { return _data; }

		/**
		 * The slots in use: the next Add writes slot used_size() (NiStream::InsertObject, OG 233983). Iterate to it,
		 * not to size(), since a slot below it may be empty.
		 */
		[[nodiscard]] size_type used_size() const noexcept { return _freeIdx; }

		/**
		 * The elements that aren't empty (Add counts a non-null one, a null written over one uncounts it).
		 */
		[[nodiscard]] size_type size() const noexcept { return _size; }

		[[nodiscard]] bool      empty() const noexcept { return size() == 0; }
		[[nodiscard]] size_type capacity() const noexcept { return _capacity; }

	private:
		pointer   _data;      // 08
		size_type _capacity;  // 10
		size_type _freeIdx;   // 14
		size_type _size;      // 18
		size_type _growBy;    // 1C
	};

	template <class T>
	using NiTLargeObjectArray = NiTLargeArray<T, NiTNewInterface<T>>;

	template <class T>
	using NiTLargePrimitiveArray = NiTLargeArray<T, NiTMallocInterface<T>>;
}
