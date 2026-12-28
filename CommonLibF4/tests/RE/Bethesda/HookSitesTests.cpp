#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/HookSites.h"
#include "Runtimes.h"

namespace
{
	using Tests::forGame;

	// a VR-only site, two bytes 0x10 into a function at 0x1000
	constexpr RE::HookSites::PatchSite VR_SITE{
		REL::VariantID(0, 0, 0x1000),
		REL::VariantOffset(0, 0, 0x10),
		REL::VariantBytes("", "", "74 72")
	};

	// a site no runtime has
	constexpr RE::HookSites::PatchSite NO_SITE{
		REL::VariantID(0, 0, 0),
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "")
	};
}

TEST_CASE("PatchSite: the address is the function's plus the offset, the size the expected bytes'", "[RE][HookSites]")
{
	if (REL::Module::IsVR()) {
		CHECK(VR_SITE.address() == REL::Module::get().base() + 0x1010);
		CHECK(VR_SITE.size() == 2);
	} else {
		CHECK(VR_SITE.address() == 0);
		CHECK(VR_SITE.size() == 0);
		CHECK_FALSE(VR_SITE.Verify());
	}
}

TEST_CASE("PatchSite: a runtime without the site has address 0 and fails Verify without reading", "[RE][HookSites]")
{
	CHECK(NO_SITE.address() == 0);
	CHECK(NO_SITE.size() == 0);
	CHECK_FALSE(NO_SITE.Verify());
}

// The next two are read off the four exes: the function, the instruction's offset into it and its bytes.
TEST_CASE("CallSite: MainRunMessageLoop is each game's own call", "[RE][HookSites]")
{
	const auto& site = RE::HookSites::MainRunMessageLoop;
	CHECK(site.function.id() == forGame<std::uint64_t>(1125396, 2718225, 4484191, 0));
	CHECK(site.offset.offset() == forGame<std::size_t>(0x1E, 0x4E, 0x2E, 0x1E));
	CHECK(site.target.id() == forGame<std::uint64_t>(847266, 2228915, 2228915, 0));
	if (REL::Module::IsVR()) {
		const auto base = REL::Module::get().base();
		CHECK(site.address() == base + 0xD8187E);
		CHECK(site.callee() == base + 0xD83AC0);
	}
}

TEST_CASE("PatchSite: ArchiveIndexFileArchive is each game's own store", "[RE][HookSites]")
{
	const auto& site = RE::HookSites::ArchiveIndexFileArchive;
	CHECK(site.function.id() == forGame<std::uint64_t>(960903, 2269367, 2269367, 0));
	CHECK(site.offset.offset() == forGame<std::size_t>(0x207, 0xF5, 0x14F, 0x207));
	CHECK(site.size() == forGame<std::size_t>(5, 5, 6, 5));  // 1.11.x stores 16 bits
	CHECK(site.expected[0] == forGame(0x40, 0x44, 0x66, 0x40));
}
