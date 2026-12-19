#include <catch2/catch_test_macros.hpp>

#include "RE/Fallout.h"

TEST_CASE("BGSInventoryItem: a stack past the last one is null", "[RE][Inventory]")
{
	const RE::BGSInventoryItem item{};
	CHECK(item.GetStackByID(0) == nullptr);
	CHECK(item.GetStackByID(3) == nullptr);
}

TEST_CASE("BGSObjectInstanceExtra: an item without object mods has none to list", "[RE][Inventory]")
{
	// the object's bytes alone: its constructor and destructor are the game's
	alignas(RE::BGSObjectInstanceExtra) std::array<std::byte, sizeof(RE::BGSObjectInstanceExtra)> bytes{};
	CHECK(reinterpret_cast<const RE::BGSObjectInstanceExtra*>(bytes.data())->GetIndexData().empty());
}
