#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	/**
	 * How hkFreeListArray links its free elements: the first four bytes of one hold the index of the next.
	 */
	template <class T>
	struct hkDefaultFreeListArrayOperations
	{
		static_assert(sizeof(T) >= sizeof(std::uint32_t));

		static void SetEmpty(T& a_element, std::uint32_t a_next) { std::memcpy(std::addressof(a_element), &a_next, sizeof(a_next)); }

		[[nodiscard]] static std::uint32_t GetNext(const T& a_element)
		{
			std::uint32_t next;
			std::memcpy(&next, std::addressof(a_element), sizeof(next));
			return next;
		}
	};

	template <class T>
	struct hkFreeListArrayElement
	{
		T pod;  // 00
	};

	/**
	 * An array whose elements keep their index while others are freed: the material and the motion properties libraries
	 * keep theirs in one.
	 */
	template <class T, class Index, std::int32_t Growth, class Operations = hkDefaultFreeListArrayOperations<T>>
	class hkFreeListArray
	{
	public:
		// members
		hkArray<hkFreeListArrayElement<T>> elements;   // 00
		std::int32_t                       firstFree;  // 10
	};
	static_assert(sizeof(hkFreeListArray<std::uint32_t, std::uint32_t, 0>) == 0x18);
}
