#include <catch2/catch_test_macros.hpp>

#include "REL/ID.h"

#include <Windows.h>

TEST_CASE("NO_GAME: an address resolves into memory that cannot be used", "[REL][Module]")
{
	const auto base = REL::Module::get().base();
	REQUIRE(base != 0);
	CHECK(REL::ID(1).address() == base);

	MEMORY_BASIC_INFORMATION info{};
	REQUIRE(VirtualQuery(reinterpret_cast<const void*>(base), &info, sizeof(info)) == sizeof(info));
	CHECK(info.State == MEM_RESERVE);
}
