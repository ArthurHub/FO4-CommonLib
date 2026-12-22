#include <catch2/catch_test_macros.hpp>

#include "REL/Offset.h"

#include <array>

namespace
{
	// another byte count and other bytes on each runtime, as the patch sites have; VR's in lower case
	constexpr REL::VariantBytes BYTES{ "74 72", "0F 84 B7 00 00 00", "48 8b 0d", "0F 84 B8 00 00 00" };
}

TEST_CASE("VariantBytes: the running game's bytes from their hex text", "[REL][VariantBytes]")
{
#ifdef ENABLE_FALLOUT_VR
	// with no game the test process runs as VR
	CHECK(BYTES.text() == "48 8b 0d");
	REQUIRE(BYTES.size() == 3);
	CHECK(BYTES[0] == 0x48);
	CHECK(BYTES[1] == 0x8B);
	CHECK(BYTES[2] == 0x0D);
#else
	// with no game the test process runs as VR, which a flat build keeps no bytes for
	CHECK(BYTES.text().empty());
	CHECK(BYTES.size() == 0);
#endif
	constexpr REL::VariantBytes none{ "", "", "" };
	CHECK(none.text().empty());
	CHECK(none.size() == 0);
}

TEST_CASE("VariantBytes: Matches compares the bytes at an address", "[REL][VariantBytes]")
{
	std::array<std::uint8_t, 4> code{ 0x48, 0x8B, 0x0D, 0xCC };
	const auto                  address = reinterpret_cast<std::uintptr_t>(code.data());
#ifdef ENABLE_FALLOUT_VR
	CHECK(BYTES.Matches(address));
	code[2] = 0x05;
	CHECK_FALSE(BYTES.Matches(address));
#else
	CHECK_FALSE(BYTES.Matches(address));
#endif
	CHECK_FALSE(BYTES.Matches(0));
	CHECK_FALSE(REL::VariantBytes{}.Matches(address));
}
