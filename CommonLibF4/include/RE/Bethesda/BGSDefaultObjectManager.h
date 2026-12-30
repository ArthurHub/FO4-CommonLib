#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	enum class DEFAULT_OBJECT
	{
		kSittingAngleLimit = 1,
		kAllowPlayerShout,
		kGold,
		kLockpick,
		kSkeletonKey,
		kPlayerFaction,
		kGuardFaction,
		kBattleMusic,
		kDeathMusic,
		kDungeonClearedMusic,
		kPlayerVoiceMale,
		kPlayerVoiceMaleChild,
		kPlayerVoiceFemale,
		kPlayerVoiceFemaleChild,
		kEatPackageDefaultFood,
		kVoiceEquip,
		kPotionEquip,
		kEveryActorAbility,
		kCommandedActorAbility,
		kDrugWearsOffImageSpace,
		kFootstepSet,
		kLandscapeMaterial,
		kDragonLandZoneMarker,
		kDragonCrashZoneMarker,
		kCombatStyle,
		kDefaultPackList,
		kWaitForDialoguePackage,
		kVirtualLocation,
		kPersistAllLocation,
		kPathingTestNPC,
		kActionSwimStateChange,
		kActionLook,
		kActionLeftAttack,
		kActionLeftReady,
		kActionLeftRelease,
		kActionLeftInterrupt,
		kActionRightAttack,
		kActionRightReady,
		kActionRightRelease,
		kActionRightInterrupt,
		kActionDualAttack,
		kActionDualRelease,
		kActionActivate,
		kActionJump,
		kActionFall,
		kActionLand,
		kActionMantle,
		kActionSneak,
		kActionVoice,
		kActionVoiceReady,
		kActionVoiceRelease,
		kActionVoiceInterrupt,
		kActionIdle,
		kActionSprintStart,
		kActionSprintStop,
		kActionDraw,
		kActionSheath,
		kActionLeftPowerAttack,
		kActionRightPowerAttack,
		kActionDualPowerAttack,
		kActionLeftSyncAttack,
		kActionRightSyncAttack,
		kActionStaggerStart,
		kActionBlockHit,
		kActionBlockAnticipate,
		kActionRecoil,
		kActionLargeRecoil,
		kActionBleedoutStart,
		kActionBleedoutStop,
		kActionIdleStop,
		kActionWardHit,
		kActionForceEquip,
		kActionShieldChange,
		kActionPathStart,
		kActionPathEnd,
		kActionLargeMovementDelta,
		kActionFlyStart,
		kActionFlyStop,
		kActionHoverStart,
		kActionHoverStop,
		kActionBumpedInto,
		kActionSummonedStart,
		kActionDialogueTalking,
		kActionDialogueListen,
		kActionDialogueListenPositive,
		kActionDialogueListenNegative,
		kActionDialogueListenQuestion,
		kActionDialogueListenNeutral,
		kActionDialogueEnter,
		kActionDialogueExit,
		kActionDeath,
		kActionDeathWait,
		kActionIdleWarn,
		kActionMoveStart,
		kActionMoveStop,
		kActionTurnRight,
		kActionTurnLeft,
		kActionTurnStop,
		kActionMoveForward,
		kActionMoveBackward,
		kActionMoveLeft,
		kActionMoveRight,
		kActionKnockdown,
		kActionGetUp,
		kActionIdleStopInstant,
		kActionRagdollInstant,
		kActionWaterwalkStart,
		kActionReload,
		kActionBoltCharge,
		kActionSighted,
		kActionSightedRelease,
		kActionMelee,
		kActionFireSingle,
		kActionFireCharge,
		kActionFireChargeHold,
		kActionFireAuto,
		kActionFireEmpty,
		kActionThrow,
		kActionEnterCover,
		kActionExitCover,
		kActionCoverSprintStart,
		kActionShuffle,
		kActionPipboy,
		kActionPipboyClose,
		kActionPipboyZoom,
		kActionPipboyStats,
		kActionPipboyInventory,
		kActionPipboyData,
		kActionPipboyMap,
		kActionPipboyTab,
		kActionPipboyTabPrevious,
		kActionPipboySelect,
		kActionPipboyRadioOn,
		kActionPipboyRadioOff,
		kActionPipboyLoadHolotape,
		kActionPipboyInspect,
		kActionNonSupportContact,
		kActionInteractionEnter,
		kActionInteractionExit,
		kActionInteractionExitAlternate,
		kActionInteractionExitQuick,
		kActionIntimidate,
		kActionGunChargeStart,
		kActionGunDown,
		kActionGunRelaxed,
		kActionGunAlert,
		kActionGunReady,
		kActionFlipThrow,
		kActionEnterCombat,
		kActionExitCombat,
		kActionLimbCritical,
		kActionEvade,
		kActionDodge,
		kActionAoEAttack,
		kActionPanic,
		kActionCower,
		kActionTunnel,
		kActionHide,
		kPickupSoundGeneric,
		kPutdownSoundGeneric,
		kPickupSoundWeapon,
		kPutdownSoundWeapon,
		kPickupSoundArmor,
		kPutdownSoundArmor,
		kPickupSoundBook,
		kPutdownSoundBook,
		kPickupSoundIngredient,
		kPutdownSoundIngredient,
		kHarvestSound,
		kHarvestFailedSound,
		kWardBreakSound,
		kWardAbsorbSound,
		kWardDeflectSound,
		kMagicFailSound,
		kShoutFailSound,
		kHeartbeatSoundFast,
		kHeartbeatSoundSlow,
		kImagespaceLowHealth,
		kSoulCapturedSound,
		kNoActivationSound,
		kMapMenuLoopingSound,
		kDialogueVoiceCategory,
		kNonDialogueVoiceCategory,
		kSFXToFadeInDialogueCategory,
		kPauseDuringMenuCategoryFade,
		kPauseDuringMenuCategoryImmediate,
		kPauseDuringLoadingMenuCategory,
		kMusicSoundCategory,
		kStatsMuteCategory,
		kStatsMusic,
		kMasterSoundCategory,
		kDialogueOutputModel3D,
		kDialogueOutputModel2D,
		kPlayersOutputModel1stPerson,
		kPlayersOutputModel3rdPerson,
		kInterfaceOutputModel,
		kReverbType,
		kUnderwaterLoopSound,
		kUnderwaterReverbType,
		kKeywordHorse,
		kKeywordUndead,
		kKeywordNPC,

		kKeywordDummyObject = 204,
		kKeywordUseGeometryEmitter,
		kKeywordMustStop,
		kMaleFaceTextureSetHead,
		kMaleFaceTextureSetMouth,
		kMaleFaceTextureSetEyes,
		kFemaleFaceTextureSetHead,
		kFemaleFaceTextureSetMouth,
		kFemaleFaceTextureSetEyes,
		kImageSpaceModifierForInventoryMenu,
		kImageSpaceModifierForPipboyMenuInPowerArmor,
		kPackageTemplate,
		kMainMenuCell,
		kDefaultMovementTypeDefault,
		kDefaultMovementTypeSwim,
		kDefaultMovementTypeFly,
		kDefaultMovementTypeSneak,
		kKeywordSpecialFurniture,
		kKeywordFurnitureForces1stPerson,
		kKeywordFurnitureForces3rdPerson,
		kKeywordActivatorFurnitureNoPlayer,
		kTelekinesisGrabSound,
		kTelekinesisThrowSound,
		kWorldMapWeather,
		kHelpManualPC,
		kHelpManualXBox,
		kKeywordTypeAmmo,
		kKeywordTypeArmor,
		kKeywordTypeBook,
		kKeywordTypeIngredient,
		kKeywordTypeKey,
		kKeywordTypeMisc,
		kKeywordTypeSoulGem,
		kKeywordTypeWeapon,
		kKeywordTypePotion,
		kBaseWeaponEnchantment,
		kBaseArmorEnchantment,
		kBasePotion,
		kBasePoison,
		kKeywordDragon,
		kKeywordMovable,
		kArtObjectAbsorbEffect,
		kWeaponMaterialList,
		kArmorMaterialList,
		kKeywordDisallowEnchanting,
		kFavortravelmarkerlocation,
		kTeammateReadyWeapon,
		kKeywordHoldLocation,
		kKeywordCivilWarOwner,
		kKeywordCivilWarNeutral,
		kLocRefTypeCivilWarSoldier,
		kKeywordClearableLocation,
		kLocRefTypeResourceDestructible,
		kFormListHairColorList,
		kComplexSceneObject,
		kKeywordReusableSoulGem,
		kKeywordAnimal,
		kKeywordDaedra,
		kKeywordRobot,
		kKeywordNirnroot,
		kFightersGuildFaction,
		kMagesGuildFaction,
		kThievesGuildFaction,
		kDarkBrotherhoodFaction,
		kJarlFaction,
		kBunnyFaction,
		kPlayerIsVampireVariable,

		kRoadMarker = 272,
		kKeywordScaleActorTo10,
		kKeywordVampire,
		kKeywordForge,
		kKeywordCookingPot,
		kKeywordSmelter,
		kKeywordTanningRack,
		kHelpBasicLockpickingPC,
		kHelpBasicLockpickingConsole,
		kHelpBasicForging,
		kHelpBasicCooking,
		kHelpBasicSmelting,
		kHelpBasicTanning,
		kHelpBasicObjectCreation,
		kHelpBasicEnchanting,
		kHelpBasicSmithingWeapon,
		kHelpBasicSmithingArmor,
		kHelpBasicAlchemy,
		kHelpBarter,
		kHelpLevelingup,
		kHelpSkillsMenu,
		kHelpMapMenu,
		kHelpJournal,
		kHelpLowHealth,
		kHelpLowMagicka,
		kHelpLowStamina,
		kHelpJail,
		kHelpTeamateFavor,
		kHelpWeaponCharge,
		kHelpFavorites,
		kKinectHelpFormList,
		kImagespaceLoadscreen,
		kKeywordWeaponMaterialDaedric,
		kKeywordWeaponMaterialDraugr,
		kKeywordWeaponMaterialDraugrHoned,
		kKeywordWeaponMaterialDwarven,
		kKeywordWeaponMaterialEbony,
		kKeywordWeaponMaterialElven,
		kKeywordWeaponMaterialFalmer,
		kKeywordWeaponMaterialFalmerHoned,
		kKeywordWeaponMaterialGlass,
		kKeywordWeaponMaterialImperial,
		kKeywordWeaponMaterialIron,
		kKeywordWeaponMaterialOrcish,
		kKeywordWeaponMaterialSteel,
		kKeywordWeaponMaterialWood,
		kKeywordWeaponTypeBoundArrow,
		kKeywordArmorMaterialDaedric,
		kKeywordArmorMaterialDragonplate,
		kKeywordArmorMaterialDragonscale,
		kKeywordArmorMaterialDragonbone,
		kKeywordArmorMaterialDwarven,
		kKeywordArmorMaterialEbony,
		kKeywordArmorMaterialElven,
		kKeywordArmorMaterialElvenSplinted,
		kKeywordArmorMaterialFullLeather,
		kKeywordArmorMaterialGlass,
		kKeywordArmorMaterialHide,
		kKeywordArmorMaterialImperial,
		kKeywordArmorMaterialImperialHeavy,
		kKeywordArmorMaterialImperialReinforced,
		kKeywordArmorMaterialIron,
		kKeywordArmorMaterialIronBanded,
		kKeywordArmorMaterialOrcish,
		kKeywordArmorMaterialScaled,
		kKeywordArmorMaterialSteel,
		kKeywordArmorMaterialSteelPlate,
		kKeywordArmorMaterialStormcloak,
		kKeywordArmorMaterialStudded,
		kKeywordGenericCraftableKeyword01,
		kKeywordGenericCraftableKeyword02,
		kKeywordGenericCraftableKeyword03,
		kKeywordGenericCraftableKeyword04,
		kKeywordGenericCraftableKeyword05,
		kKeywordGenericCraftableKeyword06,
		kKeywordGenericCraftableKeyword07,
		kKeywordGenericCraftableKeyword08,
		kKeywordGenericCraftableKeyword09,
		kKeywordGenericCraftableKeyword10,
		kKeywordnullptrMOD,
		kKeywordJewelry,
		kKeywordCuirass,
		kLocalMapHidePlane,
		kSnowLODMaterial,
		kSnowLODMaterialHD,
		kDialogueImagespace,
		kDialogueFollowerQuest,
		kPotentialFollowerFaction,

		kVampireAvailablePerks = 361,

		kVampireRace = 363,
		kVampireSpells,
		kKeywordMount,
		kVerletCape,
		kFurnitureTestNPC,
		kKeywordConditionalExplosion,
		kDefaultLight1,
		kDefaultLight2,
		kDefaultLight3,
		kDefaultLight4,
		kPipboyLight,
		kActionBeginLoopingActivate,
		kActionEndLoopingActivate,
		kWorkshopPlayerOwnership,
		kQuestMarkerFollower,
		kQuestMarkerLocation,
		kQuestMarkerEnemy,
		kQuestMarkerEnemyAbove,
		kQuestMarkerEnemyBelow,
		kWorkshopMiscItemKeyword,
		kHeavyWeaponItemKeyword,
		kMineItemKeyword,
		kGrenadeItemKeyword,
		kChemItemKeyword,
		kAlcoholItemKeyword,
		kFoodItemKeyword,
		kRepairKitItemKeyword,
		kMedbagitemKeyword,
		kGlovesitemKeyword,
		kHelmetitemkeyword,
		kClothesitemkeyword,

		kTotal,

		// Fallout 4 VR only, past the flat table: GetDefaultObjectIndex places them on VR, and nowhere else
		kHelpManualVRViveWand = kTotal,
		kTutorialSwimming,

		// Fallout 4 1.10.984 and later only: GetDefaultObjectIndex places them there, and nowhere else
		kInstalledContent,
		kKeywordBypassDestroyedExplosionTest
	};

	enum class DEFAULT_OBJECT_TYPE
	{
		kMisc,
		kFacegen,
		kMovement,
		kActions,
		kItems,
		kSounds,
		kKeywords
	};

	struct DEFAULT_OBJECT_DATA
	{
	public:
		// members
		const char*                                     name;           // 00
		REX::EnumSet<ENUM_FORM_ID, std::uint8_t>        type;           // 08
		std::uint32_t                                   uniqueID;       // 0C
		REX::EnumSet<DEFAULT_OBJECT_TYPE, std::int32_t> doType;         // 10
		const char*                                     newObjectName;  // 18
	};
	static_assert(sizeof(DEFAULT_OBJECT_DATA) == 0x20);

	// The game's index of a default object, in GetDefaultObjectData and BGSDefaultObjectManager's arrays, or -1 for
	// one this runtime lacks. The enum follows 1.10.163's table of 394. Fallout 4 VR's and 1.10.984's and later have
	// 396 entries: each inserts one at 230, before "Keyword - Type Ammo" ("Help Manual VR - Vive Wand" on VR,
	// "Installed Content" on 1.10.984 and later), and adds one at the end ("Tutorial - Swimming", "Keyword - Bypass
	// Destroyed Explosion Test"), so there every object from 230 on sits one index later.
	[[nodiscard]] inline std::int32_t GetDefaultObjectIndex(DEFAULT_OBJECT a_object) noexcept
	{
		constexpr std::int32_t INSERTED = 230;
		const auto             value = static_cast<std::int32_t>(std::to_underlying(a_object));
		const auto             flatTotal = static_cast<std::int32_t>(std::to_underlying(DEFAULT_OBJECT::kTotal));
		const bool             isVR = REL::Module::IsVR();
		if (REL::Module::IsVR() || REL::Module::IsNG()) {
			switch (a_object) {
			case DEFAULT_OBJECT::kHelpManualVRViveWand:
				return isVR ? INSERTED : -1;
			case DEFAULT_OBJECT::kTutorialSwimming:
				return isVR ? flatTotal + 1 : -1;
			case DEFAULT_OBJECT::kInstalledContent:
				return isVR ? -1 : INSERTED;
			case DEFAULT_OBJECT::kKeywordBypassDestroyedExplosionTest:
				return isVR ? -1 : flatTotal + 1;
			default:
				return value < 0 || value >= flatTotal ? -1 : (value >= INSERTED ? value + 1 : value);
			}
		}
		return value < 0 || value >= flatTotal ? -1 : value;
	}

	// How many default objects this runtime has: 394 on 1.10.163, 396 on 1.10.984 and later and on Fallout 4 VR.
	[[nodiscard]] inline std::size_t GetDefaultObjectCount() noexcept
	{
		return std::to_underlying(DEFAULT_OBJECT::kTotal) + (REL::Module::IsVR() || REL::Module::IsNG() ? 2 : 0);
	}

	// The game's table of default objects, by GetDefaultObjectIndex.
	[[nodiscard]] inline std::span<DEFAULT_OBJECT_DATA> GetDefaultObjectData()
	{
		static REL::Relocation<DEFAULT_OBJECT_DATA*> data{ REL::VariantID(838886, 838886, 0x3712E80) };  // VR: checked
		return { data.get(), GetDefaultObjectCount() };
	}

	class __declspec(novtable) BGSDefaultObjectManager :
		public TESForm,                                       // 00
		public BSTSingletonImplicit<BGSDefaultObjectManager>  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSDefaultObjectManager };
		static constexpr auto VTABLE{ VTABLE::BGSDefaultObjectManager };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kDOBJ };

		// The static instance, constructed on the first call (BSTSingletonImplicit::QInstance).
		[[nodiscard]] static BGSDefaultObjectManager* GetSingleton()
		{
			using func_t = decltype(&BGSDefaultObjectManager::GetSingleton);
			static REL::Relocation<func_t> func{ REL::RelocationID(484974, 2192468) };  // VR: verified
			return func();
		}

		[[nodiscard]] TESForm* GetDefaultObject(DEFAULT_OBJECT a_obj) const noexcept
		{
			const auto index = GetDefaultObjectIndex(a_obj);
			return index >= 0 && GetObjectInitArray()[index] ? objectArray[index] : nullptr;
		}

		// Which entries of objectArray are set, indexed by GetDefaultObjectIndex. objectArray starts at 20 on every
		// runtime; this array follows it, so it sits at C70 on 1.10.163, and at C80 on the longer tables of 1.10.984
		// and later and of VR.
		[[nodiscard]] bool* GetObjectInitArray() noexcept
		{
			return &REL::RelocateMember<bool>(this, REL::Module::IsF4() ? 0xC70 : 0xC80);
		}

		[[nodiscard]] const bool* GetObjectInitArray() const noexcept
		{
			return &REL::RelocateMember<const bool>(this, REL::Module::IsF4() ? 0xC70 : 0xC80);
		}

		template <class T>
		[[nodiscard]] T* GetDefaultObject(DEFAULT_OBJECT a_obj) const  //
			requires(std::derived_from<T, TESForm> &&
					 !std::is_pointer_v<T> &&
					 !std::is_reference_v<T>)
		{
			const auto obj = GetDefaultObject(a_obj);
			return obj ? obj->As<T>() : nullptr;
		}

		// members - index them by GetDefaultObjectIndex, not by the enum's value, which only matches off VR
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_F4) && !defined(ENABLE_FALLOUT_NG)
		TESForm* objectArray[std::to_underlying(DEFAULT_OBJECT::kTotal) + 2];      // 020
		bool     objectInitArray[std::to_underlying(DEFAULT_OBJECT::kTotal) + 2];  // C80
