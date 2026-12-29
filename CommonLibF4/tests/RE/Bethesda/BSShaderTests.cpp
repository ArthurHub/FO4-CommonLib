#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/BSShader.h"
#include "Runtimes.h"

// The offsets are read off the exes: the constructors of BSShader (730104, 2318862), BSLightingShader (305396, 2318990,
// VR 0x28B5A60) and BSDFLightShader (966189, 2319144, VR 0x291D6B0), and the functions that set the techniques.
namespace
{
	using Tests::forGame;
	using Tests::offsetOf;
}

TEST_CASE("BSShader: GetMember gives the running game's offsets", "[RE][BSShader]")
{
	using RE::BSShader;

	CHECK(offsetOf<BSShader>(&BSShader::shaderType) == 0x18);
	CHECK(offsetOf<BSShader>(&BSShader::vertexShaders) == forGame(0x20, 0x98, 0x98, 0x20));
	CHECK(offsetOf<BSShader>(&BSShader::hullShaders) == forGame(0x50, 0xC8, 0xC8, 0x50));
	CHECK(offsetOf<BSShader>(&BSShader::domainShaders) == forGame(0x80, 0xF8, 0xF8, 0x80));
	CHECK(offsetOf<BSShader>(&BSShader::pixelShaders) == forGame(0xB0, 0x128, 0x128, 0xB0));
	CHECK(offsetOf<BSShader>(&BSShader::computeShaders) == forGame(0xE0, 0x158, 0x158, 0xE0));
	CHECK(offsetOf<BSShader>(&BSShader::fxpFilename) == forGame(0x110, 0x188, 0x188, 0x110));

	// through a class of its own, as mods read them
	CHECK(offsetOf<RE::BSDFLightShader>(&BSShader::pixelShaders) == forGame(0xB0, 0x128, 0x128, 0xB0));
}

#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
TEST_CASE("BSShader's classes: GetMember gives the running game's offsets of their own members", "[RE][BSShader]")
{
	using RE::BSBloodSplatterShader;
	using RE::BSDFCompositeShader;
	using RE::BSDFLightShader;
	using RE::BSDFPrePassShader;
	using RE::BSDistantTreeShader;
	using RE::BSEffectShader;
	using RE::BSFaceCustomizationShader;
	using RE::BSLightingShader;
	using RE::BSParticleShader;
	using RE::BSSkyShader;
	using RE::BSUtilityShader;
	using RE::BSWaterShader;

	CHECK(offsetOf<BSLightingShader>(&BSLightingShader::unk120) == forGame(0x120, 0x198, 0x198, 0x118));
	CHECK(offsetOf<BSLightingShader>(&BSLightingShader::unk150) == forGame(0x150, 0x1C8, 0x1C8, 0x148));
	CHECK(offsetOf<BSDFLightShader>(&BSDFLightShader::screenShape) == forGame(0x120, 0x198, 0x198, 0x118));
	CHECK(offsetOf<BSDFLightShader>(&BSDFLightShader::boxShape) == forGame(0x138, 0x1B0, 0x1B0, 0x130));

	CHECK(offsetOf<BSDFCompositeShader>(&BSDFCompositeShader::screenTriShape) == forGame(0x120, 0x198, 0x198, 0x118));
	CHECK(offsetOf<BSFaceCustomizationShader>(&BSFaceCustomizationShader::screenTriShape) == forGame(0x120, 0x198, 0x198, 0x118));

	if (!REL::Module::IsVR()) {  // VR's shaders don't keep the technique
		CHECK(offsetOf<BSUtilityShader>(&BSUtilityShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSUtilityShader>(&BSUtilityShader::currentDecl) == forGame(0x11C, 0x194, 0x194, 0));
		CHECK(offsetOf<BSLightingShader>(&BSLightingShader::currentTechniqueID) == forGame(0x11C, 0x194, 0x194, 0));
		CHECK(offsetOf<BSSkyShader>(&BSSkyShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSDFLightShader>(&BSDFLightShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSDFLightShader>(&BSDFLightShader::currentDecl) == forGame(0x11C, 0x194, 0x194, 0));
		CHECK(offsetOf<BSDFCompositeShader>(&BSDFCompositeShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSDFCompositeShader>(&BSDFCompositeShader::currentDecl) == forGame(0x11C, 0x194, 0x194, 0));
		CHECK(offsetOf<BSBloodSplatterShader>(&BSBloodSplatterShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSDFPrePassShader>(&BSDFPrePassShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSDistantTreeShader>(&BSDistantTreeShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSEffectShader>(&BSEffectShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSFaceCustomizationShader>(&BSFaceCustomizationShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSFaceCustomizationShader>(&BSFaceCustomizationShader::currentDecl) == forGame(0x11C, 0x194, 0x194, 0));
		CHECK(offsetOf<BSParticleShader>(&BSParticleShader::currentTechniqueID) == forGame(0x118, 0x190, 0x190, 0));
		CHECK(offsetOf<BSWaterShader>(&BSWaterShader::currentTechniqueID) == forGame(0x11C, 0x194, 0x194, 0));
	}
}
#endif
