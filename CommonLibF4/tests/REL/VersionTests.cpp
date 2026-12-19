#include <catch2/catch_test_macros.hpp>

#include "REL/Version.h"

using namespace std::literals;

TEST_CASE("Version: reads a version's text", "[REL][Version]")
{
	CHECK(REL::Version("1.10.163.0"sv) == REL::Version{ 1, 10, 163, 0 });
	CHECK(REL::Version("1.11"sv) == REL::Version{ 1, 11, 0, 0 });
	CHECK_THROWS_AS(REL::Version("1.2.3.4.5"sv), std::invalid_argument);
	CHECK_THROWS_AS(REL::Version("1.2b"sv), std::invalid_argument);
}

TEST_CASE("Version: writes itself with the separator asked for", "[REL][Version]")
{
	constexpr REL::Version version{ 1, 2, 72, 0 };
	CHECK(version.string() == "1.2.72.0");
	CHECK(version.string("-"sv) == "1-2-72-0");
	CHECK(version.wstring() == L"1.2.72.0");
}

TEST_CASE("Version: orders by the first part that differs", "[REL][Version]")
{
	CHECK(REL::Version{ 1, 2, 72 } < REL::Version{ 1, 10, 163 });
	CHECK(REL::Version{ 1, 10, 984 } < REL::Version{ 1, 11, 137 });
	CHECK(REL::Version{ 1, 11, 240 } > REL::Version{ 1, 11, 159, 5 });
}

TEST_CASE("Version: packs into F4SE's form and back", "[REL][Version]")
{
	constexpr REL::Version version{ 1, 11, 240, 3 };
	CHECK(version.pack() == 0x010B0F03);
	CHECK(REL::Version::unpack(version.pack()) == version);
}
