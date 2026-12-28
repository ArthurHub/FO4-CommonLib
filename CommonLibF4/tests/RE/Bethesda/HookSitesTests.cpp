#include <catch2/catch_test_macros.hpp>

#include "RE/Bethesda/FlatHookSites.h"
#include "RE/Bethesda/HookSites.h"
#include "RE/Bethesda/VRHookSites.h"
#include "Runtimes.h"

namespace
{
	using Tests::forGame;

	// a VR-only site, two bytes 0x10 into a function at 0x1000
	constexpr RE::HookSites::PatchSite VR_SITE{
		REL::VariantID(0, 0, 0x1000),
		REL::VariantOffset(0, 0, 0x10),
		REL::VariantBytes("", "", "74 72")
	};

	// a site no runtime has
	constexpr RE::HookSites::PatchSite NO_SITE{
		REL::VariantID(0, 0, 0),
		REL::VariantOffset(0, 0, 0),
		REL::VariantBytes("", "", "")
	};
}

TEST_CASE("PatchSite: the address is the function's plus the offset, the size the expected bytes'", "[RE][HookSites]")
{
	if (REL::Module::IsVR()) {
		CHECK(VR_SITE.address() == REL::Module::get().base() + 0x1010);
		CHECK(VR_SITE.size() == 2);
	} else {
		CHECK(VR_SITE.address() == 0);
		CHECK(VR_SITE.size() == 0);
		CHECK_FALSE(VR_SITE.Verify());
	}
}

TEST_CASE("PatchSite: a runtime without the site has address 0 and fails Verify without reading", "[RE][HookSites]")
{
	CHECK(NO_SITE.address() == 0);
	CHECK(NO_SITE.size() == 0);
	CHECK_FALSE(NO_SITE.Verify());
}

// The next two are read off the four exes: the function, the instruction's offset into it and its bytes.
TEST_CASE("CallSite: MainRunMessageLoop is each game's own call", "[RE][HookSites]")
{
	const auto& site = RE::HookSites::MainRunMessageLoop;
	CHECK(site.function.id() == forGame<std::uint64_t>(1125396, 2718225, 4484191, 0));
	CHECK(site.offset.offset() == forGame<std::size_t>(0x1E, 0x4E, 0x2E, 0x1E));
	CHECK(site.target.id() == forGame<std::uint64_t>(847266, 2228915, 2228915, 0));
	if (REL::Module::IsVR()) {
		const auto base = REL::Module::get().base();
		CHECK(site.address() == base + 0xD8187E);
		CHECK(site.callee() == base + 0xD83AC0);
	}
}

TEST_CASE("PatchSite: ArchiveIndexFileArchive is each game's own store", "[RE][HookSites]")
{
	const auto& site = RE::HookSites::ArchiveIndexFileArchive;
	CHECK(site.function.id() == forGame<std::uint64_t>(960903, 2269367, 2269367, 0));
	CHECK(site.offset.offset() == forGame<std::size_t>(0x207, 0xF5, 0x14F, 0x207));
	CHECK(site.size() == forGame<std::size_t>(5, 5, 6, 5));  // 1.11.x stores 16 bits
	CHECK(site.expected[0] == forGame(0x40, 0x44, 0x66, 0x40));
}

TEST_CASE("PatchSite: PaddingAddress is where the site says, HasPadding whether int3 bytes are there", "[RE][HookSites]")
{
	const auto& site = RE::HookSites::HandleEntryPointStart;
	CHECK(site.padding == 5);
	CHECK(site.paddingBack.offset() == forGame<std::size_t>(5, 0x69, 0x69, 5));
	CHECK(site.PaddingAddress() == (site.address() ? site.address() - site.paddingBack.offset() : 0));

	CHECK(RE::HookSites::AppendNavmeshLoopEnd.PaddingAddress() == 0);
	CHECK_FALSE(RE::HookSites::AppendNavmeshLoopEnd.HasPadding());
	CHECK(NO_SITE.PaddingAddress() == 0);
	CHECK_FALSE(NO_SITE.HasPadding());

	// a site in the test's own memory, 0xCC bytes before it
	if (REL::Module::IsVR()) {
		alignas(16) std::array<std::uint8_t, 8> code{ 0x90, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0x48, 0x8B };
		const auto                              at = reinterpret_cast<std::uintptr_t>(code.data() + 6) - REL::Module::get().base();
		constexpr std::array<std::uint8_t, 2>   start{ 0x48, 0x8B };
		CHECK(RE::HookSites::PatchSite(at, start, 5).Verify());
		CHECK(RE::HookSites::PatchSite(at, start, 5).HasPadding());
		CHECK_FALSE(RE::HookSites::PatchSite(at, start, 6).HasPadding());
		code[6] = 0xE9;
		CHECK_FALSE(RE::HookSites::PatchSite(at, start, 5).Verify());
	}
}

