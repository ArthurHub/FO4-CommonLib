#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/BSTArray.h"

namespace
{
	/**
	 * Gives an array its memory from the process's heap, as the game's isn't there.
	 */
	class TestAllocator :
		public RE::BSTArrayHeapAllocator
	{
	public:
		[[nodiscard]] void* allocate(std::uint32_t a_bytes) { return ::operator new(a_bytes); }
		void                deallocate(void* a_ptr) { ::operator delete(a_ptr); }
	};
}

TEST_CASE("BSTArray: an empty const array has nothing to go through in either direction", "[RE][BSTArray]")
{
	const RE::BSTArray<int> array;
	CHECK(array.begin() == array.end());
	CHECK(array.rbegin() == array.rend());
	CHECK(array.crbegin() == array.crend());
}

TEST_CASE("BSTArray: a const array's reverse iterators go from the last element to the first", "[RE][BSTArray]")
{
	const RE::BSTArray<int, TestAllocator> array{ 1, 2, 3 };
	CHECK(std::vector<int>(array.rbegin(), array.rend()) == std::vector{ 3, 2, 1 });
	CHECK(std::vector<int>(array.crbegin(), array.crend()) == std::vector{ 3, 2, 1 });
}

TEST_CASE("BSTSmallArray: a new one keeps its elements inline, as the engine's constructor leaves it", "[RE][BSTArray]")
{
	// the engine grows an array it is given without touching the flag (bit 31 of the first dword), then reads the
	// elements inline when the flag is set and through the heap pointer when it is clear
	const RE::BSTSmallArray<std::uint64_t, 2> array;
	std::uint32_t                             first = 0;
	std::memcpy(&first, &array, sizeof(first));
	CHECK((first & 0x80000000) != 0);
	CHECK((first & 0x7FFFFFFF) == 0);
	CHECK(array.empty());
}
