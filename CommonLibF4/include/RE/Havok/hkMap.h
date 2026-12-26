#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	/**
	 * How the maps of pointers, handles and small integers hash a key: the low 4 bits, which an aligned pointer has clear,
	 * don't count. A key with all bits set is an empty slot, so it can't be one of the map's.
	 */
	template <class Key>
	struct hkMapOperations
	{
	public:
		[[nodiscard]] static std::uint32_t Hash(const Key& a_key) noexcept { return static_cast<std::uint32_t>(ToBits(a_key) >> 4) * 0x9E3779B1; }
		[[nodiscard]] static bool          IsEmpty(const Key& a_key) noexcept { return ToBits(a_key) == static_cast<Bits>(~static_cast<Bits>(0)); }
		[[nodiscard]] static bool          Equal(const Key& a_left, const Key& a_right) noexcept { return ToBits(a_left) == ToBits(a_right); }

	private:
		static_assert(sizeof(Key) == 2 || sizeof(Key) == 4 || sizeof(Key) == 8);
		using Bits = std::conditional_t<sizeof(Key) == 2, std::uint16_t, std::conditional_t<sizeof(Key) == 4, std::uint32_t, std::uint64_t>>;

		[[nodiscard]] static Bits ToBits(const Key& a_key) noexcept { return std::bit_cast<Bits>(a_key); }
	};

	template <class Key, class Value, class Operations = hkMapOperations<Key>>
	class hkMapBase
	{
	public:
		struct Pair
		{
			Key   key;
			Value value;
		};

		[[nodiscard]] std::int32_t size() const noexcept { return static_cast<std::int32_t>(static_cast<std::uint32_t>(numElems) & 0x7FFFFFFF); }

		/**
		 * The value under a_key, or null. The pointer holds until the map changes. The map must not change meanwhile.
		 */
		[[nodiscard]] Value* Find(const Key& a_key) const noexcept
		{
			if (!elem || hashMod < 0) {
				return nullptr;
			}
			const auto mask = static_cast<std::uint32_t>(hashMod);
			for (std::uint32_t i = Operations::Hash(a_key) & mask; !Operations::IsEmpty(elem[i].key); i = (i + 1) & mask) {
				if (Operations::Equal(elem[i].key, a_key)) {
					return std::addressof(elem[i].value);
				}
			}
			return nullptr;
		}

		/**
		 * Calls a_visit(key, value) for each pair, in the table's order. a_visit must not change the map.
		 */
		template <class F>
		void ForEach(F&& a_visit) const
		{
			for (std::int32_t i = 0; elem && i <= hashMod; ++i) {
				if (!Operations::IsEmpty(elem[i].key)) {
					a_visit(elem[i].key, elem[i].value);
				}
			}
		}

		// members
		Pair*        elem;      // 00
		std::int32_t numElems;  // 08 - the top bit: the table isn't the map's to free
		std::int32_t hashMod;   // 0C - the capacity, a power of two, minus 1
	};
	static_assert(sizeof(hkMapBase<std::uint64_t, std::uint64_t>) == 0x10);

	template <class Key, class Value, class Operations = hkMapOperations<Key>, class Allocator = hkContainerHeapAllocator>
	class hkMap :
		public hkMapBase<Key, Value, Operations>  // 00
	{};
	static_assert(sizeof(hkMap<std::uint64_t, std::uint64_t>) == 0x10);

	/**
	 * A map of pointers or numbers, each kept as 8 bytes.
	 */
	template <class Key, class Value, class Allocator = hkContainerHeapAllocator>
	class hkPointerMap
	{
	public:
		[[nodiscard]] std::int32_t size() const noexcept { return map.size(); }

		/**
		 * The value under a_key, or a_default when there is none.
		 */
		[[nodiscard]] Value GetWithDefault(const Key& a_key, const Value& a_default) const noexcept
		{
			const auto* found = map.Find(ToStored(a_key));
			return found ? FromStored<Value>(*found) : a_default;
		}

		[[nodiscard]] bool Contains(const Key& a_key) const noexcept { return map.Find(ToStored(a_key)) != nullptr; }

		/**
		 * Calls a_visit(key, value) for each pair, in the table's order. a_visit must not change the map.
		 */
		template <class F>
		void ForEach(F&& a_visit) const
		{
			map.ForEach([&](std::uint64_t a_key, std::uint64_t a_value) { a_visit(FromStored<Key>(a_key), FromStored<Value>(a_value)); });
		}

		// The 8 bytes the map keeps for a pointer or a number.
		template <class T>
		[[nodiscard]] static std::uint64_t ToStored(const T& a_value) noexcept
		{
			if constexpr (std::is_pointer_v<T>) {
				return reinterpret_cast<std::uint64_t>(a_value);
			} else {
				return static_cast<std::uint64_t>(a_value);
			}
		}

		template <class T>
		[[nodiscard]] static T FromStored(std::uint64_t a_stored) noexcept
		{
			if constexpr (std::is_pointer_v<T>) {
				return reinterpret_cast<T>(a_stored);
			} else {
				return static_cast<T>(a_stored);
			}
		}

		// members
		hkMap<std::uint64_t, std::uint64_t, hkMapOperations<std::uint64_t>, Allocator> map;  // 00
	};
	static_assert(sizeof(hkPointerMap<void*, void*>) == 0x10);

	struct hkStringMapOperations
	{};

	/**
	 * A map by name. Each slot keeps the name's hash; a slot without a name has a hash of all bits set. The names are the
	 * owner's: the map keeps their addresses only.
	 */
	template <class Value, class Allocator = hkContainerHeapAllocator>
	class hkStringMap
	{
	public:
		static_assert(sizeof(Value) <= sizeof(std::uint64_t));

		struct Elem
		{
		public:
			// members
			std::uint64_t hash;   // 00
			const char*   key;    // 08
			std::uint64_t value;  // 10
		};
		static_assert(sizeof(Elem) == 0x18);

		[[nodiscard]] std::int32_t size() const noexcept { return numElems; }

		/**
		 * The value under a_key (its case counts), or a_default when there is none.
		 */
		[[nodiscard]] Value GetWithDefault(const char* a_key, const Value& a_default) const noexcept
		{
			const auto hash = Hash(a_key);
			const auto mask = static_cast<std::uint32_t>(hashMod);
			for (auto i = static_cast<std::uint32_t>(hash) & mask; elem && elem[i].hash != kEmpty; i = (i + 1) & mask) {
				if (elem[i].hash == hash && std::strcmp(elem[i].key, a_key) == 0) {
					return hkPointerMap<const void*, Value>::template FromStored<Value>(elem[i].value);
				}
			}
			return a_default;
		}

		/**
		 * Calls a_visit(name, value) for each pair, in the table's order. a_visit must not change the map.
		 */
		template <class F>
		void ForEach(F&& a_visit) const
		{
			for (std::int32_t i = 0; elem && i <= hashMod; ++i) {
				if (elem[i].hash != kEmpty) {
					a_visit(elem[i].key, hkPointerMap<const void*, Value>::template FromStored<Value>(elem[i].value));
				}
			}
		}

		/**
		 * The hash of a name, as the engine makes it: 31 times the hash so far plus the next char, a signed one.
		 */
		[[nodiscard]] static std::uint64_t Hash(const char* a_key) noexcept
		{
			std::uint64_t hash = 0;
			for (; *a_key; ++a_key) {
				hash = hash * 31 + static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<signed char>(*a_key)));
			}
			return hash & (kEmpty >> 1);
		}

		static constexpr std::uint64_t kEmpty = ~0ull;

		// members
		Elem*                 elem;        // 00
		std::int32_t          numElems;    // 08
		std::int32_t          hashMod;     // 0C - the capacity, a power of two, minus 1
		hkStringMapOperations operations;  // 10
	};
	static_assert(sizeof(hkStringMap<void*>) == 0x18);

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
