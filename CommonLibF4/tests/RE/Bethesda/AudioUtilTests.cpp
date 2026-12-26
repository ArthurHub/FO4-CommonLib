#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/BSAudioUtil.h"

TEST_CASE("BSAudioUtil: a fade time is in milliseconds and stops at 65535", "[RE][BSAudioUtil]")
{
	CHECK(RE::BSAudioUtil::ClampFadeTimeSeconds(0.0f) == 0);
	CHECK(RE::BSAudioUtil::ClampFadeTimeSeconds(0.25f) == 250);
	CHECK(RE::BSAudioUtil::ClampFadeTimeSeconds(2.0f) == 2000);
	CHECK(RE::BSAudioUtil::ClampFadeTimeSeconds(65.0f) == 65000);
	CHECK(RE::BSAudioUtil::ClampFadeTimeSeconds(66.0f) == 0xFFFF);
	CHECK(RE::BSAudioUtil::ClampFadeTimeSeconds(-1.0f) == 0xFFFF);
}
