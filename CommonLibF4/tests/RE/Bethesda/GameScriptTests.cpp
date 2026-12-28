#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/GameScript.h"
#include "Runtimes.h"

// Read off the exes: the constructor (35833, 2251292).
TEST_CASE("GameVM: GetMember gives the running game's offsets", "[RE][GameVM]")
{
	using RE::GameVM;
	using Tests::forGame;
	using Tests::offsetOf;

	CHECK(offsetOf<GameVM>(&GameVM::impl) == 0xB0);
	CHECK(offsetOf<GameVM>(&GameVM::profiler) == 0x4F0);
	CHECK(offsetOf<GameVM>(&GameVM::savePatcher) == forGame(0x5F0, 0x5F0, 0x600, 0x5F0));
	CHECK(offsetOf<GameVM>(&GameVM::frozen) == forGame(0x600, 0x600, 0x610, 0x600));
	CHECK(offsetOf<GameVM>(&GameVM::currentTime) == forGame(0x60C, 0x60C, 0x61C, 0x60C));
	CHECK(offsetOf<GameVM>(&GameVM::renderSafeFunctorQueue1) == forGame(0x2638, 0x2638, 0x2648, 0x2638));
	CHECK(offsetOf<GameVM>(&GameVM::overflowFlags) == forGame(0x87A0, 0x87A0, 0x87B0, 0x87A0));
}
