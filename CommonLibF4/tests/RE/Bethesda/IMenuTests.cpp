#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/IMenu.h"

// With no game the test process runs as VR, so these are VR's offsets in the VR build and in the cross build alike.
#ifdef ENABLE_FALLOUT_VR
namespace
{
	/**
	 * Where GetMember finds a member of a menu, counted from the menu's start. Nothing is read: the memory only has the size.
	 */
	template <class Menu, class Class, class T>
	std::ptrdiff_t offsetOf(T Class::*a_member)
	{
		alignas(0x10) static std::byte memory[0x500]{};

		auto* const menu = reinterpret_cast<Menu*>(memory);
		return reinterpret_cast<const std::byte*>(&menu->GetMember(a_member)) - memory;
	}
}

TEST_CASE("StartMenuBase, PauseMenu, MainMenu: GetMember gives VR's offsets", "[RE][IMenu]")
{
	CHECK(offsetOf<RE::StartMenuBase>(&RE::StartMenuBase::DLCPanelBrackets) == 0x1E0);
	CHECK(offsetOf<RE::StartMenuBase>(&RE::StartMenuBase::currentDisplayDifficultyLevel) == 0x1E8);
	CHECK(offsetOf<RE::StartMenuBase>(&RE::StartMenuBase::saveLoadPanelObj) == 0x1F8);
	CHECK(offsetOf<RE::StartMenuBase>(&RE::StartMenuBase::controlsChanged) == 0x219);

	CHECK(offsetOf<RE::PauseMenu>(&RE::PauseMenu::helpTopicList) == 0x220);
	CHECK(offsetOf<RE::PauseMenu>(&RE::PauseMenu::hideScreen3D) == 0x259);
	CHECK(offsetOf<RE::PauseMenu>(&RE::StartMenuBase::gameDataReady) == 0x218);

	CHECK(offsetOf<RE::MainMenu>(&RE::MainMenu::mainMenuExitCondition) == 0x228);
	CHECK(offsetOf<RE::MainMenu>(&RE::MainMenu::creationTime) == 0x260);
	CHECK(offsetOf<RE::MainMenu>(&RE::MainMenu::gamerIconTexture) == 0x278);
	CHECK(offsetOf<RE::MainMenu>(&RE::MainMenu::dlcImageTextures) == 0x290);
}
#endif