#else
		// A build that includes the flat game declares 1.10.163's layout: on 1.10.984 and later and on VR,
		// objectInitArray is at C80, so reach it through GetObjectInitArray.
		TESForm* objectArray[std::to_underlying(DEFAULT_OBJECT::kTotal)];      // 020
		bool     objectInitArray[std::to_underlying(DEFAULT_OBJECT::kTotal)];  // C70
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_F4) && !defined(ENABLE_FALLOUT_NG)
	// Read from Fallout4VR.exe 1.2.72: its DOBJ loader clears objectInitArray at C80 (flat C70), and its readers
	// of an object past 230 index objectArray one slot later.
	static_assert(offsetof(BGSDefaultObjectManager, objectInitArray) == 0xC80);
	static_assert(sizeof(BGSDefaultObjectManager) == 0xE10);
#else
	static_assert(sizeof(BGSDefaultObjectManager) == 0xE00);
#endif

	class __declspec(novtable) BGSDefaultObject :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSDefaultObject };
		static constexpr auto VTABLE{ VTABLE::BGSDefaultObject };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kDFOB };

		BGSDefaultObject(const char* a_name, ENUM_FORM_ID a_formType, const char* a_description)
		{
			ctor(a_name, a_formType, a_description);
		}

		[[nodiscard]] static BSTArray<BGSDefaultObject*>* GetSingleton()
		{
			static REL::Relocation<BSTArray<BGSDefaultObject*>**> singleton{ REL::RelocationID(561749, 2690473, 561749, 4797762) };
			return *singleton;
		}

		template <class T = TESForm>
		[[nodiscard]] T* GetForm()
		{
			return form ? form->As<T>() : nullptr;
		}

		// members
		TESForm*                                 form;          // 20
		REX::EnumSet<ENUM_FORM_ID, std::uint8_t> type;          // 28
		BSFixedString                            formEditorID;  // 30

	private:
		BGSDefaultObject* ctor(const char* a_name, ENUM_FORM_ID a_formType, const char* a_description)
		{
			using func_t = decltype(&BGSDefaultObject::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1144014, 2197003) };
			return func(this, a_name, a_formType, a_description);
		}
	};
	static_assert(sizeof(BGSDefaultObject) == 0x38);

	// Default objects with a static object of their own in the exe.
	namespace DefaultObjects
	{
		/**
		 * The default object PlayerChildKeyword_DO: the keyword of actors whose face is made from
		 * the player's and the other parent's.
		 */
		[[nodiscard]] inline BGSDefaultObject* GetPlayerChildKeyword()
		{
			static REL::Relocation<BGSDefaultObject*> data{ REL::VariantID(1238101, 2692124, 0x5A3C430, 4799416) };  // VR: tested
			return data.get();
		}

		/**
		 * The default object PipboyCleanObject_DO, the cleaned Pip-Boy.
		 */
		[[nodiscard]] inline BGSDefaultObject* GetPipboyClean()
		{
			static REL::Relocation<BGSDefaultObject*> data{ REL::VariantID(334585, 2692464, 0x5A3E2B8, 4799756) };  // VR: tested
			return data.get();
		}

		/**
		 * The default object VATSLongBurstKeyword: the keyword of the weapons that fire more rounds in a VATS attack, as
		 * the minigun does.
		 */
		[[nodiscard]] inline BGSDefaultObject* GetVATSLongBurst()
		{
			static REL::Relocation<BGSDefaultObject*> data{ REL::VariantID(477389, 2692392, 0x5A3DAD8, 4799684) };  // VR: tested
			return data.get();
		}
	}
}
