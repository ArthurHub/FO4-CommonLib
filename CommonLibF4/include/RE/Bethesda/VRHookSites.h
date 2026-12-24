#pragma once

#ifdef ENABLE_FALLOUT_VR
// Places in Fallout4VR.exe 1.2.72 that mods redirect or patch, each with what the unpatched game has there, so a
// mod can check it before writing and leave the game alone when the bytes differ (another runtime, or another mod
// already there). Fallout 4 VR only, no IDs.
namespace RE::VRHookSites
{
	// A `call rel32` (E8, 5 bytes) a mod redirects with write_call<5>, and the function it calls.
	struct CallSite
	{
	public:
		[[nodiscard]] std::uintptr_t address() const { return REL::VariantOffset(0, 0, site).address(); }
		[[nodiscard]] std::uintptr_t callee() const { return REL::VariantOffset(0, 0, target).address(); }

		// Whether the site is still a call to the callee: false off VR, or once something redirected it.
		[[nodiscard]] bool Verify() const
		{
			const auto at = address();
			if (!at || !callee()) {
				return false;
			}
			const auto   bytes = reinterpret_cast<const std::uint8_t*>(at);  // NOLINT(performance-no-int-to-ptr)
			std::int32_t rel = 0;
			std::memcpy(&rel, bytes + 1, sizeof(rel));
			return bytes[0] == 0xE8 && at + 5 + rel == callee();
		}

		// members
		std::size_t site;    // the call instruction
		std::size_t target;  // the function it calls
	};

	// Bytes a mod overwrites, and what the unpatched game has there.
	struct PatchSite
	{
	public:
		[[nodiscard]] std::uintptr_t address() const { return REL::VariantOffset(0, 0, site).address(); }

		// Whether the bytes are still the game's own: false off VR, or once something patched them.
		[[nodiscard]] bool Verify() const
		{
			const auto at = address();
			return at && std::memcmp(reinterpret_cast<const void*>(at), expected.data(), expected.size()) == 0;  // NOLINT(performance-no-int-to-ptr)
		}

		// Where the int3 bytes a hot patch writes its long jump in start: right before the site. 0 where the site has
		// none, and off VR.
		[[nodiscard]] std::uintptr_t PaddingAddress() const
		{
			const auto at = address();
			return at && padding != 0 ? at - padding : 0;
		}

		// Whether the `padding` bytes at PaddingAddress() are int3 (CC), where a hot patch writes its long jump and the
		// site's first 2 bytes jump back to it: false where the site has none, off VR, or once something wrote there.
		[[nodiscard]] bool HasPadding() const
		{
			const auto at = PaddingAddress();
			if (!at) {
				return false;
			}
			const auto bytes = reinterpret_cast<const std::uint8_t*>(at);  // NOLINT(performance-no-int-to-ptr)
			for (std::size_t i = 0; i < padding; ++i) {
				if (bytes[i] != 0xCC) {
					return false;
				}
			}
			return true;
		}

		// members
		std::size_t                   site;
		std::span<const std::uint8_t> expected;
		std::size_t                   padding{ 0 };  // the int3 bytes expected before the site, none by default
	};

	namespace detail
	{
		inline constexpr std::uint8_t PLAYER_POST_ANIM_GRAPH[]{ 0xF6, 0x81, 0x56, 0x12, 0x00, 0x00, 0x10 };
		inline constexpr std::uint8_t PLAYER_UPDATE_VCALL_458[]{ 0xFF, 0x90, 0x58, 0x04, 0x00, 0x00 };
		inline constexpr std::uint8_t PRIMARY_WAND_MESH[]{ 'D', 'a', 't', 'a', '\\', 'M', 'e', 's', 'h', 'e', 's', '\\', 'w', 'o', 'r', 'l', 'd', '_', 'p', 'r', 'i', 'm', 'a', 'r', 'y', 'W', 'a', 'n', 'd', '.', 'n', 'i', 'f', 0 };
		inline constexpr std::uint8_t HANDLE_ENTRY_POINT_START[]{ 0x48, 0x8B, 0xC4, 0x48, 0x89, 0x50, 0x10, 0x4C, 0x89, 0x40, 0x18, 0x4C, 0x89, 0x48, 0x20 };
		inline constexpr std::uint8_t EQUIP_ITEM_GET_SLOT[]{ 0x49, 0x8B, 0x06, 0x48, 0x8B, 0xD3, 0x49, 0x8B, 0xCE, 0xFF, 0x50, 0x38 };
		inline constexpr std::uint8_t PLAYER_WEAPON_ALPHA[]{ 0x0F, 0x2E, 0xB7, 0x10, 0x09, 0x00, 0x00, 0x0F, 0x84, 0x7D, 0x00, 0x00, 0x00 };
		inline constexpr std::uint8_t APPEND_NAVMESH_LOOP_END[]{ 0x41, 0xBC, 0xFF, 0xFF, 0x00, 0x00 };
	}

