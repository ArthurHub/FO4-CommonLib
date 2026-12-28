#include <catch2/catch_test_macros.hpp>

#include "Runtimes.h"

#include "RE/Bethesda/NVGodrays.h"
#include "RE/Bethesda/Precipitation.h"
#include "RE/Bethesda/ShadowSettings.h"

TEST_CASE("Settings: one the running game lacks is null, and asking for it doesn't stop the process", "[RE][ShadowSettings][NVGodrays]")
{
	// with no game a flat ID is at offset 0, which is no address either: only VR's offsets tell one that is there
	const auto vrHas = Tests::forGame(false, false, false, true);
	CHECK((RE::ShadowSettings::GetUseShadowSplits() != nullptr) == vrHas);
	CHECK((RE::ShadowSettings::GetAllowFocusShadows() != nullptr) == vrHas);
	CHECK((RE::ShadowSettings::GetShadowUpdateFrameDelay() != nullptr) == vrHas);

	// VR has none of these
	CHECK(RE::ShadowSettings::GetFocusShadowMapDoubleEveryXUnit() == nullptr);
	CHECK(RE::ShadowSettings::GetSinglePassDirShadow() == nullptr);
	CHECK(RE::NVGodrays::GetEnableSetting() == nullptr);
	CHECK(RE::NVGodrays::GetQualitySetting() == nullptr);
	CHECK(RE::NVGodrays::GetRuntimeDisabled() == nullptr);
	CHECK(RE::NVGodrays::GetQualityPresets() == nullptr);
	CHECK_FALSE(RE::NVGodrays::IsEnabled());
	CHECK(RE::Precipitation::GetOcclusionMatrix() == nullptr);
}
