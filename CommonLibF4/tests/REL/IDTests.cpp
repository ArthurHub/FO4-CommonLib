#include <catch2/catch_test_macros.hpp>

#include "REL/ID.h"
#include "Runtimes.h"

namespace
{
	using Tests::forGame;
}

TEST_CASE("RelocationID: each game takes its own ID", "[REL][ID]")
{
	CHECK(REL::RelocationID(1, 2, 3, 4).id() == forGame<std::uint64_t>(1, 2, 4, 3));
	CHECK(static_cast<REL::ID>(REL::RelocationID(1, 2, 3, 4)).id() == forGame<std::uint64_t>(1, 2, 4, 3));
}

TEST_CASE("RelocationID: an ID left out is 1.10.163's on VR and 1.10.984's on 1.11.x", "[REL][ID]")
{
	CHECK(REL::RelocationID(1, 2).id() == forGame<std::uint64_t>(1, 2, 2, 1));
	CHECK(REL::RelocationID(1, 2, 3).id() == forGame<std::uint64_t>(1, 2, 2, 3));
}

TEST_CASE("RelocationID: a game without an ID has offset and address 0", "[REL][ID]")
{
	constexpr REL::RelocationID oldOnly{ 1, 0 };
	CHECK(oldOnly.id() == forGame<std::uint64_t>(1, 0, 0, 1));

	constexpr REL::RelocationID none{ 0, 0 };
	CHECK(none.offset() == 0);
	CHECK(none.address() == 0);
}

TEST_CASE("VariantID: a flat game takes its ID, VR its offset", "[REL][ID]")
{
	constexpr REL::VariantID all{ 1, 2, 0x3000, 4 };
	CHECK(all.id() == forGame<std::uint64_t>(1, 2, 4, 0));
	CHECK(all.offset() == forGame<std::size_t>(0, 0, 0, 0x3000));  // with no game every ID is at offset 0
	CHECK(all.address() == (REL::Module::IsVR() ? REL::Module::get().base() + 0x3000 : 0));

	CHECK(REL::VariantID(1, 2, 0x3000).id() == forGame<std::uint64_t>(1, 2, 2, 0));
}

TEST_CASE("VariantID: what only VR has is at address 0 on flat", "[REL][ID]")
{
	constexpr REL::VariantID vrOnly{ 0, 0, 0x3000 };
	CHECK(vrOnly.id() == 0);
	CHECK((vrOnly.address() != 0) == REL::Module::IsVR());
}

TEST_CASE("VariantID: vr_only and flat_only leave the other games without an address", "[REL][VariantID]")
{
	constexpr REL::VariantID everywhere{ 1, 2, 0x30, 4 };
	const auto               onVR = REL::Module::get().base() + 0x30;
	CHECK(everywhere.vr_only().id() == 0);
	CHECK(everywhere.flat_only().id() == forGame<std::uint64_t>(1, 2, 4, 0));
	CHECK(everywhere.vr_only().address() == (REL::Module::IsVR() ? onVR : 0));
	if (REL::Module::IsVR()) {
		CHECK(everywhere.flat_only().address() == 0);
	}
	CHECK(REL::VariantID(REL::RelocationID(1, 2, 3, 4)).id() == forGame<std::uint64_t>(1, 2, 4, 0));
	CHECK((!REL::Module::IsVR() || REL::VariantID(REL::RelocationID(1, 2, 3, 4)).address() == 0));
}
