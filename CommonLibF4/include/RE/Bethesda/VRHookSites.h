#pragma once

#include "RE/Bethesda/HookSites.h"

#ifdef ENABLE_FALLOUT_VR
// The names HookSites' sites had when VR's were in this header, for code written with them. New code takes a site from
// HookSites, and a new site goes there. Every address here is 0 on flat.
namespace RE::VRHookSites
{
	using HookSites::CallSite;
	using HookSites::PatchSite;

	namespace detail
	{
		/**
		 * A site of every runtime as this header had it: with no address on flat.
		 */
		consteval PatchSite OnVR(PatchSite a_site)
		{
			a_site.function = a_site.function.vr_only();
			return a_site;
		}
	}

	using HookSites::BoneTreeUpdateDownwardPass;
	using HookSites::ConsolePrintAddString;
	using HookSites::DrawWorldAndUIDraw;
	using HookSites::EquipItemRestoreOneHand;
	using HookSites::EquippedModelFindExtra;
	using HookSites::EquipSound1;
	using HookSites::EquipSound2;
	using HookSites::EquipSpellRestoreOneHand;
	using HookSites::FastEquipSound;
	using HookSites::GunReloadGetCurrentWeapon;
	using HookSites::InitPipboyIsPipboyLightOn;
	using HookSites::Inventory3DComposite;
	using HookSites::MainUpdateBoneTreeUpdate;
	using HookSites::MainUpdateEnd;
	using HookSites::MainUpdateFrameTick;
	using HookSites::MainUpdateMultiBoundCulling;
	using HookSites::MainUpdateSwap;
	using HookSites::OnIdleVRMovement;
	using HookSites::PlayerAnimationUpdateData;
	using HookSites::PlayerItemSound;
	using HookSites::PlayerPassDraw;
	using HookSites::PlayerUpdate3D;
	using HookSites::PowerArmorEnterSetMultiBoundRef;
	using HookSites::PowerArmorExitReEquipAll;
	using HookSites::SceneDepthCommitGraphicsState;
	using HookSites::ToggleEquipItemGetSlot;
	using HookSites::ToggleEquipItemQueues;
	using HookSites::UnequipItemRestoreOneHand;
	using HookSites::UnequipSound1;
	using HookSites::UnequipSound2;
	using HookSites::UnequipSpellRestoreOneHand;
	using HookSites::UnequipStackGetSlot;
	using HookSites::Update1stPersonArm1;
	using HookSites::Update1stPersonArm2;
	using HookSites::WeaponFireRecoil;

	using HookSites::EquipItemGetSlot;
	using HookSites::PlayerPostAnimGraph;
	using HookSites::PlayerUpdateVirtualCall458;
	using HookSites::PlayerWeaponAlpha;
	using HookSites::PrimaryWandMeshPath;

	inline constexpr PatchSite HandleEntryPointStart = detail::OnVR(HookSites::HandleEntryPointStart);
	inline constexpr PatchSite AppendNavmeshLoopEnd = detail::OnVR(HookSites::AppendNavmeshLoopEnd);
}
#endif
