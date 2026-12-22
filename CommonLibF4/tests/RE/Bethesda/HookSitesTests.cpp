#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/HookSites.h"

namespace
{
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
#ifdef ENABLE_FALLOUT_VR
	// with no game the test process runs as VR
	CHECK(VR_SITE.address() == REL::Module::get().base() + 0x1010);
	CHECK(VR_SITE.size() == 2);
#else
	CHECK(VR_SITE.address() == 0);
	CHECK(VR_SITE.size() == 0);
	CHECK_FALSE(VR_SITE.Verify());
#endif
}

TEST_CASE("PatchSite: a runtime without the site has address 0 and fails Verify without reading", "[RE][HookSites]")
{
	CHECK(NO_SITE.address() == 0);
	CHECK(NO_SITE.size() == 0);
	CHECK_FALSE(NO_SITE.Verify());
}
