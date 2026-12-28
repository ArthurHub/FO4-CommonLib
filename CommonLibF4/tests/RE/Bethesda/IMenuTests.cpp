#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/IMenu.h"
#include "Runtimes.h"

// The offsets are read off the exes. StartMenuBase's and PauseMenu's panels: the functions that make them from their
// movie paths (StartMenuBase 170910, 2224542, 4483046, VR 0xBCFFC0; PauseMenu 607555, 2223957, 8516897, VR 0xB89300).
// The other members: the constructors (StartMenuBase 1112250, 2224521, VR 0xBCD500; MainMenu 1079380, 2249297,
// VR 0x131F3F0).
namespace
{
	using Tests::forGame;
	using Tests::offsetOf;
}

TEST_CASE("StartMenuBase: GetMember gives the running game's offsets", "[RE][IMenu]")
{
	using RE::StartMenuBase;

	CHECK(offsetOf<StartMenuBase>(&StartMenuBase::mainPanel) == 0xE0);
	CHECK(offsetOf<StartMenuBase>(&StartMenuBase::helpListBackground) == 0x188);
	CHECK(offsetOf<StartMenuBase>(&StartMenuBase::gamerTagPanel) == forGame(0x190, 0x1A0, 0x1A0, 0x190));
	CHECK(offsetOf<StartMenuBase>(&StartMenuBase::modManager) == forGame(0x1D0, 0x1E0, 0x1E0, 0x1D0));
	CHECK(offsetOf<StartMenuBase>(&StartMenuBase::DLCPanelBrackets) == forGame(0x1E0, 0x1F0, 0x1F0, 0x1E0));
	CHECK(offsetOf<StartMenuBase>(&StartMenuBase::currentDisplayDifficultyLevel) == forGame(0x1F8, 0x208, 0x218, 0x1E8));
	CHECK(offsetOf<StartMenuBase>(&StartMenuBase::saveLoadPanelObj) == forGame(0x200, 0x210, 0x220, 0x1F8));
	CHECK(offsetOf<StartMenuBase>(&StartMenuBase::gameDataReady) == forGame(0x220, 0x230, 0x240, 0x218));
	CHECK(offsetOf<StartMenuBase>(&StartMenuBase::controlsChanged) == forGame(0x221, 0x231, 0x241, 0x219));

#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
	if (!REL::Module::IsVR()) {  // VR has neither
		CHECK(offsetOf<StartMenuBase>(&StartMenuBase::loginObj) == forGame(0x1E8, 0x1F8, 0x1F8, 0));
		CHECK(offsetOf<StartMenuBase>(&StartMenuBase::motD) == forGame(0x1F0, 0x200, 0x200, 0));
	}
#endif
}

TEST_CASE("PauseMenu: GetMember gives the running game's offsets", "[RE][IMenu]")
{
	using RE::PauseMenu;

	CHECK(offsetOf<PauseMenu>(&PauseMenu::helpTopicList) == forGame(0x228, 0x238, 0x248, 0x220));
	CHECK(offsetOf<PauseMenu>(&PauseMenu::helpScrollDown) == forGame(0x258, 0x268, 0x278, 0x250));
	CHECK(offsetOf<PauseMenu>(&PauseMenu::rumbleLock) == forGame(0x260, 0x2A8, 0x2B8, 0x258));
	CHECK(offsetOf<PauseMenu>(&PauseMenu::hideScreen3D) == forGame(0x261, 0x2A9, 0x2B9, 0x259));
	CHECK(offsetOf<PauseMenu>(&PauseMenu::noProfileSelected) == forGame(0x267, 0x2AF, 0x2BF, 0x25F));

	// a member of its base
	CHECK(offsetOf<PauseMenu>(&RE::StartMenuBase::gameDataReady) == forGame(0x220, 0x230, 0x240, 0x218));
}

TEST_CASE("MainMenu: GetMember gives the running game's offsets", "[RE][IMenu]")
{
	using RE::MainMenu;

	CHECK(offsetOf<MainMenu>(&MainMenu::mainMenuExitCondition) == forGame(0x230, 0x240, 0x250, 0x228));
	CHECK(offsetOf<MainMenu>(&MainMenu::ownedDLC) == forGame(0x238, 0x248, 0x258, 0x230));
	CHECK(offsetOf<MainMenu>(&MainMenu::creationTime) == forGame(0x268, 0x278, 0x288, 0x260));
	CHECK(offsetOf<MainMenu>(&MainMenu::queuedLoadIndex) == forGame(0x270, 0x280, 0x290, 0x268));
	CHECK(offsetOf<MainMenu>(&MainMenu::choseContinue) == forGame(0x274, 0x284, 0x294, 0x26C));
	CHECK(offsetOf<MainMenu>(&MainMenu::mainBinkShown) == forGame(0x279, 0x289, 0x299, 0x271));
	CHECK(offsetOf<MainMenu>(&MainMenu::allowSkip) == forGame(0x27A, 0x28A, 0x29B, 0x272));  // 1.11.x has a flag more ahead of it
	CHECK(offsetOf<MainMenu>(&MainMenu::shouldDebounceMainListPress) == forGame(0x27D, 0x28D, 0x29E, 0x275));
	CHECK(offsetOf<MainMenu>(&MainMenu::gamerIconTexture) == forGame(0x280, 0x290, 0x2A0, 0x278));
	CHECK(offsetOf<MainMenu>(&MainMenu::dlcImageTextures) == forGame(0x298, 0x2A8, 0x2B8, 0x290));

	CHECK(offsetOf<MainMenu>(&RE::StartMenuBase::gameDataReady) == forGame(0x220, 0x230, 0x240, 0x218));
}