	// Main loop, Main::OnIdle and the update it runs. VR: tested

	// Once a frame on the main thread, a call to a small lock helper; FO4-CommonFramework's frame tick.  // VR: tested
	inline constexpr CallSite MainUpdateFrameTick{ 0xD8405E, 0xD3C820 };
	// Main::OnIdle's call of the VR locomotion step; FRIK's smooth movement.  // VR: tested
	inline constexpr CallSite OnIdleVRMovement{ 0xD83EC4, 0x1BA7BA0 };
	inline constexpr CallSite MainUpdateSwap{ 0xD844BC, 0xD831F0 };  // Main::Swap
	inline constexpr CallSite MainUpdateMultiBoundCulling{ 0xD8445D, 0xD84930 };
	inline constexpr CallSite MainUpdateBoneTreeUpdate{ 0xD84EE4, 0xF10ED0 };
	inline constexpr CallSite MainUpdateEnd{ 0xD84F2C, 0xDA09A0 };
	inline constexpr CallSite DrawWorldAndUIDraw{ 0xD87ACE, 0x2841530 };  // in Main::DrawWorld_And_UI

	// The player.

	// The player update's NiAVObject::Update of the player's 3D.  // VR: tested
	inline constexpr CallSite PlayerUpdate3D{ 0xF0FF6A, 0x1C22FB0 };
	// The player update's call of TESObjectREFR::SetupAnimationUpdateDataForReference, with the frame's delta time.  // VR: tested
	inline constexpr CallSite PlayerAnimationUpdateData{ 0xF0FBDF, 0x4189C0 };
	// PlayerCharacter::Update1stPersonArm, called twice a frame.  // VR: tested
	inline constexpr CallSite Update1stPersonArm1{ 0xEF6108, 0xEF6280 };
	inline constexpr CallSite Update1stPersonArm2{ 0xEF614B, 0xEF6280 };
	// Actor::ReEquipAll when leaving power armor.  // VR: tested
	inline constexpr CallSite PowerArmorExitReEquipAll{ 0xF01528, 0xDDF050 };
	// ExtraDataList::SetMultiBoundRef when entering power armor.  // VR: tested
	inline constexpr CallSite PowerArmorEnterSetMultiBoundRef{ 0xF00DC6, 0x91320 };
	inline constexpr CallSite GunReloadGetCurrentWeapon{ 0xF3027C, 0xE50DA0 };  // Actor::GetCurrentWeapon
	// BSFlattenedBoneTree's NiNode::UpdateDownwardPass, right before it refreshes its own world transforms.
	inline constexpr CallSite BoneTreeUpdateDownwardPass{ 0x1C21156, 0x1C18620 };
	// PipboyManager::InitPipboy's PlayerCharacter::IsPipboyLightOn as the Pip-Boy opens: it saves the result as
	// wasPipboyLightActive and hides the light when set, and the close shows it again. In power armor it stores
	// false without the call, which is why the light stays on there; an `xor eax, eax` in its place does that
	// everywhere.  // VR: tested
	inline constexpr CallSite InitPipboyIsPipboyLightOn{ 0xC34AB1, 0xF27790 };

	// The calls of BGSAudio::PlaySoundDescriptor that play an item's equip and unequip sounds; the last is in the player's
	// fast equip sound handler. ROCK redirects them.  // VR: tested, unless marked
	// No engine code reaches EquipSound1's and UnequipSound1's lambdas (.pdata only).
	inline constexpr CallSite EquipSound1{ 0xFF48D1, 0x81FBF0 };
	inline constexpr CallSite EquipSound2{ 0xFF6046, 0x81FBF0 };
	inline constexpr CallSite UnequipSound1{ 0xFF4961, 0x81FBF0 };  // VR: tested
	inline constexpr CallSite UnequipSound2{ 0xFF5EE6, 0x81FBF0 };  // VR: tested
	inline constexpr CallSite FastEquipSound{ 0xFF4572, 0x81FBF0 };
	// The call of Actor::GetItemSound for the player's pickup and putdown sound: null plays nothing.  // VR: tested
	inline constexpr CallSite PlayerItemSound{ 0xF2073A, 0xDC13D0 };

	// Equipping; ROCK redirects these for a weapon in each hand. VR: tested, unless marked.

