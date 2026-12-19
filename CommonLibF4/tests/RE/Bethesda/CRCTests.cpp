#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/CRC.h"

using namespace std::literals;

// The expected values are CRC-32's (polynomial EDB88320) started at 0 and not inverted, worked out apart from the library.

TEST_CASE("BSCRC32: hashes a string's characters", "[RE][BSCRC32]")
{
	CHECK(RE::BSCRC32<std::string_view>()("123456789"sv) == 0x2DFD2D88);
	CHECK(RE::BSCRC32<std::string_view>()("a"sv) == 0x3AB551CE);
	CHECK(RE::BSCRC32<std::string_view>()(""sv) == 0);
}

TEST_CASE("BSCRC32: hashes every byte of a wide string", "[RE][BSCRC32]")
{
	CHECK(RE::BSCRC32<std::wstring_view>()(L"ab"sv) == 0xD4519943);
}

TEST_CASE("BSCRC32: hashes a number's bytes as it does a string's", "[RE][BSCRC32]")
{
	CHECK(RE::BSCRC32<std::uint16_t>()(0x6261) == RE::BSCRC32<std::string_view>()("ab"sv));
}