#ifdef ENABLE_FALLOUT_VR
namespace
{
	// The sites as VRHookSites.h declared them itself: the address of the site, then its callee or its bytes.
	struct OldCall
	{
		std::string_view                 name;
		const RE::VRHookSites::CallSite& site;
		std::size_t                      address;
		std::size_t                      callee;
	};

	struct OldPatch
	{
		std::string_view                  name;
		const RE::VRHookSites::PatchSite& site;
		std::size_t                       address;
		std::string_view                  bytes;
		std::size_t                       padding;
	};

#	define SITE(a_name) #a_name, RE::VRHookSites::a_name

	const OldCall VR_CALLS[]{
		{ SITE(MainUpdateFrameTick), 0xD8405E, 0xD3C820 },
		{ SITE(OnIdleVRMovement), 0xD83EC4, 0x1BA7BA0 },
		{ SITE(MainUpdateSwap), 0xD844BC, 0xD831F0 },
		{ SITE(MainUpdateMultiBoundCulling), 0xD8445D, 0xD84930 },
		{ SITE(MainUpdateBoneTreeUpdate), 0xD84EE4, 0xF10ED0 },
		{ SITE(MainUpdateEnd), 0xD84F2C, 0xDA09A0 },
		{ SITE(DrawWorldAndUIDraw), 0xD87ACE, 0x2841530 },
		{ SITE(PlayerUpdate3D), 0xF0FF6A, 0x1C22FB0 },
		{ SITE(PlayerAnimationUpdateData), 0xF0FBDF, 0x4189C0 },
		{ SITE(Update1stPersonArm1), 0xEF6108, 0xEF6280 },
		{ SITE(Update1stPersonArm2), 0xEF614B, 0xEF6280 },
		{ SITE(PowerArmorExitReEquipAll), 0xF01528, 0xDDF050 },
		{ SITE(PowerArmorEnterSetMultiBoundRef), 0xF00DC6, 0x91320 },
		{ SITE(GunReloadGetCurrentWeapon), 0xF3027C, 0xE50DA0 },
		{ SITE(BoneTreeUpdateDownwardPass), 0x1C21156, 0x1C18620 },
		{ SITE(InitPipboyIsPipboyLightOn), 0xC34AB1, 0xF27790 },
		{ SITE(EquipSound1), 0xFF48D1, 0x81FBF0 },
		{ SITE(EquipSound2), 0xFF6046, 0x81FBF0 },
		{ SITE(UnequipSound1), 0xFF4961, 0x81FBF0 },
		{ SITE(UnequipSound2), 0xFF5EE6, 0x81FBF0 },
		{ SITE(FastEquipSound), 0xFF4572, 0x81FBF0 },
		{ SITE(PlayerItemSound), 0xF2073A, 0xDC13D0 },
		{ SITE(ToggleEquipItemGetSlot), 0xE70A37, 0x146260 },
		{ SITE(ToggleEquipItemQueues), 0xE70A79, 0xDF5050 },
		{ SITE(EquipSpellRestoreOneHand), 0xE72CE9, 0xE714A0 },
		{ SITE(EquipItemRestoreOneHand), 0xE732AA, 0xE714A0 },
		{ SITE(UnequipSpellRestoreOneHand), 0xE7453D, 0xE714A0 },
		{ SITE(UnequipItemRestoreOneHand), 0xE7486D, 0xE714A0 },
		{ SITE(UnequipStackGetSlot), 0xE202ED, 0x1462E0 },
		{ SITE(EquippedModelFindExtra), 0x1CCFB8, 0x1CE8A0 },
		{ SITE(WeaponFireRecoil), 0x333E26, 0xEF96B0 },
		{ SITE(Inventory3DComposite), 0xB03497, 0x27B08C0 },
		{ SITE(SceneDepthCommitGraphicsState), 0x1D8E84A, 0x1D9B5D0 },
		{ SITE(PlayerPassDraw), 0x284E68C, 0x27FF820 },
		{ SITE(ConsolePrintAddString), 0x12E3EDF, 0x12E3F10 },
	};