	// ActorEquipManager::ToggleEquipItem's BGSEquipType::GetEquipSlotForForm, and its test whether the equip waits for the
	// animation.
	inline constexpr CallSite ToggleEquipItemGetSlot{ 0xE70A37, 0x146260 };  // VR: tested
	inline constexpr CallSite ToggleEquipItemQueues{ 0xE70A79, 0xDF5050 };   // VR: tested
	// ActorEquipManager::RestoreLastOneHandItem, at the end of each Equip and Unequip.
	inline constexpr CallSite EquipSpellRestoreOneHand{ 0xE72CE9, 0xE714A0 };
	inline constexpr CallSite EquipItemRestoreOneHand{ 0xE732AA, 0xE714A0 };
	inline constexpr CallSite UnequipSpellRestoreOneHand{ 0xE7453D, 0xE714A0 };
	inline constexpr CallSite UnequipItemRestoreOneHand{ 0xE7486D, 0xE714A0 };
	// BGSEquipType::GetEquipSlot for one bit of a stack being unequipped: the bit's base slot (a slot with no parents under
	// the item's slot), the slot the functor then unequips from. No engine code reaches the functor (.pdata only).
	inline constexpr CallSite UnequipStackGetSlot{ 0xE202ED, 0x1462E0 };
	// The search for the worn copy's extra data as an equipped item's model is put together.
	inline constexpr CallSite EquippedModelFindExtra{ 0x1CCFB8, 0x1CE8A0 };  // VR: tested
	// The player's recoil in TESObjectWEAP::Fire.
	inline constexpr CallSite WeaponFireRecoil{ 0x333E26, 0xEF96B0 };  // VR: tested
	// The inventory's 3D preview drawing its composite. Inventory 3D Fix redirects it.
	inline constexpr CallSite Inventory3DComposite{ 0xB03497, 0x27B08C0 };  // VR: tested

	// Rendering.  // VR: tested

	// The scene depth-stencil is bound while this commits the graphics state.
	inline constexpr CallSite SceneDepthCommitGraphicsState{ 0x1D8E84A, 0x1D9B5D0 };
	// The player-space pass draw: the Pip-Boy, then PlayerWorldNode (hands, wands).
	inline constexpr CallSite PlayerPassDraw{ 0x284E68C, 0x27FF820 };

	// The console.

	// ConsoleLog::Print (at 0x12E3E80) handing the line it formatted to ConsoleLog::AddString: a hook here sees every
	// line the console prints, also before the console menu first opens. RPS UI Framework hooks it.  // VR: tested
	inline constexpr CallSite ConsolePrintAddString{ 0x12E3EDF, 0x12E3F10 };

	// Patch sites.

	// The body of a PlayerCharacter virtual (at 0xF2F0A0) that, after the animation graph update, resets the body
	// pose to hang off the camera; FRIK replaces it.  // VR: tested
	inline constexpr PatchSite PlayerPostAnimGraph{ 0xF2F0A8, detail::PLAYER_POST_ANIM_GRAPH };
	// The player update's virtual call (call [rax+458h], 6 bytes).
	inline constexpr PatchSite PlayerUpdateVirtualCall458{ 0xF1004C, detail::PLAYER_UPDATE_VCALL_458 };
	// The primary wand's mesh path, a string the game loads it from.  // VR: tested
	inline constexpr PatchSite PrimaryWandMeshPath{ 0x2D686D8, detail::PRIMARY_WAND_MESH };
	// ActorEquipManager's Equip asking the item for its slot (mov rax, [r14]; mov rdx, rbx; mov rcx, r14; call [rax+38h]).
	// ROCK puts its own choice of hand there.  // VR: tested
	inline constexpr PatchSite EquipItemGetSlot{ 0xE72E19, detail::EQUIP_ITEM_GET_SLOT };
	// The player update's test whether the weapon's alpha changed (ucomiss xmm6, [rdi+910h]; je). ROCK keeps the alpha at 1
	// there.  // VR: tested
	inline constexpr PatchSite PlayerWeaponAlpha{ 0xEF7EAA, detail::PLAYER_WEAPON_ALPHA };
	// The start of BGSEntryPoint::HandleEntryPoint, its first 4 instructions (mov rax, rsp, then rdx, r8 and r9 stored
	// to the shadow space): none is rip-relative, so a detour's thunk runs them as copied and a 5-byte branch fits
	// over them. 16 int3 bytes come before it (0x54B7D0), room for a hot patch's long jump at the start minus 5, which a
	// short jump over the first 2 bytes (EB F9) reaches. Cheats and Tools FO4 VR detours it.  // VR: tested
	inline constexpr PatchSite HandleEntryPointStart{ 0x54B7E0, detail::HANDLE_ENTRY_POINT_START, 5 };
	// In DynamicNavmesh::BuildThread::AppendNavmeshToNavmesh (at 0x25672E0, +0x384), the `mov r12d, 0FFFFh` (6 bytes)
	// before a loop whose 16-bit triangle index runs up to the navmesh's 32-bit triangle count: past 0xFFFF triangles
	// it never ends. FRIK jumps from here to code that also masks the count (edi) to 16 bits. Flat has the same code
	// (FlatHookSites::AppendNavmeshLoopEnd).  // VR: tested
	inline constexpr PatchSite AppendNavmeshLoopEnd{ 0x2567664, detail::APPEND_NAVMESH_LOOP_END };
}
#endif
