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
