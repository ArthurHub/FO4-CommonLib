#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/BSGraphics.h"
#include "Runtimes.h"

namespace
{
	using Tests::forGame;
	using Tests::offsetOf;
}

// Read off the exes: the code that uses the global (600795, 2704621).
TEST_CASE("BSGraphics::State: GetMember gives the running game's offsets", "[RE][BSGraphics]")
{
	using RE::BSGraphics::State;

	CHECK(offsetOf<State>(&State::backBufferWidth) == 0x78);
	CHECK(offsetOf<State>(&State::compiledShaderThisFrame) == 0xA4);
	CHECK(offsetOf<State>(&State::taaState) == forGame(0xA8, 0xAC, 0xAC, 0xA8));
	CHECK(offsetOf<State>(&State::taaDisableCounter) == forGame(0xAC, 0xB0, 0xB0, 0xAC));
	CHECK(offsetOf<State>(&State::trijuiceState) == forGame(0xB0, 0xB4, 0xB4, 0xB0));
	CHECK(offsetOf<State>(&State::defaultTextureBlack) == 0xB8);
	CHECK(offsetOf<State>(&State::cameraState) == 0x160);
	CHECK(offsetOf<State>(&State::commitTexturesOnCreation) == forGame(0x3B0, 0x3B0, 0x3B0, 0x5E0));
	CHECK(offsetOf<State>(&State::immediateTextureLoads) == forGame(0x3B1, 0x3B1, 0x3B1, 0x5E1));
}

// Read off the exes: the constructor (230179, 2277174, VR 0x1DB93D0) and UpdateDynamicResolution (1115215, 2277195,
// VR 0x1DBA040), which tell the members apart by their start values and uses; the arrays by their counts and sizes.
TEST_CASE("BSGraphics::RenderTargetManager: GetMember gives the running game's offsets", "[RE][BSGraphics]")
{
	using RE::BSGraphics::RenderTargetManager;

	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::renderTargetData) == 0x0);
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::depthStencilTargetData) == forGame(0xC80, 0xC80, 0xC80, 0x1200));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::cubeMapRenderTargetData) == forGame(0xDA0, 0xDD0, 0xDD0, 0x1398));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::renderTargetID) == forGame(0xDC4, 0xDF4, 0xDF4, 0x13BC));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::depthStencilTargetID) == forGame(0xF54, 0xF84, 0xF84, 0x15FC));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::cubeMapRenderTargetID) == forGame(0xF84, 0xFB4, 0xFB4, 0x1640));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::dynamicWidthRatio) == forGame(0xF88, 0xFB8, 0xFB8, 0x1664));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::ratioDecreasePerSeconds) == forGame(0xF9C, 0xFCC, 0xFCC, 0x1678));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::movementDelta) == forGame(0xFA0, 0xFDC, 0xFDC, 0x167C));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::increaseResolution) == forGame(0xFA4, 0xFE0, 0xFE0, 0x1680));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::freezeResolution) == forGame(0xFA5, 0xFE1, 0xFE1, 0x1681));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::updateResolutionOnlyWhenMoving) == forGame(0xFA6, 0xFE3, 0xFE3, 0x1682));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::isDynamicResolutionCurrentlyActivated) == forGame(0xFA8, 0xFE5, 0xFE5, 0x1684));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::nbFramePause) == forGame(0xFAC, 0xFD0, 0xFD0, 0x1688));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::nbFramesSinceLastIncrease) == forGame(0xFB0, 0xFD4, 0xFD4, 0x168C));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::dynamicResolutionDisabled) == forGame(0xFB4, 0xFE8, 0xFE8, 0x1690));
	CHECK(offsetOf<RenderTargetManager>(&RenderTargetManager::create) == forGame(0xFB8, 0xFF0, 0xFF0, 0x1698));
}
