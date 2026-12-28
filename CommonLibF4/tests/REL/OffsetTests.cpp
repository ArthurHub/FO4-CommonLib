#include <catch2/catch_test_macros.hpp>

#include "REL/Offset.h"
#include "Runtimes.h"

#include <array>

using namespace std::literals;

namespace
{
	using Tests::forGame;

	// another byte count and other bytes on each runtime, as the patch sites have; VR's in lower case
	constexpr REL::VariantBytes BYTES{ "74 72", "0F 84 B7 00 00 00", "48 8b 0d", "0F 84 B8 00 00" };
}

TEST_CASE("VariantOffset: each game takes its own offset", "[REL][VariantOffset]")
{
	constexpr REL::VariantOffset offset{ 0x10, 0x20, 0x30, 0x40 };
	CHECK(offset.offset() == forGame<std::size_t>(0x10, 0x20, 0x40, 0x30));
	CHECK(offset.address() == REL::Module::get().base() + offset.offset());
	CHECK(static_cast<REL::Offset>(offset).offset() == offset.offset());

	// without the fourth, 1.11.x has 1.10.984's
	CHECK(REL::VariantOffset(0x10, 0x20, 0x30).offset() == forGame<std::size_t>(0x10, 0x20, 0x20, 0x30));
}

TEST_CASE("VariantOffset: an offset of 0 is no address", "[REL][VariantOffset]")
{
	CHECK(REL::VariantOffset(0, 0, 0x30).address() == (REL::Module::IsVR() ? REL::Module::get().base() + 0x30 : 0));
}

TEST_CASE("VariantBytes: the running game's bytes from their hex text", "[REL][VariantBytes]")
{
	CHECK(BYTES.text() == forGame("74 72"sv, "0F 84 B7 00 00 00"sv, "0F 84 B8 00 00"sv, "48 8b 0d"sv));
	REQUIRE(BYTES.size() == forGame<std::size_t>(2, 6, 5, 3));
	CHECK(BYTES[0] == forGame(0x74, 0x0F, 0x0F, 0x48));
	CHECK(BYTES[1] == forGame(0x72, 0x84, 0x84, 0x8B));

	// without the fourth, 1.11.x has 1.10.984's
	CHECK(REL::VariantBytes("74 72", "EB", "90").text() == forGame("74 72"sv, "EB"sv, "EB"sv, "90"sv));

	constexpr REL::VariantBytes none{ "", "", "" };
	CHECK(none.text().empty());
	CHECK(none.size() == 0);
}

TEST_CASE("VariantBytes: a range of the running game's bytes, which converts to a span of them", "[REL][VariantBytes]")
{
	const std::span<const std::uint8_t> bytes = BYTES;
	CHECK(bytes.data() == BYTES.data());
	CHECK(bytes.size() == BYTES.size());
	CHECK(bytes[1] == BYTES[1]);
	CHECK(REL::VariantBytes("", "", "").empty());
	CHECK(std::span<const std::uint8_t>(REL::VariantBytes{}).empty());

	// the same bytes on every game
	constexpr std::array<std::uint8_t, 3> code{ 0x48, 0x8B, 0xC4 };
	constexpr REL::VariantBytes           same{ std::span<const std::uint8_t>(code) };
	CHECK(std::ranges::equal(same, code));
	CHECK(same.text().empty());
}

TEST_CASE("VariantBytes: Matches compares the bytes at an address", "[REL][VariantBytes]")
{
	using Code = std::array<std::uint8_t, 7>;

	auto code = forGame(
		Code{ 0x74, 0x72, 0xCC },
		Code{ 0x0F, 0x84, 0xB7, 0x00, 0x00, 0x00, 0xCC },
		Code{ 0x0F, 0x84, 0xB8, 0x00, 0x00, 0xCC },
		Code{ 0x48, 0x8B, 0x0D, 0xCC });
	const auto address = reinterpret_cast<std::uintptr_t>(code.data());
	CHECK(BYTES.Matches(address));
	code[BYTES.size() - 1] ^= 0x01;
	CHECK_FALSE(BYTES.Matches(address));

	CHECK_FALSE(BYTES.Matches(0));
	CHECK_FALSE(REL::VariantBytes{}.Matches(address));
}
