#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/BSTimer.h"
#include "Runtimes.h"

// Read off the exes: Update (462873, 2267969), Disable (262971, 2267973), Enable (1233803, 2267972) and
// SetGlobalTimeMultiplier (1419977, 2267970), which reads the last flag.
TEST_CASE("BSTimer: GetMember gives the running game's offsets", "[RE][BSTimer]")
{
	using RE::BSTimer;
	using Tests::forGame;
	using Tests::offsetOf;

	CHECK(offsetOf<BSTimer>(&BSTimer::highPrecisionInitTime) == 0x0);
	CHECK(offsetOf<BSTimer>(&BSTimer::delta) == 0x10);
	CHECK(offsetOf<BSTimer>(&BSTimer::realTimeDelta) == 0x14);
	CHECK(offsetOf<BSTimer>(&BSTimer::lastTime) == forGame(0x18, 0x18, 0x20, 0x18));
	CHECK(offsetOf<BSTimer>(&BSTimer::firstTime) == forGame(0x20, 0x20, 0x30, 0x20));
	CHECK(offsetOf<BSTimer>(&BSTimer::disabledLastTime) == forGame(0x28, 0x28, 0x38, 0x28));
	CHECK(offsetOf<BSTimer>(&BSTimer::disabledFirstTime) == forGame(0x30, 0x30, 0x40, 0x30));
	CHECK(offsetOf<BSTimer>(&BSTimer::disableCounter) == forGame(0x38, 0x38, 0x48, 0x38));
	CHECK(offsetOf<BSTimer>(&BSTimer::useGlobalTimeMultiplierTarget) == forGame(0x3C, 0x3C, 0x4C, 0x3C));
}
