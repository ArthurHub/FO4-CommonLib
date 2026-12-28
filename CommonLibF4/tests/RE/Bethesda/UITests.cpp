#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/UI.h"
#include "Runtimes.h"

// Read off the exes: the constructor (1334016, 2284741, VR 0x20CA390).
TEST_CASE("UI: GetMember gives the running game's offsets", "[RE][UI]")
{
	using RE::UI;
	using Tests::forGame;
	using Tests::offsetOf;

	CHECK(offsetOf<UI>(&UI::menuStack) == 0x190);
	CHECK(offsetOf<UI>(&UI::menuMode) == 0x1E0);
	CHECK(offsetOf<UI>(&UI::uiTimer) == 0x208);
	CHECK(offsetOf<UI>(&UI::menuSystemVisible) == forGame(0x248, 0x248, 0x258, 0x248));
	CHECK(offsetOf<UI>(&UI::closingAllMenus) == forGame(0x249, 0x249, 0x259, 0x249));
	CHECK(offsetOf<UI>(&UI::freezeFrameScreenshotReady) == forGame(0x24A, 0x24A, 0x25A, 0x24A));
}