	using namespace std::literals;

	const OldPatch VR_PATCHES[]{
		{ SITE(PlayerPostAnimGraph), 0xF2F0A8, "\xF6\x81\x56\x12\x00\x00\x10"sv, 0 },
		{ SITE(PlayerUpdateVirtualCall458), 0xF1004C, "\xFF\x90\x58\x04\x00\x00"sv, 0 },
		{ SITE(PrimaryWandMeshPath), 0x2D686D8, R"(Data\Meshes\world_primaryWand.nif)"
												"\0"sv,
			0 },
		{ SITE(EquipItemGetSlot), 0xE72E19, "\x49\x8B\x06\x48\x8B\xD3\x49\x8B\xCE\xFF\x50\x38"sv, 0 },
		{ SITE(PlayerWeaponAlpha), 0xEF7EAA, "\x0F\x2E\xB7\x10\x09\x00\x00\x0F\x84\x7D\x00\x00\x00"sv, 0 },
		{ SITE(HandleEntryPointStart), 0x54B7E0, "\x48\x8B\xC4\x48\x89\x50\x10\x4C\x89\x40\x18\x4C\x89\x48\x20"sv, 5 },
		{ SITE(AppendNavmeshLoopEnd), 0x2567664, "\x41\xBC\xFF\xFF\x00\x00"sv, 0 },
	};
#	undef SITE
}

TEST_CASE("VRHookSites: each name is the site it was, and none on flat", "[RE][HookSites]")
{
	const auto base = REL::Module::get().base();
	const auto vr = REL::Module::IsVR();
	for (const auto& [name, site, address, callee] : VR_CALLS) {
		CAPTURE(name);
		CHECK(site.address() == (vr ? base + address : 0));
		CHECK(site.callee() == (vr ? base + callee : 0));
	}
	for (const auto& [name, site, address, bytes, padding] : VR_PATCHES) {
		CAPTURE(name);
		CHECK(site.address() == (vr ? base + address : 0));
		CHECK(site.PaddingAddress() == (vr && padding ? base + address - padding : 0));
		CHECK(site.padding == padding);
		if (vr) {
			const std::span<const std::uint8_t> expected = site.expected;
			CHECK(std::ranges::equal(expected, bytes, {}, {}, [](char a_byte) { return static_cast<std::uint8_t>(a_byte); }));
		} else {
			CHECK_FALSE(site.Verify());
			CHECK_FALSE(site.HasPadding());
		}
	}
}

TEST_CASE("VRHookSites: on VR each name is HookSites' own site", "[RE][HookSites]")
{
	STATIC_CHECK(&RE::VRHookSites::MainUpdateSwap == &RE::HookSites::MainUpdateSwap);
	if (REL::Module::IsVR()) {
		CHECK(RE::VRHookSites::HandleEntryPointStart.address() == RE::HookSites::HandleEntryPointStart.address());
		CHECK(RE::VRHookSites::HandleEntryPointStart.PaddingAddress() == RE::HookSites::HandleEntryPointStart.PaddingAddress());
		CHECK(RE::VRHookSites::AppendNavmeshLoopEnd.address() == RE::HookSites::AppendNavmeshLoopEnd.address());
	}
}

TEST_CASE("VRHookSites: a mod's own site is made from the two offsets, as a constant", "[RE][HookSites]")
{
	constexpr RE::VRHookSites::CallSite  call{ 0xD8D5D1, 0x1BA7A80 };
	static constexpr std::uint8_t        code[]{ 0x48, 0x8B, 0xC4 };
	constexpr RE::VRHookSites::PatchSite patch{ 0x54B7E0, code, 5 };

	const auto base = REL::Module::get().base();
	const auto vr = REL::Module::IsVR();
	CHECK(call.address() == (vr ? base + 0xD8D5D1 : 0));
	CHECK(call.callee() == (vr ? base + 0x1BA7A80 : 0));
	CHECK(patch.address() == (vr ? base + 0x54B7E0 : 0));
	CHECK(patch.PaddingAddress() == (vr ? base + 0x54B7DB : 0));
	CHECK(std::ranges::equal(patch.expected, code));
}
#endif

