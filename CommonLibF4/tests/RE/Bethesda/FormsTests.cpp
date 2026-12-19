#include <catch2/catch_test_macros.hpp>

#include "RE/Fallout.h"

// Values the compiler works out: a wrong one doesn't build.

static_assert(RE::CHANGE_TYPES::kLocationSpecRefs == 0x10000000);

// an actor's slots, as the Creation Kit numbers them from 30
static_assert(std::to_underlying(RE::BIPED_OBJECT::kHairTop) + 30 == 30);
static_assert(std::to_underlying(RE::BIPED_OBJECT::kBody) + 30 == 33);
static_assert(std::to_underlying(RE::BIPED_OBJECT::kAboveTorso) + 30 == 41);
static_assert(std::to_underlying(RE::BIPED_OBJECT::kHeadband) + 30 == 46);
static_assert(std::to_underlying(RE::BIPED_OBJECT::kRing) + 30 == 51);
static_assert(std::to_underlying(RE::BIPED_OBJECT::kPipboy) + 30 == 60);
static_assert(std::to_underlying(RE::BIPED_OBJECT::kFX) + 1 == std::to_underlying(RE::BIPED_OBJECT::kEditorCount));
static_assert(std::to_underlying(RE::BIPED_OBJECT::kTotal) == 44);

TEST_CASE("LEVELED_OBJECT: a chance of none over 127 stays positive", "[RE][Forms]")
{
	RE::LEVELED_OBJECT entry{};
	entry.chanceNone = 200;
	CHECK(entry.chanceNone > 100);
}
