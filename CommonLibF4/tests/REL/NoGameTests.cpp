#include <catch2/catch_test_macros.hpp>

#include "REL/ID.h"
#include "Runtimes.h"

#include <Windows.h>

using namespace std::literals;

TEST_CASE("NO_GAME: an address resolves into memory that cannot be used", "[REL][Module]")
{
	const auto base = REL::Module::get().base();
	REQUIRE(base != 0);
	CHECK(REL::ID(1).address() == base);

	MEMORY_BASIC_INFORMATION info{};
	REQUIRE(VirtualQuery(reinterpret_cast<const void*>(base), &info, sizeof(info)) == sizeof(info));
	CHECK(info.State == MEM_RESERVE);
}

TEST_CASE("NO_GAME: the process is the game its environment names", "[REL][Module]")
{
	using Runtime = REL::Module::Runtime;

	char       name[32]{};
	const auto length = GetEnvironmentVariableA("COMMONLIB_NO_GAME_VERSION", name, sizeof(name));
	if (length) {
		CHECK(REL::Module::get().version() == REL::Version(std::string_view(name, length)));
	} else {
		// started by hand: the game the types' layouts are declared for
#if defined(ENABLE_FALLOUT_VR)
		CHECK(REL::Module::get().version() == REL::Version{ 1, 2, 72 });
#elif defined(ENABLE_FALLOUT_F4)
		CHECK(REL::Module::get().version() == REL::Version{ 1, 10, 163 });
#endif
	}

	CHECK(REL::Module::GetRuntime() == Tests::forGame(Runtime::F4, Runtime::NG, Runtime::AE, Runtime::VR));
	CHECK(REL::Module::IsF4() == Tests::forGame(true, false, false, false));
	CHECK(REL::Module::IsNG() == Tests::forGame(false, true, true, false));  // 1.11.x is a Next Generation runtime too
	CHECK(REL::Module::IsAE() == Tests::forGame(false, false, true, false));
	CHECK(REL::Module::IsVR() == Tests::forGame(false, false, false, true));
	CHECK((REL::Module::get().filename() == L"Fallout4VR.exe"sv) == REL::Module::IsVR());
}