#if defined(ENABLE_FALLOUT_F4) || defined(ENABLE_FALLOUT_NG)
// The IDs, offsets and bytes are those FlatHookSites.h declared itself. The test's address library has every ID at 0.
TEST_CASE("FlatHookSites: each name is the site it was, and none on VR", "[RE][HookSites]")
{
	const auto& tick = RE::FlatHookSites::MainUpdateFrameTick;
	CHECK(tick.function.id() == forGame<std::uint64_t>(633524, 2228917, 2228917, 0));
	CHECK(tick.target.id() == forGame<std::uint64_t>(727554, 2193821, 2193821, 0));

	const auto& start = RE::FlatHookSites::HandleEntryPointStart;
	CHECK(start.function.id() == forGame<std::uint64_t>(714336, 2206243, 2206243, 0));
	CHECK(start.padding == 5);

	const auto& loop = RE::FlatHookSites::AppendNavmeshLoopEnd;
	CHECK(loop.function.id() == forGame<std::uint64_t>(1512556, 2301453, 2301453, 0));
	CHECK(loop.padding == 0);

	if (REL::Module::IsVR()) {
		CHECK(tick.address() == 0);
		CHECK(tick.callee() == 0);
		CHECK_FALSE(tick.Verify());
		for (const auto* site : { &start, &loop }) {
			CHECK(site->address() == 0);
			CHECK(site->PaddingAddress() == 0);
			CHECK_FALSE(site->Verify());
			CHECK_FALSE(site->HasPadding());
		}
	} else {
		constexpr std::uint8_t startBytes[]{ 0x48, 0x8B, 0xC4, 0x48, 0x89, 0x50, 0x10, 0x4C, 0x89, 0x40, 0x18, 0x4C, 0x89, 0x48, 0x20 };
		constexpr std::uint8_t loopBytes[]{ 0x41, 0xBC, 0xFF, 0xFF, 0x00, 0x00 };
		CHECK(tick.offset.offset() == forGame<std::size_t>(0x210, 0x492, 0x492, 0));
		CHECK(start.offset.offset() == 0);
		CHECK(start.paddingBack.offset() == forGame<std::size_t>(5, 0x69, 0x69, 0));
		CHECK(std::ranges::equal(start.expected, startBytes));
		CHECK(loop.offset.offset() == forGame<std::size_t>(0x384, 0x3A0, 0x3A0, 0));
		CHECK(std::ranges::equal(loop.expected, loopBytes));
	}
}

TEST_CASE("FlatHookSites: on flat each name is HookSites' own site", "[RE][HookSites]")
{
	if (REL::Module::IsVR()) {
		return;
	}
	const auto same = [](const auto& a_old, const auto& a_new) {
		CHECK(a_old.function.id() == a_new.function.id());
		CHECK(a_old.offset.offset() == a_new.offset.offset());
		CHECK(a_old.address() == a_new.address());
	};
	same(RE::FlatHookSites::MainUpdateFrameTick, RE::HookSites::OnIdleDemoteQueuedActors);
	CHECK(RE::FlatHookSites::MainUpdateFrameTick.callee() == RE::HookSites::OnIdleDemoteQueuedActors.callee());
	same(RE::FlatHookSites::HandleEntryPointStart, RE::HookSites::HandleEntryPointStart);
	CHECK(RE::FlatHookSites::HandleEntryPointStart.PaddingAddress() == RE::HookSites::HandleEntryPointStart.PaddingAddress());
	same(RE::FlatHookSites::AppendNavmeshLoopEnd, RE::HookSites::AppendNavmeshLoopEnd);
}

TEST_CASE("FlatHookSites: a mod's own site is made from RelocationIDs, as a constant", "[RE][HookSites]")
{
	constexpr RE::FlatHookSites::CallSite  call{ REL::RelocationID(1, 2, 3, 4), REL::VariantOffset(0x10, 0x20, 0x30), REL::RelocationID(5, 6) };
	static constexpr std::uint8_t          code[]{ 0x48, 0x8B };
	constexpr RE::FlatHookSites::PatchSite patch{ REL::RelocationID(1, 2), REL::VariantOffset(0x10, 0x20, 0), code, 5, REL::VariantOffset(5, 9, 0) };

	CHECK(call.function.id() == forGame<std::uint64_t>(1, 2, 4, 0));
	CHECK(call.target.id() == forGame<std::uint64_t>(5, 6, 6, 0));
	CHECK(patch.function.id() == forGame<std::uint64_t>(1, 2, 2, 0));
	CHECK(patch.paddingBack.offset() == forGame<std::size_t>(5, 9, 9, 0));
	if (REL::Module::IsVR()) {
		CHECK(call.address() == 0);
		CHECK(call.callee() == 0);
		CHECK(patch.address() == 0);
	}
}
#endif
