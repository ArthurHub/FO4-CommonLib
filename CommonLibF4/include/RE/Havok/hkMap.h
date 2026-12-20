#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	template <class Key>
	struct hkMapOperations
	{};

	template <class Key, class Value, class Operations = hkMapOperations<Key>>
	class hkMapBase
	{
	public:
		struct Pair
		{
			Key   key;
			Value value;
		};

		// members
		Pair*        elem;      // 00
		std::int32_t numElems;  // 08 - the top bits are flags
		std::int32_t hashMod;   // 0C - the capacity minus 1
	};
	static_assert(sizeof(hkMapBase<std::uint64_t, std::uint64_t>) == 0x10);

	template <class Key, class Value, class Operations = hkMapOperations<Key>, class Allocator = hkContainerHeapAllocator>
	class hkMap :
		public hkMapBase<Key, Value, Operations>  // 00
	{};
	static_assert(sizeof(hkMap<std::uint64_t, std::uint64_t>) == 0x10);

	template <class Key, class Value, class Allocator = hkContainerHeapAllocator>
	class hkPointerMap
	{
	public:
		// members
		hkMap<std::uint64_t, std::uint64_t, hkMapOperations<std::uint64_t>, Allocator> map;  // 00
	};
	static_assert(sizeof(hkPointerMap<void*, void*>) == 0x10);

	template <class Key>
	struct hkMultiMapOperations
	{};

	/**
	 * A map that holds several values under one key.
	 */
	template <class Key, class Value = Key, class Operations = hkMultiMapOperations<Key>, class Allocator = hkContainerHeapAllocator>
	class hkMultiMap
	{
	public:
		struct Pair
		{
			Key   key;
			Value value;
		};

		// members
		Pair*        elem;      // 00
		std::int32_t numElems;  // 08 - the top bits are flags
		std::int32_t hashMod;   // 0C - the capacity minus 1
	};
	static_assert(sizeof(hkMultiMap<std::uint32_t>) == 0x10);

	/**
	 * Havok's map from the keys of a compound's parts to 16-bit values, in two arrays.
	 */
	template <class T>
	class hknpSparseCompactMap
	{
	public:
		// members
		std::uint32_t secondaryKeyMask;       // 00
		std::uint32_t secondaryKeyBits;       // 04
		hkArray<T>    primaryKeyToIndex;      // 08
		hkArray<T>    valueAndSecondaryKeys;  // 18
	};
	static_assert(sizeof(hknpSparseCompactMap<std::uint16_t>) == 0x28);
}
