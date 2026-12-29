#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BGSBodyPartDefs.h"
#include "RE/Bethesda/BGSEntryPoint.h"
#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSCoreTypes.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/ImageSpaceData.h"
#include "RE/Bethesda/Movement.h"
#include "RE/Bethesda/PerkRankVisitor.h"
#include "RE/Bethesda/Settings.h"
#include "RE/Bethesda/TESCondition.h"
#include "RE/Bethesda/TESFile.h"
#include "RE/Bethesda/bhkPickData.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiFlags.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTLargeArray.h"

namespace RE
{
	namespace BGSCombinedCellGeometryDB
	{
		struct DataEntry;
	}

	class TESRegionGrassObjectList;
	class TESTexture;

	class TESRegionObjectList;

	class BGSBaseAlias;
	struct TESResponse;
	class TESFile;

	class NiCamera;

	class BSEffectShaderData;

	struct TESRegionList;
	class TESGrassAreaParam;
	class TESForm;
	class TESObject;
	class TESBoundObject;
	class MagicItem;
	class TESBoundAnimObject;
	class TESActorBase;
	class BGSStoryManagerTreeForm;
	class BGSStoryManagerNodeBase;
	class BGSKeyword;
	class BGSLocationRefType;
	class BGSAction;
	class BGSTransform;
	class BGSComponent;
	class BGSTextureSet;
	class BGSMenuIcon;
	class TESGlobal;
	class BGSDamageType;
	class TESClass;
	class TESFaction;
	class BGSHeadPart;
	class TESEyes;
	class TESRace;
	class TESSound;
	class BGSAcousticSpace;
	class EffectSetting;
	class Script;
	class TESLandTexture;
	class EnchantmentItem;
	class SpellItem;
	class ScrollItem;
	class TESObjectACTI;
	class BGSTalkingActivator;
	class TESObjectARMO;
	class TESObjectBOOK;
	class TESObjectCONT;
	class TESObjectDOOR;
	class IngredientItem;
	class TESObjectLIGH;
	class TESObjectMISC;
	class TESObjectSTAT;
	class BGSStaticCollection;
	class BGSMovableStatic;
	class TESGrass;
	class TESObjectTREE;
	class TESFlora;
	class TESFurniture;
	class TESObjectWEAP;
	class TESAmmo;
	class TESNPC;
	class TESLevCharacter;
	class TESKey;
	class AlchemyItem;
	class BGSIdleMarker;
	class BGSNote;
	class BGSProjectile;
	class BGSHazard;
	class BGSBendableSpline;
	class TESSoulGem;
	class BGSTerminal;
	class TESLevItem;
	class TESWeather;
	class TESClimate;
	class BGSShaderParticleGeometryData;
	class BGSReferenceEffect;
	class TESRegion;
	class NavMeshInfoMap;
	class TESObjectCELL;
	class BSFile;
	struct RunAnimationsParams;
	class Actor;
	class PlayerCharacter;
	class MissileProjectile;
	class ArrowProjectile;
	class GrenadeProjectile;
	class BeamProjectile;
	class FlameProjectile;
	class ConeProjectile;
	class BarrierProjectile;
	class TESObjectREFR;
	class Explosion;
	class Projectile;
	class TESWorldSpace;
	class TESObjectLAND;
	class NavMesh;
	class TESTopic;
	class TESTopicInfo;
	class TESQuest;
	class TESIdleForm;
	class TESPackage;
	class AlarmPackage;
	class DialoguePackage;
	class FleePackage;
	class SpectatorPackage;
	class TrespassPackage;
	class TESCombatStyle;
	class TESLoadScreen;
	class TESLevSpell;
	class TESObjectANIO;
	class TESWaterForm;
	class TESEffectShader;
	class BGSExplosion;
	class BGSDebris;
	class TESImageSpace;
	class TESImageSpaceModifier;
	class BGSListForm;
	class BGSPerk;
	class BGSBodyPartData;
	class BGSAddonNode;
	class ActorValueInfo;
	class BGSCameraShot;
	class BGSCameraPath;
	class BGSVoiceType;
	class BGSMaterialType;
	class BGSImpactData;
	class BGSImpactDataSet;
	class TESObjectARMA;
	class BGSEncounterZone;
	class BGSLocation;
	class BGSMessage;
	class BGSDefaultObjectManager;
	class BGSDefaultObject;
	class BGSLightingTemplate;
	class BGSMusicType;
	class BGSFootstep;
	class BGSFootstepSet;
	class BGSStoryManagerBranchNode;
	class BGSStoryManagerQuestNode;
	class BGSStoryManagerEventNode;
	class BGSDialogueBranch;
	class BGSMusicTrackFormWrapper;
	class TESWordOfPower;
	class TESShout;
	class BGSEquipSlot;
	class BGSRelationship;
	class BGSScene;
	class BGSAssociationType;
	class BGSOutfit;
	class BGSArtObject;
	class BGSMaterialObject;
	class BGSMovementType;
	class BGSSoundDescriptorForm;
	class BGSDualCastData;
	class BGSSoundCategory;
	class BGSSoundOutput;
	class BGSCollisionLayer;
	class BGSColorForm;
	class BGSReverbParameters;
	class BGSPackIn;
	class BGSAimModel;
	class BGSConstructibleObject;
	class BGSMaterialSwap;
	class BGSZoomData;
	class BGSInstanceNamingRules;
	class BGSSoundKeywordMapping;
	class BGSAudioEffectChain;
	class BGSAttractionRule;
	class BGSSoundCategorySnapshot;
	class BGSSoundTagSet;
	class BGSLensFlare;
	class BGSGodRays;
	class bhkWorld;

	namespace BGSMod::Attachment
	{
		class Mod;
	}

	enum class ENUM_FORM_ID
	{
		kNONE,  // 00 NONE X TESForm
				//         X TESObject
				//         X TESBoundObject
				//         X MagicItem
				//         X TESBoundAnimObject
				//         X TESActorBase
				//         X BGSStoryManagerTreeForm
				//         X BGSStoryManagerNodeBase
		kTES4,  // 01 TES4
		kGRUP,  // 02 GRUP
		kGMST,  // 03 GMST
		kKYWD,  // 04 KYWD X BGSKeyword
		kLCRT,  // 05 LCRT X BGSLocationRefType
		kAACT,  // 06 AACT X BGSAction
		kTRNS,  // 07 TRNS X BGSTransform
		kCMPO,  // 08 CMPO X BGSComponent
		kTXST,  // 09 TXST X BGSTextureSet
		kMICN,  // 0A MICN X BGSMenuIcon
		kGLOB,  // 0B GLOB X TESGlobal
		kDMGT,  // 0C DMGT X BGSDamageType
		kCLAS,  // 0D CLAS X TESClass
		kFACT,  // 0E FACT X TESFaction
		kHDPT,  // 0F HDPT X BGSHeadPart
		kEYES,  // 10 EYES X TESEyes
		kRACE,  // 11 RACE X TESRace
		kSOUN,  // 12 SOUN X TESSound
		kASPC,  // 13 ASPC X BGSAcousticSpace
		kSKIL,  // 14 SKIL
		kMGEF,  // 15 MGEF X EffectSetting
		kSCPT,  // 16 SCPT X Script
		kLTEX,  // 17 LTEX X TESLandTexture
		kENCH,  // 18 ENCH X EnchantmentItem
		kSPEL,  // 19 SPEL X SpellItem
		kSCRL,  // 1A SCRL X ScrollItem
		kACTI,  // 1B ACTI X TESObjectACTI
		kTACT,  // 1C TACT X BGSTalkingActivator
		kARMO,  // 1D ARMO X TESObjectARMO
		kBOOK,  // 1E BOOK X TESObjectBOOK
		kCONT,  // 1F CONT X TESObjectCONT
		kDOOR,  // 20 DOOR X TESObjectDOOR
		kINGR,  // 21 INGR X IngredientItem
		kLIGH,  // 22 LIGH X TESObjectLIGH
		kMISC,  // 23 MISC X TESObjectMISC
		kSTAT,  // 24 STAT X TESObjectSTAT
		kSCOL,  // 25 SCOL X BGSStaticCollection
		kMSTT,  // 26 MSTT X BGSMovableStatic
		kGRAS,  // 27 GRAS X TESGrass
		kTREE,  // 28 TREE X TESObjectTREE
		kFLOR,  // 29 FLOR X TESFlora
		kFURN,  // 2A FURN X TESFurniture
		kWEAP,  // 2B WEAP X TESObjectWEAP
		kAMMO,  // 2C AMMO X TESAmmo
		kNPC_,  // 2D NPC_ X TESNPC
		kLVLN,  // 2E LVLN X TESLevCharacter
		kKEYM,  // 2F KEYM X TESKey
		kALCH,  // 30 ALCH X AlchemyItem
		kIDLM,  // 31 IDLM X BGSIdleMarker
		kNOTE,  // 32 NOTE X BGSNote
		kPROJ,  // 33 PROJ X BGSProjectile
		kHAZD,  // 34 HAZD X BGSHazard
		kBNDS,  // 35 BNDS X BGSBendableSpline
		kSLGM,  // 36 SLGM X TESSoulGem
		kTERM,  // 37 TERM X BGSTerminal
		kLVLI,  // 38 LVLI X TESLevItem
		kWTHR,  // 39 WTHR X TESWeather
		kCLMT,  // 3A CLMT X TESClimate
		kSPGD,  // 3B SPGD X BGSShaderParticleGeometryData
		kRFCT,  // 3C RFCT X BGSReferenceEffect
		kREGN,  // 3D REGN X TESRegion
		kNAVI,  // 3E NAVI X NavMeshInfoMap
		kCELL,  // 3F CELL X TESObjectCELL
		kREFR,  // 40 REFR X TESObjectREFR
				//         X Explosion
				//         X Projectile
		kACHR,  // 41 ACHR X Actor
				//         X PlayerCharacter
		kPMIS,  // 42 PMIS X MissileProjectile
		kPARW,  // 43 PARW X ArrowProjectile
		kPGRE,  // 44 PGRE X GrenadeProjectile
		kPBEA,  // 45 PBEA X BeamProjectile
		kPFLA,  // 46 PFLA X FlameProjectile
		kPCON,  // 47 PCON X ConeProjectile
		kPBAR,  // 48 PBAR X BarrierProjectile
		kPHZD,  // 49 PHZD X Hazard
		kWRLD,  // 4A WRLD X TESWorldSpace
		kLAND,  // 4B LAND X TESObjectLAND
		kNAVM,  // 4C NAVM X NavMesh
		kTLOD,  // 4D TLOD
		kDIAL,  // 4E DIAL X TESTopic
		kINFO,  // 4F INFO X TESTopicInfo
		kQUST,  // 50 QUST X TESQuest
		kIDLE,  // 51 IDLE X TESIdleForm
		kPACK,  // 52 PACK X TESPackage
				//         X AlarmPackage
				//         X DialoguePackage
				//         X FleePackage
				//         X SpectatorPackage
				//         X TrespassPackage
		kCSTY,  // 53 CSTY X TESCombatStyle
		kLSCR,  // 54 LSCR X TESLoadScreen
		kLVSP,  // 55 LVSP X TESLevSpell
		kANIO,  // 56 ANIO X TESObjectANIO
		kWATR,  // 57 WATR X TESWaterForm
		kEFSH,  // 58 EFSH X TESEffectShader
		kTOFT,  // 59 TOFT
		kEXPL,  // 5A EXPL X BGSExplosion
		kDEBR,  // 5B DEBR X BGSDebris
		kIMGS,  // 5C IMGS X TESImageSpace
		kIMAD,  // 5D IMAD X TESImageSpaceModifier
		kFLST,  // 5E FLST X BGSListForm
		kPERK,  // 5F PERK X BGSPerk
		kBPTD,  // 60 BPTD X BGSBodyPartData
		kADDN,  // 61 ADDN X BGSAddonNode
		kAVIF,  // 62 AVIF X ActorValueInfo
		kCAMS,  // 63 CAMS X BGSCameraShot
		kCPTH,  // 64 CPTH X BGSCameraPath
		kVTYP,  // 65 VTYP X BGSVoiceType
		kMATT,  // 66 MATT X BGSMaterialType
		kIPCT,  // 67 IPCT X BGSImpactData
		kIPDS,  // 68 IPDS X BGSImpactDataSet
		kARMA,  // 69 ARMA X TESObjectARMA
		kECZN,  // 6A ECZN X BGSEncounterZone
		kLCTN,  // 6B LCTN X BGSLocation
		kMESG,  // 6C MESG X BGSMessage
		kRGDL,  // 6D RGDL
		kDOBJ,  // 6E DOBJ X BGSDefaultObjectManager
		kDFOB,  // 6F DFOB X BGSDefaultObject
		kLGTM,  // 70 LGTM X BGSLightingTemplate
		kMUSC,  // 71 MUSC X BGSMusicType
		kFSTP,  // 72 FSTP X BGSFootstep
		kFSTS,  // 73 FSTS X BGSFootstepSet
		kSMBN,  // 74 SMBN X BGSStoryManagerBranchNode
		kSMQN,  // 75 SMQN X BGSStoryManagerQuestNode
		kSMEN,  // 76 SMEN X BGSStoryManagerEventNode
		kDLBR,  // 77 DLBR X BGSDialogueBranch
		kMUST,  // 78 MUST X BGSMusicTrackFormWrapper
		kDLVW,  // 79 DLVW
		kWOOP,  // 7A WOOP X TESWordOfPower
		kSHOU,  // 7B SHOU X TESShout
		kEQUP,  // 7C EQUP X BGSEquipSlot
		kRELA,  // 7D RELA X BGSRelationship
		kSCEN,  // 7E SCEN X BGSScene
		kASTP,  // 7F ASTP X BGSAssociationType
		kOTFT,  // 80 OTFT X BGSOutfit
		kARTO,  // 81 ARTO X BGSArtObject
		kMATO,  // 82 MATO X BGSMaterialObject
		kMOVT,  // 83 MOVT X BGSMovementType
		kSNDR,  // 84 SNDR X BGSSoundDescriptorForm
		kDUAL,  // 85 DUAL X BGSDualCastData
		kSNCT,  // 86 SNCT X BGSSoundCategory
		kSOPM,  // 87 SOPM X BGSSoundOutput
		kCOLL,  // 88 COLL X BGSCollisionLayer
		kCLFM,  // 89 CLFM X BGSColorForm
		kREVB,  // 8A REVB X BGSReverbParameters
		kPKIN,  // 8B PKIN X BGSPackIn
		kRFGP,  // 8C RFGP
		kAMDL,  // 8D AMDL X BGSAimModel
		kLAYR,  // 8E LAYR
		kCOBJ,  // 8F COBJ X BGSConstructibleObject
		kOMOD,  // 90 OMOD X BGSMod::Attachment::Mod
		kMSWP,  // 91 MSWP X BGSMaterialSwap
		kZOOM,  // 92 ZOOM X BGSZoomData
		kINNR,  // 93 INNR X BGSInstanceNamingRules
		kKSSM,  // 94 KSSM X BGSSoundKeywordMapping
		kAECH,  // 95 AECH X BGSAudioEffectChain
		kSCCO,  // 96 SCCO
		kAORU,  // 97 AORU X BGSAttractionRule
		kSCSN,  // 98 SCSN X BGSSoundCategorySnapshot
		kSTAG,  // 99 STAG X BGSSoundTagSet
		kNOCM,  // 9A NOCM
		kLENS,  // 9B LENS X BGSLensFlare
		kLSPR,  // 9C LSPR
		kGDRY,  // 9D GDRY X BGSGodRays
		kOVIS,  // 9E OVIS

		kTotal,
		kActiveEffect = 163
	};

	enum class CHUNK_ID;

	enum class _D3DBLEND  // NOLINT(bugprone-reserved-identifier)
	{
		kZero = 0x1,
		kOne = 0x2,
		kSrcColor = 0x3,
		kInvSrcColor = 0x4,
		kSrcAlpha = 0x5,
		kInvSrcAlpha = 0x6,
		kDestAlpha = 0x7,
		kInvDestAlpha = 0x8,
		kDestColor = 0x9,
		kInvDestColor = 0xA,
		kSrcAlphaSat = 0xB,
		kBothSrcAlpha = 0xC,
		kBothInvSrcAlpha = 0xD,
		kBlendFactor = 0xE,
		kInvBlendFactor = 0xF,
		kSrcColor2 = 0x10,
		kInvSrcColor2 = 0x11,
		kForce_DWORD = 0x7FFFFFFF
	};

	enum class _D3DBLENDOP  // NOLINT(bugprone-reserved-identifier)
	{
		kAdd = 0x1,
		kSubtract = 0x2,
		kRevSubtract = 0x3,
		kMin = 0x4,
		kMax = 0x5,
		kForce_DWORD = 0x7FFFFFFF
	};

	enum class _D3DCMPFUNC  // NOLINT(bugprone-reserved-identifier)
	{
		kNever = 0x1,
		kLess = 0x2,
		kEqual = 0x3,
		kLessEqual = 0x4,
		kGreater = 0x5,
		kNotEqual = 0x6,
		kGreaterEqual = 0x7,
		kAlways = 0x8,
		kForce_DWORD = 0x7FFFFFFF
	};

	// Why a companion refuses to do something.
	enum class COMMAND_REFUSAL_TYPE
	{
		kNone = 0,
		kAny = 1,
		kImpossible = 2,
		kMoral = 3,
		kTotal = 4
	};

	enum class SOUND_LEVEL : std::int32_t
	{
		kLoud = 0,
		kNormal = 1,
		kSilent = 2,
		kVeryLoud = 3,
		kQuiet = 4,

		kCount = 5
	};

	enum class STAGGER_MAGNITUDE : std::int32_t
	{
		kNone = 0,
		kSmall = 1,
		kMedium = 2,
		kLarge = 3,
		kExtraLarge = 4,

		kMagnitudeMin = kNone,
		kMagnitudeMax = kExtraLarge,

		kCount = 5
	};

	namespace BGSMod::Template
	{
		class Items;
	}

	namespace EffectArchetypes
	{
		enum class ArchetypeID : std::int32_t
		{
			kNone = -1,
			kValueModifier = 0,
			kScript = 1,
			kDispel = 2,
			kCureDisease = 3,
			kAbsorb = 4,
			kDualValueModifier = 5,
			kCalm = 6,
			kDemoralize = 7,
			kFrenzy = 8,
			kDisarm = 9,
			kCommandSummoned = 10,
			kInvisibility = 11,
			kLight = 12,
			kDarkness = 13,
			kNightEye = 14,
			kLock = 15,
			kOpen = 16,
			kBoundWeapon = 17,
			kSummonCreature = 18,
			kDetectLife = 19,
			kTelekinesis = 20,
			kParalyze = 21,
			kReanimate = 22,
			kSoulTrap = 23,
			kTurnUndead = 24,
			kGuide = 25,
			kUnused01 = 26,
			kCureParalysis = 27,
			kCureAddiction = 28,
			kCurePoison = 29,
			kConcussion = 30,
			kStimpak = 31,
			kAccumulatingMagnitude = 32,
			kStagger = 33,
			kPeakValueModifier = 34,
			kCloak = 35,
			kUnused02 = 36,
			kSlowTime = 37,
			kRally = 38,
			kEnhanceWeapon = 39,
			kSpawnHazard = 40,
			kEtherealize = 41,
			kBanish = 42,
			kSpawnScriptedRef = 43,
			kDisguise = 44,
			kDamage = 45,
			kImmunity = 46,
			kPermanentReanimate = 47,
			kJetpack = 48,
			kChameleon = 49,
		};
	}

	namespace MagicSystem
	{
		enum class CastingType;
		enum class Delivery;
		enum class SoundID;
		enum class SpellType;
	}

	class BGSLoadFormBuffer;
	class BGSLoadGameBuffer;
	class BGSMusicTrack;
	class BGSPerkEntry;
	class BGSPreviewTransform;
	class BGSSaveFormBuffer;
	class BGSSaveGameBuffer;
	class BGSSceneAction;
	class BGSSceneActionStartScene;
	class BGSSoundDescriptor;
	class BSGeometry;
	class BSMultiBoundNode;
	class BSPortalGraph;
	class BSIAudioEffectParameters;
	class BSLensFlareSpriteRenderData;
	class ExtraDataList;
	class NavMeshArray;
	class NiColorInterpolator;
	class NiFloatInterpolator;
	class NiFormArray;
	class NiNode;
	class BSEffectShaderData;
	class NiAVObject;
	class NiTexture;
	class QueuedFile;
	class QueuedPromoteLocationReferencesTask;
	class TBO_InstanceData;
	class TESPackageData;
	class TESRegionDataList;
	class TESRegionPointList;
	class BGSTerrainVisibilityData;
	class BSTriShape;
	class hknpShape;

	struct BGSDebrisData;
	struct FORM;
	struct FORM_GROUP;
	struct EXTERIOR_DATA;
	struct OverrideData;

	namespace BGSWaterCollisionManager
	{
		class AutoWater;
		class BGSWaterUpdateI;
	}

	struct CHANGE_TYPES
	{
		enum CHANGE_TYPE : std::uint32_t
		{
			kFormCreated = 0,
			kFormFlags = 1u << 0,
			kRefrMove = 1u << 1,
			kRefrHavokMove = 1u << 2,
			kRefrCellChange = 1u << 3,
			kRefrScale = 1u << 4,
			kRefrInventory = 1u << 5,
			kRefrExtraOwnership = 1u << 6,
			kRefrBaseObject = 1u << 7,
			kRefrExtraLinkRef = 1u << 8,
			kRefrExtraWorkshop = 1u << 9,
			kRefrExtraGameOnly = 1u << 31,
			kRefrExtraCreatedOnly = 1u << 30,
			kRefrExtraEncounterZone = 1u << 29,
			kRefrAnimation = 1u << 28,
			kRefrLeveledInventory = 1u << 27,
			kRefrExtraActivatingChildren = 1u << 26,
			kRefrPromoted = 1u << 25,
			kActorLifestate = 1u << 10,
			kActorExtraPackageData = 1u << 11,
			kActorExtraMerchantContainer = 1u << 12,
			kActorPermanentModifiers = 1u << 23,
			kActorOverrideModifiers = 1u << 22,
			kActorDamageModifiers = 1u << 21,
			kActorTempModifiers = 1u << 20,
			kActorDispositionModifiers = 1u << 19,
			kActorExtraLeveledActor = 1u << 18,
			kActorExtraDismemberedLimbs = 1u << 17,
			kObjectExtraItemData = 1u << 10,
			kObjectExtraAmmo = 1u << 11,
			kObjectExtraLock = 1u << 12,
			kObjectForceMove = 1u << 13,
			kObjectOpenState = 1u << 23,
			kObjectOpenDefaultState = 1u << 22,
			kObjectEmpty = 1u << 21,
			kDoorExtraTeleport = 1u << 17,
			kQuestFlags = 1u << 1,
			kQuestScriptDelay = 1u << 2,
			kQuestStages = 1u << 31,
			kQuestScript = 1u << 30,
			kQuestObjectives = 1u << 29,
			kQuestRunData = 1u << 28,
			kQuestInstances = 1u << 27,
			kQuestAlreadyRun = 1u << 26,
			kTopicSaidPlayer = 1u << 30,
			kTopicSaidOnce = 1u << 31,
			kRelationshipData = 1u << 1,
			kLocationSpecRefs = 1u << 28,
			kLocationNewRefs = 1u << 29,
			kLocationKeywordData = 1u << 30,
			kLocationCleared = 1u << 31,
			kNoteRead = 1u << 31,
			kCellSeenData = 1u << 31,
			kCellDetachTime = 1u << 30,
			kCellExteriorChar = 1u << 29,
			kCellExteriorShort = 1u << 28,
			kCellFlags = 1u << 1,
			kCellFullname = 1u << 2,
			kCellOwnership = 1u << 3,
			kFactionFlags = 1u << 1,
			kFactionReactions = 1u << 2,
			kFactionVendorData = 1u << 30,
			kFactionCrimeCounts = 1u << 31,
			kPackageNeverRun = 1u << 31,
			kPackageWaiting = 1u << 30,
			kBaseObjectValue = 1u << 1,
			kBaseObjectFullName = 1u << 2,
			kBookTeaches = 1u << 5,
			kBookRead = 1u << 6,
			kTalkingActivatorSpeaker = 1u << 23,
			kActorBaseData = 1u << 1,
			kActorBaseAttributes = 1u << 2,
			kActorBaseAIData = 1u << 3,
			kActorBaseSpellList = 1u << 4,
			kActorBaseFullName = 1u << 5,
			kActorBaseFactions = 1u << 6,
			kNPCSkills = 1u << 9,
			kNPCClass = 1u << 10,
			kNPCFace = 1u << 11,
			kNPCDefaultOutfit = 1u << 12,
			kNPCSleepOutfit = 1u << 13,
			kNPCBodyScales = 1u << 14,
			kNPCRace = 1u << 25,
			kNPCGender = 1u << 24,
			kCreatureSkills = 1u << 9,
			kClassTagSkills = 1u << 1,
			kEncounterZoneFlags = 1u << 1,
			kEncounterZoneGameData = 1u << 31,
			kQuestNodeRunTime = 1u << 31,
			kSceneActive = 1u << 31,
			kFormListAddedForm = 1u << 31,
			kLeveledListAddedObject = 1u << 31,
			kIngredientUse = 1u << 31,
			kINRMergeTarget = 1u << 31
		};
	};
	using CHANGE_TYPE = CHANGE_TYPES::CHANGE_TYPE;

	struct FORM_ENUM_STRING
	{
	public:
		// members
		ENUM_FORM_ID  formID;      // 00
		const char*   formString;  // 08 - "GRUP"
		std::uint32_t formCode;    // 10 - 'PURG'
	};
	static_assert(sizeof(FORM_ENUM_STRING) == 0x18);

	class TESFileArray :
		public BSStaticArray<TESFile*>  // 00
	{
	public:
		/**
		 * The engine's shared list of the a_count files at a_files, for a form's sourceFiles: the one it made for the
		 * same files before, or a new one it keeps. Don't change or free it.
		 */
		[[nodiscard]] static const TESFileArray* GetOrCreate(TESFile** a_files, std::uint32_t a_count)
		{
			using func_t = decltype(&TESFileArray::GetOrCreate);
			static REL::Relocation<func_t> func{ REL::RelocationID(687524, 2193047) };  // VR: tested
			return func(a_files, a_count);
		}

		/**
		 * The engine's shared list of these files and a_file at the end: this list when a_file is in it already.
		 */
		[[nodiscard]] const TESFileArray* Add(TESFile* a_file) const
		{
			using func_t = decltype(&TESFileArray::Add);
			static REL::Relocation<func_t> func{ REL::RelocationID(517502, 2193036) };  // VR: tested
			return func(this, a_file);
		}

		/**
		 * The engine's shared list of a_file alone (GetOrCreate of one file).
		 */
		[[nodiscard]] static const TESFileArray* AddNew(TESFile* a_file)
		{
			using func_t = decltype(&TESFileArray::AddNew);
			static REL::Relocation<func_t> func{ REL::RelocationID(369138, 2193039) };  // VR: verified
			return func(a_file);
		}

		/**
		 * The engine's shared list of these files without a_file: this list when a_file isn't in it, the shared empty list
		 * (made when there is none) when it is the only one.
		 */
		[[nodiscard]] const TESFileArray* Remove(TESFile* a_file) const
		{
			using func_t = decltype(&TESFileArray::Remove);
			static REL::Relocation<func_t> func{ REL::RelocationID(849206, 2193037) };  // VR: tested
			return func(this, a_file);
		}

		/**
		 * The engine's shared list of the masters among these files (TESFile::IsMaster), null when there is none; this
		 * list when it is empty.
		 */
		[[nodiscard]] const TESFileArray* RemoveNonMasters() const
		{
			using func_t = decltype(&TESFileArray::RemoveNonMasters);
			static REL::Relocation<func_t> func{ REL::RelocationID(555915, 2193038) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether this list is a_array's files followed by a_file, in that order.
		 */
		[[nodiscard]] bool WouldEqual(const TESFileArray& a_array, const TESFile* a_file) const
		{
			using func_t = decltype(&TESFileArray::WouldEqual);
			static REL::Relocation<func_t> func{ REL::VariantID(169176, 2193045, 0x157CF0) };  // VR: tested
			return func(this, a_array, a_file);
		}

		/**
		 * The index of a_file in the list; size() when it isn't in it.
		 */
		[[nodiscard]] std::uint32_t IndexInArray(const TESFile* a_file) const noexcept
		{
			const auto count = size();
			for (std::uint32_t i = 0; i < count; ++i) {
				if (data()[i] == a_file) {
					return i;
				}
			}
			return count;
		}
	};
	static_assert(sizeof(TESFileArray) == 0x10);

	struct TESFileContainer
	{
	public:
		/**
		 * The first (a_first) or the last of the files that is a master (TESFile::IsMaster); null when none is.
		 */
		[[nodiscard]] TESFile* GetMaster(bool a_first) const
		{
			using func_t = decltype(&TESFileContainer::GetMaster);
			static REL::Relocation<func_t> func{ REL::RelocationID(127675, 2193049) };  // VR: tested
			return func(this, a_first);
		}

		/**
		 * Frees every shared file list (TESFileArray::GetOrCreate's) and empties the engine's list of them: every form's
		 * sourceFiles is left dangling. No code in the game calls it.
		 */
		static void KillAll()
		{
			using func_t = decltype(&TESFileContainer::KillAll);
			static REL::Relocation<func_t> func{ REL::VariantID(1457785, 2193048, 0x157F60) };  // VR: tested
			return func();
		}

		// members
		const TESFileArray* array;  // 0
	};
	static_assert(sizeof(TESFileContainer) == 0x8);

	class __declspec(novtable) TESForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESForm };
		static constexpr auto VTABLE{ VTABLE::TESForm };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNONE };

		struct FormSortFunc
		{
		public:
			/**
			 * Orders forms as the game's 1.10.163 705530 does: null first, then by the form type's code, editor ID (case
			 * ignored) and form ID. Written here: 1.10.984 and 1.11.x inline it and have no function to call.
			 */
			std::int32_t operator()(const TESForm* a_arg1, const TESForm* a_arg2)
			{
				if (!a_arg1 || !a_arg2) {
					return a_arg1 ? 1 : (a_arg2 ? -1 : 0);
				}
				const auto code1 = TESForm::GetFormCode(a_arg1->GetFormType());
				const auto code2 = TESForm::GetFormCode(a_arg2->GetFormType());
				if (code1 != code2) {
					return code1 > code2 ? 1 : -1;
				}
				if (const auto order = _stricmp(a_arg1->GetFormEditorID(), a_arg2->GetFormEditorID()); order != 0) {
					return order;
				}
				const auto id1 = a_arg1->GetFormID();
				const auto id2 = a_arg2->GetFormID();
				return id1 == id2 ? 0 : (id1 > id2 ? 1 : -1);
			}
		};
		static_assert(std::is_empty_v<FormSortFunc>);

		// override (BaseFormComponent)
		void InitializeDataComponent() override { return; }          // 02
		void ClearDataComponent() override { SetFormEditorID(""); }  // 03
		void CopyComponent(BaseFormComponent*) override { return; }  // 06

		// add
		virtual void                     InitializeData() { return; }                                                                                                                                                                                     // 07
		virtual void                     ClearData() { return; }                                                                                                                                                                                          // 08
		virtual bool                     Load([[maybe_unused]] TESFile* a_file) { return true; }                                                                                                                                                          // 09
		virtual bool                     LoadPartial([[maybe_unused]] TESFile* a_file) { return true; }                                                                                                                                                   // 0A
		virtual bool                     LoadEdit(TESFile* a_file) { return Load(a_file); }                                                                                                                                                               // 0B
		virtual TESForm*                 CreateDuplicateForm(bool a_createEditorID, BSTHashMap<TESForm*, TESForm*>* a_copyMap);                                                                                                                           // 0C
		virtual bool                     AddChange(std::uint32_t a_changeFlags);                                                                                                                                                                          // 0D
		virtual void                     RemoveChange(std::uint32_t a_changeFlags);                                                                                                                                                                       // 0E
		virtual bool                     FindInFileFast([[maybe_unused]] TESFile* a_file) { return false; }                                                                                                                                               // 0F
		virtual bool                     CheckSaveGame([[maybe_unused]] BGSSaveFormBuffer* a_saveGameBuffer) const { return true; }                                                                                                                       // 10
		virtual void                     SaveGame(BGSSaveFormBuffer* a_saveGameBuffer);                                                                                                                                                                   // 11
		virtual void                     LoadGame(BGSLoadFormBuffer* a_loadGameBuffer);                                                                                                                                                                   // 12
		virtual void                     InitLoadGame([[maybe_unused]] BGSLoadFormBuffer* a_loadGameBuffer) { return; }                                                                                                                                   // 13
		virtual void                     FinishLoadGame([[maybe_unused]] BGSLoadFormBuffer* a_loadGameBuffer) { return; }                                                                                                                                 // 14
		virtual void                     Revert([[maybe_unused]] BGSLoadFormBuffer* a_loadGameBuffer) { return; }                                                                                                                                         // 15
		virtual void                     InitItemImpl() { return; }                                                                                                                                                                                       // 16
		virtual TESFile*                 GetRevertFile() const;                                                                                                                                                                                           // 17
		virtual TESFile*                 GetDescriptionOwnerFile() const;                                                                                                                                                                                 // 18
		virtual ENUM_FORM_ID             GetSavedFormType() const { return *formType; }                                                                                                                                                                   // 19
		virtual void                     GetFormDetailedString(char* a_dest, std::uint32_t a_size) const;                                                                                                                                                 // 1A
		virtual bool                     GetKnown() const { return (formFlags >> 6) & 1; }                                                                                                                                                                // 1B
		virtual bool                     GetRandomAnim() const { return (formFlags >> 16) & 1; }                                                                                                                                                          // 1C
		virtual bool                     GetPlayable([[maybe_unused]] const TBO_InstanceData* a_data) const { return (formFlags >> 2) & 1; }                                                                                                              // 1D
		virtual bool                     IsHeadingMarker() const { return false; }                                                                                                                                                                        // 1E
		virtual bool                     IsHeadtrackMarker() const { return false; }                                                                                                                                                                      // 1F
		virtual bool                     GetDangerous() const { return (formFlags >> 17) & 1; }                                                                                                                                                           // 20
		virtual bool                     QHasCurrents() const { return (formFlags >> 19) & 1; }                                                                                                                                                           // 21
		virtual bool                     GetObstacle() const { return (formFlags >> 25) & 1; }                                                                                                                                                            // 22
		virtual bool                     QIsLODLandObject() const { return false; }                                                                                                                                                                       // 23
		virtual bool                     GetOnLocalMap() const { return (formFlags >> 9) & 1; }                                                                                                                                                           // 24
		virtual bool                     GetMustUpdate() const { return (formFlags >> 8) & 1; }                                                                                                                                                           // 25
		virtual void                     SetOnLocalMap(bool a_val);                                                                                                                                                                                       // 26
		virtual bool                     GetIgnoredBySandbox() const { return false; }                                                                                                                                                                    // 27
		virtual void                     SetDelete(bool a_deleted);                                                                                                                                                                                       // 28
		virtual void                     SetAltered(bool a_altered);                                                                                                                                                                                      // 29
		virtual void                     SaveObjectBound() { return; }                                                                                                                                                                                    // 2A
		virtual void                     LoadObjectBound([[maybe_unused]] TESFile* a_file) { return; }                                                                                                                                                    // 2B
		virtual void                     SavePreviewTransform(CHUNK_ID) { return; }                                                                                                                                                                       // 2C
		virtual void                     LoadPreviewTransform([[maybe_unused]] TESFile* a_file) { return; }                                                                                                                                               // 2D
		virtual bool                     IsBoundObject() const { return false; }                                                                                                                                                                          // 2E
		virtual bool                     IsObject() const { return false; }                                                                                                                                                                               // 2F
		virtual bool                     IsMagicItem() const { return false; }                                                                                                                                                                            // 30
		virtual bool                     IsWater() const { return false; }                                                                                                                                                                                // 31
		virtual TESObjectREFR*           IsReference() { return nullptr; }                                                                                                                                                                                // 33
		virtual const TESObjectREFR*     IsReference() const { return nullptr; }                                                                                                                                                                          // 32
		virtual std::uint32_t            GetRefCount() const { return 0; }                                                                                                                                                                                // 34
		virtual const char*              GetTextForParsedSubTag(const BSFixedString& a_subTag) const;                                                                                                                                                     // 35
		virtual void                     Copy([[maybe_unused]] TESForm* a_copy) { return; }                                                                                                                                                               // 36
		virtual bool                     BelongsInGroup(FORM* a_groupFORM, bool a_allowParentGroups, bool a_currentOnly);                                                                                                                                 // 37
		virtual void                     CreateGroupData(FORM* a_outGroupFORM, FORM_GROUP* a_parentGroup);                                                                                                                                                // 38
		virtual std::uint32_t            GetFormEditorIDLength() const;                                                                                                                                                                                   // 39
		virtual const char*              GetFormEditorID() const { return ""; }                                                                                                                                                                           // 3A
		virtual bool                     SetFormEditorID([[maybe_unused]] const char* a_editorID) { return true; }                                                                                                                                        // 3B
		virtual bool                     IsParentForm() { return false; }                                                                                                                                                                                 // 3C
		virtual bool                     IsParentFormTree() { return false; }                                                                                                                                                                             // 3D
		virtual bool                     IsFormTypeChild([[maybe_unused]] std::uint8_t a_type) { return false; }                                                                                                                                          // 3E
		virtual bool                     LoopingActivate(TESObjectREFR* a_itemActivated, TESObjectREFR* a_actionRef) { return Activate(a_itemActivated, a_actionRef, nullptr, 1); }                                                                       // 3F
		virtual bool                     Activate([[maybe_unused]] TESObjectREFR* a_itemActivated, [[maybe_unused]] TESObjectREFR* a_actionRef, [[maybe_unused]] TESBoundObject* a_objectToGet, [[maybe_unused]] std::int32_t a_count) { return false; }  // 40
		virtual void                     SetFormID(TESFormID a_formID, bool a_updateFile);                                                                                                                                                                // 41
		virtual const char*              GetObjectTypeName() const { return ""; }                                                                                                                                                                         // 42
		virtual bool                     QAvailableInGame() const { return true; }                                                                                                                                                                        // 43
		virtual BGSMod::Template::Items* GetObjectTemplate() { return nullptr; }                                                                                                                                                                          // 44
		virtual BGSPreviewTransform*     GetPreviewTransform() { return nullptr; }                                                                                                                                                                        // 45
		virtual BGSSoundTagComponent*    GetSoundTagComponent() { return nullptr; }                                                                                                                                                                       // 46
		virtual std::uint32_t            GetFilledSlots() const;                                                                                                                                                                                          // 47
		virtual std::uint32_t            GetFilledSlotsImpl() const { return static_cast<std::uint32_t>(-1); }                                                                                                                                            // 48
		virtual float                    GetDesirability([[maybe_unused]] TBO_InstanceData* a_instanceData, [[maybe_unused]] const TESForm* a_user) const { return 0.0F; }                                                                                // 49

		static void AddCompileIndex(std::uint32_t& a_id, TESFile* a_file)
		{
			using func_t = decltype(&TESForm::AddCompileIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1315637, 2193152) };
			return func(a_id, a_file);
		}

		[[nodiscard]] static auto GetAllForms()
			-> std::pair<
				BSTHashMap<std::uint32_t, TESForm*>*,
				std::reference_wrapper<BSReadWriteLock>>
		{
			static REL::Relocation<BSTHashMap<std::uint32_t, TESForm*>**> allForms{ REL::RelocationID(422985, 2689178, 422985, 4796465) };         // VR: tested
			static REL::Relocation<BSReadWriteLock*>                      allFormsMapLock{ REL::RelocationID(691815, 2689189, 691815, 4796476) };  // VR: tested
			return { *allForms, *allFormsMapLock };
		}

		[[nodiscard]] static auto GetAllFormsByEditorID()
			-> std::pair<
				BSTHashMap<BSFixedString, TESForm*>*,
				std::reference_wrapper<BSReadWriteLock>>
		{
			static REL::Relocation<BSTHashMap<BSFixedString, TESForm*>**> allFormsByEditorID{ REL::RelocationID(642758, 2689179, 642758, 4796466) };       // VR: tested
			static REL::Relocation<BSReadWriteLock*>                      allFormsEditorIDMapLock{ REL::RelocationID(910917, 2689190, 910917, 4796477) };  // VR: tested
			return { *allFormsByEditorID, *allFormsEditorIDMapLock };
		}

		[[nodiscard]] bool GetDelete()
		{
			return (formFlags & 0x20);
		}

		[[nodiscard]] TESFile* GetFile(std::int32_t a_index = -1) const
		{
			using func_t = decltype(&TESForm::GetFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(1376557, 2193103) };
			return func(this, a_index);
		}

		[[nodiscard]] static TESForm* GetFormByID(TESFormID a_formID)
		{
			const auto& [map, lock] = GetAllForms();
			BSAutoReadLock l{ lock };
			if (map) {
				const auto it = map->find(a_formID);
				return it != map->end() ? it->second : nullptr;
			} else {
				return nullptr;
			}
		}

		// GetFormByID through the engine's own function.
		[[nodiscard]] static TESForm* GetFormByNumericID(TESFormID a_formID)
		{
			using func_t = decltype(&TESForm::GetFormByNumericID);
			static REL::Relocation<func_t> func{ REL::RelocationID(796114, 2193092) };  // VR: verified
			return func(a_formID);
		}

		template <class T>
		[[nodiscard]] static T* GetFormByID(TESFormID a_formID)
		{
			const auto form = GetFormByID(a_formID);
			return form ? form->As<T>() : nullptr;
		}

		[[nodiscard]] static TESForm* GetFormByEditorID(const BSFixedString& a_editorID)
		{
			const auto& [map, lock] = GetAllFormsByEditorID();
			BSAutoReadLock l{ lock };
			if (map) {
				const auto it = map->find(a_editorID);
				return it != map->end() ? it->second : nullptr;
			} else {
				return nullptr;
			}
		}

		template <class T>
		[[nodiscard]] static T* GetFormByEditorID(const BSFixedString& a_editorID)
		{
			const auto form = GetFormByEditorID(a_editorID);
			return form ? form->As<T>() : nullptr;
		}

		[[nodiscard]] static std::span<FORM_ENUM_STRING, 159> GetFormEnumString()
		{
			static REL::Relocation<FORM_ENUM_STRING(*)[159]> functions{ REL::ID(1309967) };
			return { *functions };
		}

		// The four letters of a form type's record, as a number.
		[[nodiscard]] static std::uint32_t GetFormCode(ENUM_FORM_ID a_formType)
		{
			auto formEnumString = GetFormEnumString();
			return formEnumString[std::to_underlying(a_formType)].formCode;
		}

		[[nodiscard]] static ENUM_FORM_ID GetFormTypeFromString(const char* a_formTypeString)
		{
			using func_t = decltype(&TESForm::GetFormTypeFromString);
			static REL::Relocation<func_t> func{ REL::VariantID(565203, 2193108, 0x15A470) };  // VR: checked
			return func(a_formTypeString);
		}

		/**
		* The form type whose record code is a_code ('WEAP' as a little-endian dword), from the form-type table; the
		* last code asked is cached. kNONE when no type has it.
		*/
		[[nodiscard]] static ENUM_FORM_ID GetFormTypeFromFormString(std::uint32_t a_code)
		{
			using func_t = decltype(&TESForm::GetFormTypeFromFormString);
			static REL::Relocation<func_t> func{ REL::RelocationID(1535959, 2193107) };  // VR: tested
			return func(a_code);
		}

		/**
		* A form named by a string: the engine copies it, cuts it at the last a_separator, and looks the rest up by
		* editor ID, then as a hexadecimal form ID. Null when nothing matches or a_string is null.
		*/
		[[nodiscard]] static TESForm* GetFormByString(const char* a_string, char a_separator)
		{
			using func_t = decltype(&TESForm::GetFormByString);
			static REL::Relocation<func_t> func{ REL::RelocationID(1484174, 2193102) };  // VR: tested
			return func(a_string, a_separator);
		}

		[[nodiscard]] static const char* GetFormTypeString(ENUM_FORM_ID a_formType)
		{
			auto formEnumString = GetFormEnumString();
			return formEnumString[std::to_underlying(a_formType)].formString;
		}

		[[nodiscard]] const char* GetFormTypeString() const
		{
			return GetFormTypeString(GetFormType());
		}

		[[nodiscard]] static const char* GetFormTypeName(ENUM_FORM_ID a_formType);

		[[nodiscard]] const char* GetFormTypeName() const
		{
			return GetFormTypeName(GetFormType());
		}

		[[nodiscard]] std::uint32_t GetFormFlags() const noexcept { return formFlags; }
		[[nodiscard]] std::uint32_t GetFormCode() const { return GetFormCode(GetFormType()); }
		[[nodiscard]] TESFormID     GetFormID() const noexcept { return formID; }
		[[nodiscard]] ENUM_FORM_ID  GetFormType() const noexcept { return *formType; }

		[[nodiscard]] TESFormID GetLocalFormID()
		{
			auto file = GetFile(0);

			std::uint32_t fileIndex = file->compileIndex << (3 * 8);
			fileIndex += file->smallFileCompileIndex << ((1 * 8) + 4);

			return formID & ~fileIndex;
		}

		[[nodiscard]] bool Is(ENUM_FORM_ID a_type) const noexcept { return GetFormType() == a_type; }
		template <class... Args>

		[[nodiscard]] bool Is(Args... a_args) const noexcept  //
			requires(std::same_as<Args, ENUM_FORM_ID> && ...)
		{
			return (Is(a_args) || ...);
		}

		template <class T>
		[[nodiscard]] bool Is() const noexcept  //
			requires(std::derived_from<T, TESForm> &&
					 !std::is_pointer_v<T> &&
					 !std::is_reference_v<T>)
		{
			return Is(T::FORM_ID);
		}

		[[nodiscard]] bool IsActor() const noexcept { return Is(ENUM_FORM_ID::kACHR); }
		[[nodiscard]] bool IsAlchemyItem() const noexcept { return Is(ENUM_FORM_ID::kALCH); }
		[[nodiscard]] bool IsCreated() const noexcept { return (formID >> (8 * 3)) == 0xFF; }
		[[nodiscard]] bool IsDeleted() noexcept { return (formFlags & (1u << 5)) != 0; }
		[[nodiscard]] bool IsDisabled() noexcept { return (formFlags & (1u << 11)) != 0; }
		[[nodiscard]] bool IsInitialized() const noexcept { return (formFlags & (1u << 3)) != 0; }

		// An ID from 1 to 0x7FF, which the game keeps for the forms it makes itself.
		[[nodiscard]] static constexpr bool IsDefaultForm(TESFormID a_formID) noexcept { return a_formID - 1 <= 0x7FE; }

		[[nodiscard]] bool IsNot(ENUM_FORM_ID a_type) const noexcept { return !Is(a_type); }
		template <class... Args>

		[[nodiscard]] bool IsNot(Args... a_args) const noexcept  //
			requires(std::same_as<Args, ENUM_FORM_ID> && ...)
		{
			return (IsNot(a_args) && ...);
		}

		[[nodiscard]] bool IsPlayer() const noexcept { return GetFormID() == 0x00000007; }
		[[nodiscard]] bool IsPlayerRef() const noexcept { return GetFormID() == 0x00000014; }
		[[nodiscard]] bool IsWeapon() const noexcept { return Is(ENUM_FORM_ID::kWEAP); }

		void SetInGameFormFlags(std::uint16_t a_flags, bool a_value)
		{
			if (a_value) {
				inGameFormFlags |= a_flags;
				AddChange(1);
			} else {
				inGameFormFlags &= ~a_flags;
				AddChange(1);
			}
		}

		/**
		 * Whether a form ID is this form's but for the file index (the top byte).
		 */
		[[nodiscard]] bool FormIDMatchesWithoutIndex(TESFormID a_formID) const
		{
			using func_t = decltype(&TESForm::FormIDMatchesWithoutIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1077181, 2193150) };  // VR: tested
			return func(this, a_formID);
		}

		void SetTemporary()
		{
			using func_t = decltype(&TESForm::SetTemporary);
			static REL::Relocation<func_t> func{ REL::RelocationID(482454, 2193125) };
			return func(this);
		}

		template <
			class T,
			class = std::enable_if_t<
				std::negation_v<
					std::disjunction<
						std::is_pointer<T>,
						std::is_reference<T>,
						std::is_const<T>,
						std::is_volatile<T>>>>>
		[[nodiscard]] T* As() noexcept;

		template <
			class T,
			class = std::enable_if_t<
				std::negation_v<
					std::disjunction<
						std::is_pointer<T>,
						std::is_reference<T>,
						std::is_const<T>,
						std::is_volatile<T>>>>>
		[[nodiscard]] const T* As() const noexcept;

		/**
		 * Copies a_source's form components into this form's, component by component.
		 */
		void CopyAllComponents(TESForm* a_source)
		{
			using func_t = decltype(&TESForm::CopyAllComponents);
			static REL::Relocation<func_t> func{ REL::RelocationID(1011340, 2193143) };  // VR: tested
			return func(this, a_source);
		}

		/**
		 * The form's component of a_type, a GetFormComponentType code ('APPA', 'TJBO', ...); null where the form's
		 * type has no such component.
		 */
		[[nodiscard]] BaseFormComponent* GetFormComponent(std::uint32_t a_type)
		{
			using func_t = decltype(&TESForm::GetFormComponent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1035838, 2193154) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * Takes the form out of the form map by ID, drops its save game changes and gives its ID back to the data
		 * handler. The form itself is not freed.
		 */
		void RemoveFromDataStructures()
		{
			using func_t = decltype(&TESForm::RemoveFromDataStructures);
			static REL::Relocation<func_t> func{ REL::RelocationID(1256105, 2193111) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes a_file the form's last file: a master takes the place of the files that aren't masters, another file is
		 * added after those there are. Null takes the last file off.
		 */
		void SetFile(TESFile* a_file)
		{
			using func_t = decltype(&TESForm::SetFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(140014, 2193106) };  // VR: tested
			return func(this, a_file);
		}

		/**
		 * Sets or clears formFlags bit 22; when it changes, a reference is marked changed.
		 */
		void SetFormRetainsID(bool a_set)
		{
			using func_t = decltype(&TESForm::SetFormRetainsID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1041952, 2193117) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears the disabled flag (formFlags bit 11) and marks the form changed when it changes.
		 */
		void SetDisabled(bool a_set)
		{
			using func_t = decltype(&TESForm::SetDisabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1519249, 2193129) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears formFlags bit 16 and marks the form changed when it changes.
		 */
		void SetHavokDeath(bool a_set)
		{
			using func_t = decltype(&TESForm::SetHavokDeath);
			static REL::Relocation<func_t> func{ REL::RelocationID(1494890, 2193114) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears formFlags bit 6 (the known flag GetKnown reads) and marks the form changed when it changes.
		 */
		void SetHasSpokenFlag(bool a_set)
		{
			using func_t = decltype(&TESForm::SetHasSpokenFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(882981, 2193113) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears the known flag (formFlags bit 6, GetKnown) and marks the form changed when it changes.
		 */
		void SetKnownFlag(bool a_set)
		{
			using func_t = decltype(&TESForm::SetKnownFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(1373544, 2193123) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears formFlags bit 24; the form isn't marked changed.
		 */
		void SetDestructible(bool a_set)
		{
			using func_t = decltype(&TESForm::SetDestructible);
			static REL::Relocation<func_t> func{ REL::RelocationID(1332316, 2193133) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears formFlags bit 20; the form isn't marked changed.
		 */
		void SetIgnoreFriendlyHits(bool a_set)
		{
			using func_t = decltype(&TESForm::SetIgnoreFriendlyHits);
			static REL::Relocation<func_t> func{ REL::RelocationID(828067, 2193126) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears formFlags bit 17 (GetDangerous's); the form isn't marked changed.
		 */
		void SetNeedToChangeProcess(bool a_set)
		{
			using func_t = decltype(&TESForm::SetNeedToChangeProcess);
			static REL::Relocation<func_t> func{ REL::RelocationID(4924, 2193112) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears formFlags bit 7; the form isn't marked changed.
		 */
		void SetFireOff(bool a_set)
		{
			using func_t = decltype(&TESForm::SetFireOff);
			static REL::Relocation<func_t> func{ REL::RelocationID(1187311, 2193124) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears the obstacle flag (formFlags bit 25, GetObstacle); the form isn't marked changed.
		 */
		void SetObstacle(bool a_set)
		{
			using func_t = decltype(&TESForm::SetObstacle);
			static REL::Relocation<func_t> func{ REL::RelocationID(123283, 2193127) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Initializes the form from what its record loaded (InitItemImpl) unless it is initialized already (formFlags
		 * bit 3), then sets that bit.
		 */
		void InitItem()
		{
			using func_t = decltype(&TESForm::InitItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1420843, 2193090) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets or clears formFlags bit 0 (the master-file flag of a form's record); the form isn't marked changed.
		 */
		void SetMaster(bool a_set)
		{
			using func_t = decltype(&TESForm::SetMaster);
			static REL::Relocation<func_t> func{ REL::RelocationID(683163, 2193119) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears the persistent flag (formFlags bit 10, kFormFlag_Persistent); the form isn't marked changed.
		 */
		void SetPersistentFlag(bool a_set)
		{
			using func_t = decltype(&TESForm::SetPersistentFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(641759, 2193128) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears formFlags bit 13; the form isn't marked changed.
		 */
		void SetEmpty(bool a_set)
		{
			using func_t = decltype(&TESForm::SetEmpty);
			static REL::Relocation<func_t> func{ REL::RelocationID(548496, 2193130) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Sets or clears formFlags bit 13, the bit SetEmpty sets (the engine has both); the form isn't marked changed.
		 */
		void SetResetDestruct(bool a_set)
		{
			using func_t = decltype(&TESForm::SetResetDestruct);
			static REL::Relocation<func_t> func{ REL::RelocationID(1425560, 2193131) };  // VR: tested
			return func(this, a_set);
		}

		/**
		* Sets or clears formFlags bit 23 (destroyed); when that changes the bit, marks the form changed with
		* AddChange(1).
		*/
		void SetDestroyed(bool a_destroyed)
		{
			using func_t = decltype(&TESForm::SetDestroyed);
			static REL::Relocation<func_t> func{ REL::RelocationID(721430, 2193132) };  // VR: tested
			return func(this, a_destroyed);
		}

		/**
		* Sets or clears formFlags bit 3 (initialized); the form isn't marked changed.
		*/
		void SetInitialized(bool a_initialized)
		{
			using func_t = decltype(&TESForm::SetInitialized);
			static REL::Relocation<func_t> func{ REL::RelocationID(589757, 2193121) };  // VR: tested
			return func(this, a_initialized);
		}

		/**
		 * Sets or clears formFlags bit 26; when it changes, the form is marked changed (AddChange(1)).
		 */
		void SetVATSTargetOverride(bool a_set)
		{
			using func_t = decltype(&TESForm::SetVATSTargetOverride);
			static REL::Relocation<func_t> func{ REL::RelocationID(627997, 2193134) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * GetFormComponent for a form taken as a form of a_formType (an ENUM_FORM_ID): a_form's component of a_type,
		 * null where that form type has no such component.
		 */
		[[nodiscard]] static BaseFormComponent* GetFormComponentFromForm(TESForm* a_form, std::uint32_t a_formType, std::uint32_t a_type)
		{
			using func_t = decltype(&TESForm::GetFormComponentFromForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(27983, 2193075) };  // VR: tested
			return func(a_form, a_formType, a_type);
		}

		/**
		 * The form type of a form ID: the loaded form's, else the type the engine keeps for an unloaded ID.
		 */
		[[nodiscard]] static ENUM_FORM_ID GetFormTypeByNumericID(TESFormID a_formID)
		{
			using func_t = std::uint8_t (*)(TESFormID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1061807, 2193091) };  // VR: tested
			return static_cast<ENUM_FORM_ID>(func(a_formID));
		}

		/**
		 * Whether a_formID is in the engine's set of reserved unloaded form IDs (ReserveUnloadedFormID).
		 */
		[[nodiscard]] static bool IsUnloadedFormID(TESFormID a_formID)
		{
			using func_t = decltype(&TESForm::IsUnloadedFormID);
			static REL::Relocation<func_t> func{ REL::RelocationID(395229, 2193098) };  // VR: tested
			return func(a_formID);
		}

		/**
		 * Adds a_formID to the set of unloaded form IDs, under its lock.
		 */
		static void ReserveUnloadedFormID(TESFormID a_formID)
		{
			using func_t = decltype(&TESForm::ReserveUnloadedFormID);
			static REL::Relocation<func_t> func{ REL::RelocationID(63564, 2193096) };  // VR: tested
			return func(a_formID);
		}

		/**
		 * Takes a_formID out of the set of unloaded form IDs, under its lock.
		 */
		static void ReleaseUnloadedFormID(TESFormID a_formID)
		{
			using func_t = decltype(&TESForm::ReleaseUnloadedFormID);
			static REL::Relocation<func_t> func{ REL::VariantID(582008, 2193097, 0x159BE0) };  // VR: tested
			return func(a_formID);
		}

		/**
		 * The first file of the form's sourceFiles: the file that owns it.
		 */
		[[nodiscard]] TESFile* GetOwnerMaster() const
		{
			using func_t = decltype(&TESForm::GetOwnerMaster);
			static REL::Relocation<func_t> func{ REL::RelocationID(844793, 2193105) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes a chunk ID's four characters, low byte first, and a NUL into a_buffer; nothing when a_size is below 5.
		 */
		static void ChunkIDToString(CHUNK_ID a_chunkID, char* a_buffer, std::uint32_t a_size)
		{
			using func_t = decltype(&TESForm::ChunkIDToString);
			static REL::Relocation<func_t> func{ REL::RelocationID(910603, 2193109) };  // VR: tested
			return func(a_chunkID, a_buffer, a_size);
		}

		/**
		 * formFlags bit 30 for a weapon or an armor addon (WEAP, ARMA); false for any other form type.
		 */
		[[nodiscard]] bool GetHiResFirstPerson() const
		{
			using func_t = decltype(&TESForm::GetHiResFirstPerson);
			static REL::Relocation<func_t> func{ REL::RelocationID(1135193, 2193115) };  // VR: tested
			return func(this);
		}

		/**
		 * Runs InitializeDataComponent on each component the form's type has (a jump table by formType).
		 * TESDataHandler::ConstructObject calls it on a form it makes.
		 */
		void InitializeDataAllComponents()
		{
			using func_t = decltype(&TESForm::InitializeDataAllComponents);
			static REL::Relocation<func_t> func{ REL::RelocationID(933335, 2193071) };  // VR: tested
			return func(this);
		}

		/**
		 * Runs ClearDataComponent on each component the form's type has, then drops its sparse full name. On a live form
		 * it frees the data the components point at (a model's textures, what destruction does) and drops their links to other
		 * forms. What a component holds itself stays, as TESFullName's name, TESValueForm's value and TESWeightForm's weight:
		 * InitializeDataAllComponents empties those.
		 */
		void ClearDataAllComponents()
		{
			using func_t = decltype(&TESForm::ClearDataAllComponents);
			static REL::Relocation<func_t> func{ REL::RelocationID(41964, 2193074) };  // VR: tested
			return func(this);
		}

		/**
		 * Reads the open chunk of a_file (a record's DATA) and copies its first a_size bytes to a_data; what follows
		 * fills the form's value, health, weight and attack damage components where it has them.
		 */
		void LoadData(TESFile* a_file, void* a_data, std::uint16_t a_size)
		{
			using func_t = decltype(&TESForm::LoadData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1344469, 2193076) };  // VR: tested
			return func(this, a_file, a_data, a_size);
		}

		/**
		 * The bytes LoadData reads past its a_size: 4 for each of the value, health and weight components the form has
		 * (found by RTTI), 2 more with an attack damage component.
		 */
		[[nodiscard]] std::uint32_t GetDataSizeAdded() const
		{
			using func_t = decltype(&TESForm::GetDataSizeAdded);
			static REL::Relocation<func_t> func{ REL::VariantID(799100, 2193077, 0x159150) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes the set of unloaded form IDs (ReserveUnloadedFormID) to a save: its count (a variable-size value),
		 * then the IDs. BGSSaveLoadGlobalData::SaveGlobalData calls it.
		 */
		static void SaveGameUnloadedFormData(BGSSaveGameBuffer* a_buffer)
		{
			using func_t = decltype(&TESForm::SaveGameUnloadedFormData);
			static REL::Relocation<func_t> func{ REL::VariantID(1179587, 2193099, 0x159D50) };  // VR: tested
			return func(a_buffer);
		}

		/**
		 * Makes the form system's maps where they are missing; TESForm's constructor calls it.
		 */
		static void InitializeFormDataStructures()
		{
			using func_t = decltype(&TESForm::InitializeFormDataStructures);
			static REL::Relocation<func_t> func{ REL::RelocationID(1208907, 2193156) };  // VR: checked
			return func();
		}

		/**
		 * Frees the form system's maps; TESForm's destructor calls it when the last form is destroyed (the form count
		 * reaches 0). Calling it while forms are alive breaks the game.
		 */
		static void ReleaseFormDataStructures()
		{
			using func_t = decltype(&TESForm::ReleaseFormDataStructures);
			static REL::Relocation<func_t> func{ REL::RelocationID(783949, 2193153) };  // VR: tested
			return func();
		}

		/**
		* TESFile::LoadForm with this form: its form type, flags and ID from a_file's current record, and a_file as
		* its source. The form's chunks are read by its own load.
		*/
		void LoadForm(TESFile* a_file)
		{
			using func_t = decltype(&TESForm::LoadForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(759477, 2193140) };  // VR: tested
			return func(this, a_file);
		}

		/**
		* Reads the current chunk of a_file into the form's sound tag component (slot 46's), if it has one.
		*/
		void LoadSoundTagComponent(TESFile* a_file)
		{
			using func_t = decltype(&TESForm::LoadSoundTagComponent);
			static REL::Relocation<func_t> func{ REL::RelocationID(147778, 2193138) };  // VR: checked
			return func(this, a_file);
		}

		/**
		* Reads the form's script data from a_file's current chunk for the virtual machine.
		*/
		void LoadVMData(TESFile* a_file)
		{
			using func_t = decltype(&TESForm::LoadVMData);
			static REL::Relocation<func_t> func{ REL::RelocationID(707714, 2193137) };  // VR: checked
			return func(this, a_file);
		}

		/**
		 * Frees the form system's shared form buffer and nulls it.
		 */
		static void FreeFormBuffer()
		{
			using func_t = decltype(&TESForm::FreeFormBuffer);
			static REL::Relocation<func_t> func{ REL::RelocationID(742714, 2193157) };  // VR: tested
			return func();
		}

		/**
		 * Whether one of the form's flags for disabled and deleted is set. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] bool GetDisabledOrDeleted()
		{
			using func_t = decltype(&TESForm::GetDisabledOrDeleted);
			static REL::Relocation<func_t> func{ REL::RelocationID(395330, 0) };  // VR: tested
			return func(this);
		}

		// members
		TESFileContainer                         sourceFiles;      // 08
		std::uint32_t                            formFlags;        // 10
		TESFormID                                formID;           // 14
		std::uint16_t                            inGameFormFlags;  // 18
		REX::EnumSet<ENUM_FORM_ID, std::uint8_t> formType;         // 1A

		// f4sevr-port: named bits on `formFlags`. FO4-CommonLib exposes these via virtual
		// accessors (GetKnown, GetDelete, etc.) but the constants themselves were unnamed.
		// f4sevr SDK GameForms.h:459-463 names these five.
		enum FormFlags : std::uint32_t
		{
			kFormFlag_IsDeleted = 1u << 5,
			kFormFlag_PlayerKnows = 1u << 6,
			kFormFlag_Persistent = 1u << 10,
			kFormFlag_IsDisabled = 1u << 11,
			kFormFlag_NoHavok = 1u << 29,
		};
	};
	static_assert(sizeof(TESForm) == 0x20);

	class __declspec(novtable) BGSKeyword :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSKeyword };
		static constexpr auto VTABLE{ VTABLE::BGSKeyword };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kKYWD };

		[[nodiscard]] static uint16_t GetIndexForTypedKeyword(const BGSKeyword* a_keyword, KeywordType a_type)
		{
			assert(a_type < KeywordType::kTotal);
			const auto keywords = GetTypedKeywords();
			if (keywords) {
				const auto& arr = (*keywords)[std::to_underlying(a_type)];
				for (uint16_t i = 0; i < arr.size(); ++i) {
					if (arr[i] == a_keyword) {
						return i;
					}
				}
			}
			return 0xFFFF;
		}

		[[nodiscard]] static BGSKeyword* GetTypedKeywordByIndex(KeywordType a_type, std::uint16_t a_index)
		{
			assert(a_type < KeywordType::kTotal);
			const auto keywords = GetTypedKeywords();
			if (keywords) {
				const auto& arr = (*keywords)[std::to_underlying(a_type)];
				return a_index < arr.size() ? arr[a_index] : nullptr;
			} else {
				return nullptr;
			}
		}

		[[nodiscard]] static auto GetTypedKeywords()
			-> std::optional<std::span<BSTArray<BGSKeyword*>, std::to_underlying(KeywordType::kTotal)>>
		{
			static REL::Relocation<BSTArray<BGSKeyword*>(*)[std::to_underlying(KeywordType::kTotal)]> keywords{ REL::RelocationID(1095775, 2692038, 1095775, 4799330) };
			if (*keywords) {
				return { *keywords };
			} else {
				return std::nullopt;
			}
		}

		/**
		 * The index of a keyword among those of its type, 0xFFFF when it isn't one.
		 */
		[[nodiscard]] static std::uint16_t GetIndexForTypedKeyword(BGSKeyword* a_keyword, KeywordType a_type)
		{
			using func_t = std::uint16_t (*)(BGSKeyword*, KeywordType);
			static REL::Relocation<func_t> func{ REL::RelocationID(607433, 2206422) };  // VR: tested
			return func(a_keyword, a_type);
		}

		// members
		BSFixedString formEditorID;  // 20
	};
	static_assert(sizeof(BGSKeyword) == 0x28);

	class __declspec(novtable) BGSLocationRefType :
		public BGSKeyword  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSLocationRefType };
		static constexpr auto VTABLE{ VTABLE::BGSLocationRefType };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLCRT };
	};
	static_assert(sizeof(BGSLocationRefType) == 0x28);

	class __declspec(novtable) BGSAction :
		public BGSKeyword  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAction };
		static constexpr auto VTABLE{ VTABLE::BGSAction };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kAACT };

		// members
		std::uint32_t index;  // 28
	};
	static_assert(sizeof(BGSAction) == 0x30);

	class __declspec(novtable) BGSTransform :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSTransform };
		static constexpr auto VTABLE{ VTABLE::BGSTransform };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kTRNS };

		struct TransformData
		{
		public:
			// members
			NiPoint3 position;  // 00
			NiPoint3 rotation;  // 0C
			float    scale;     // 18
			float    minZoom;   // 1C
			float    maxZoom;   // 20
		};
		static_assert(sizeof(TransformData) == 0x24);

		// members
		TransformData data;  // 20
	};
	static_assert(sizeof(BGSTransform) == 0x48);

	class __declspec(novtable) BGSMenuIcon :
		public TESForm,  // 00
		public TESIcon   // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMenuIcon };
		static constexpr auto VTABLE{ VTABLE::BGSMenuIcon };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMICN };
	};
	static_assert(sizeof(BGSMenuIcon) == 0x30);

	class __declspec(novtable) TESGlobal :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESGlobal };
		static constexpr auto VTABLE{ VTABLE::TESGlobal };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kGLOB };

		[[nodiscard]] float GetValue() const noexcept { return value; }

		// members
		BSStringT<char> formEditorID;  // 20
		float           value;         // 30
	};
	static_assert(sizeof(TESGlobal) == 0x38);

	class __declspec(novtable) BGSDamageType :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSDamageType };
		static constexpr auto VTABLE{ VTABLE::BGSDamageType };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kDMGT };

		struct Data
		{
		public:
			// members
			ActorValueInfo* resistance;  // 00
			MagicItem*      spell;       // 08
		};
		static_assert(sizeof(Data) == 0x10);

		// members
		Data data;  // 20
	};
	static_assert(sizeof(BGSDamageType) == 0x30);

	struct CLASS_DATA
	{
	public:
		// members
		std::int32_t serviceFlags;     // 0
		float        bleedoutDefault;  // 4
	};
	static_assert(sizeof(CLASS_DATA) == 0x8);

	class __declspec(novtable) TESClass :
		public TESForm,          // 00
		public TESFullName,      // 20
		public TESDescription,   // 30
		public TESTexture,       // 48
		public BGSPropertySheet  // 58
	{
	public:
		static constexpr auto RTTI{ RTTI::TESClass };
		static constexpr auto VTABLE{ VTABLE::TESClass };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCLAS };

		// members
		CLASS_DATA data;  // 68
	};
	static_assert(sizeof(TESClass) == 0x70);

	class __declspec(novtable) TESEyes :
		public TESForm,      // 00
		public TESFullName,  // 20
		public TESTexture    // 30
	{
	public:
		static constexpr auto RTTI{ RTTI::TESEyes };
		static constexpr auto VTABLE{ VTABLE::TESEyes };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kEYES };

		// the record's DATA flags
		enum class Flags : std::int8_t
		{
			kPlayable = 1 << 0,
			kNotMale = 1 << 1,
			kNotFemale = 1 << 2
		};

		// members
		std::int8_t flags;  // 40
	};
	static_assert(sizeof(TESEyes) == 0x48);

	class __declspec(novtable) EffectSetting :
		public TESForm,               // 000
		public TESFullName,           // 020
		public BGSMenuDisplayObject,  // 030
		public BGSKeywordForm         // 040
	{
	public:
		static constexpr auto RTTI{ RTTI::EffectSetting };
		static constexpr auto VTABLE{ VTABLE::EffectSetting };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMGEF };

		using FilterValidationFunction_t = bool(EffectSetting*, void*);

		struct EffectSettingData
		{
		public:
			enum class Flag
			{
				kNone = 0,
				kHostile = 1 << 0,
				kRecover = 1 << 1,
				kDetrimental = 1 << 2,
				kSnapToNavMesh = 1 << 3,
				kNoHitEvent = 1 << 4,
				kDispelWithKeywords = 1 << 8,
				kNoDuration = 1 << 9,
				kNoMagnitude = 1 << 10,
				kNoArea = 1 << 11,
				kFXPersist = 1 << 12,
				kGoryVisuals = 1 << 14,
				kHideInUI = 1 << 15,
				kNoRecast = 1 << 17,
				kPowerAffectsMagnitude = 1 << 21,
				kPowerAffectsDuration = 1 << 22,
				kPainless = 1 << 26,
				kNoHitEffect = 1 << 27,
				kNoDeathDispel = 1 << 28
			};

			// members
			REX::EnumSet<Flag, std::uint32_t>                         flags;                  // 000
			float                                                     baseCost;               // 004
			TESForm*                                                  associatedForm;         // 008
			ActorValueInfo*                                           associatedSkill;        // 010
			ActorValueInfo*                                           resistVariable;         // 018
			std::int16_t                                              numCounterEffects;      // 020
			TESObjectLIGH*                                            light;                  // 028
			float                                                     taperWeight;            // 030
			TESEffectShader*                                          effectShader;           // 038
			TESEffectShader*                                          enchantEffect;          // 040
			std::int32_t                                              minimumSkill;           // 048
			std::int32_t                                              spellmakingArea;        // 04C
			float                                                     spellmakingChargeTime;  // 050
			float                                                     taperCurve;             // 054
			float                                                     taperDuration;          // 058
			float                                                     secondaryAVWeight;      // 05C
			REX::EnumSet<EffectArchetypes::ArchetypeID, std::int32_t> archetype;              // 060
			ActorValueInfo*                                           primaryAV;              // 068
			BGSProjectile*                                            projectileBase;         // 070
			BGSExplosion*                                             explosion;              // 078
			REX::EnumSet<MagicSystem::CastingType, std::int32_t>      castingType;            // 080
			REX::EnumSet<MagicSystem::Delivery, std::int32_t>         delivery;               // 084
			ActorValueInfo*                                           secondaryAV;            // 088
			BGSArtObject*                                             castingArt;             // 090
			BGSArtObject*                                             hitEffectArt;           // 098
			BGSImpactDataSet*                                         impactDataSet;          // 0A0
			float                                                     skillUsageMult;         // 0A8
			BGSDualCastData*                                          dualCastData;           // 0B0
			float                                                     dualCastScale;          // 0B8
			BGSArtObject*                                             enchantEffectArt;       // 0C0
			BGSReferenceEffect*                                       hitVisuals;             // 0C8
			BGSReferenceEffect*                                       enchantVisuals;         // 0D0
			SpellItem*                                                equipAbility;           // 0D8
			TESImageSpaceModifier*                                    imageSpaceMod;          // 0E0
			BGSPerk*                                                  perk;                   // 0E8
			REX::EnumSet<SOUND_LEVEL, std::int32_t>                   castingSoundLevel;      // 0F0
			float                                                     aiScore;                // 0F4
			float                                                     aiDelayTime;            // 0F8
		};
		static_assert(sizeof(EffectSettingData) == 0x100);

		struct SoundPair
		{
		public:
			// members
			REX::EnumSet<MagicSystem::SoundID, std::int32_t> id;     // 00
			BGSSoundDescriptorForm*                          sound;  // 08
		};
		static_assert(sizeof(SoundPair) == 0x10);

		/**
		 * Whether a dual cast's hit art has a scale of its own: the effect's dual cast data has a hit art and doesn't take the
		 * hit effect's scale over (its flag 0x1). Without that, dualCastScale scales a dual cast's hit art.
		 */
		[[nodiscard]] bool IsHitEffectArtScaleOverridden()
		{
			using func_t = decltype(&EffectSetting::IsHitEffectArtScaleOverridden);
			static REL::Relocation<func_t> func{ REL::RelocationID(67989, 2189654) };  // VR: tested
			return func(this);
		}

		// members
		FilterValidationFunction_t*        filterValidationFunction;   // 060
		void*                              filterValidationItem;       // 068
		EffectSettingData                  data;                       // 070
		BSSimpleList<EffectSetting*>       counterEffects;             // 170
		BSTArray<EffectSetting::SoundPair> effectSounds;               // 180
		BGSLocalizedString                 magicItemDescription;       // 198
		std::int32_t                       effectLoadedCount;          // 1A0
		std::int32_t                       associatedItemLoadedCount;  // 1A4
		TESCondition                       conditions;                 // 1A8
	};
	static_assert(sizeof(EffectSetting) == 0x1B0);

	struct TEXTURE_HAVOK_DATA
	{
	public:
		// members
		std::int8_t friction;     // 0
		std::int8_t restitution;  // 1
	};
	static_assert(sizeof(TEXTURE_HAVOK_DATA) == 0x2);

	class __declspec(novtable) TESLandTexture :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESLandTexture };
		static constexpr auto VTABLE{ VTABLE::TESLandTexture };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLTEX };

		// members
		BGSTextureSet*          textureSet;          // 20
		TEXTURE_HAVOK_DATA      havokData;           // 28
		BGSMaterialType*        materialType;        // 30
		std::int8_t             specularExponent;    // 38
		std::int32_t            shaderTextureIndex;  // 3C
		BSSimpleList<TESGrass*> textureGrassList;    // 40
	};
	static_assert(sizeof(TESLandTexture) == 0x50);

	class __declspec(novtable) TESWeather :
		public TESForm  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWeather };
		static constexpr auto VTABLE{ VTABLE::TESWeather };
		struct SkyStaticFunctor;
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kWTHR };

		// The second index of the color data
		enum class ColorTime
		{
			kSunrise = 0x0,
			kDay = 0x1,
			kSunset = 0x2,
			kNight = 0x3,
			kEarlySunrise = 0x4,
			kLateSunrise = 0x5,
			kEarlySunset = 0x6,
			kLateSunset = 0x7,
			kCount = 0x8
		};

		// The places in weatherData
		enum class WeatherData
		{
			kWindSpeed = 0x0,
			kCloudSpeedY = 0x1,
			kCloudSpeedX = 0x2,
			kTransDelta = 0x3,
			kSunGlare = 0x4,
			kSunDamage = 0x5,
			kBeginPrecip = 0x6,
			kEndPrecip = 0x7,
			kBeginThunder = 0x8,
			kEndThunder = 0x9,
			kThunderFreq = 0xA,
			kFlags = 0xB,
			kLightningR = 0xC,
			kLightningG = 0xD,
			kLightningB = 0xE,
			kBeginEffect = 0xF,
			kEndEffect = 0x10,
			kWindDir = 0x11,
			kWindDirRange = 0x12,
			kWindTurbulence = 0x13,
			kCount = 0x14
		};

		// The bits of weatherData[kFlags]
		enum class WeatherDataFlags
		{
			kPleasant = 0x1,
			kCloudy = 0x2,
			kRainy = 0x4,
			kSnow = 0x8,
			kPermAurora = 0x10,
			kAuroraFollowsSun = 0x20,
			kRainOcclusion = 0x40,
			kHudRain = 0x80
		};

		enum class SpellContext
		{
			kApplyOnLightning,
			kApplyWhenActive
		};

		enum class SoundType
		{
			kDefault,
			kPrecipitation,
			kWind,
			kThunder
		};

		struct SpellData
		{
		public:
			// members
			MagicItem* spell;      // 00
			float      threshold;  // 08
		};
		static_assert(sizeof(SpellData) == 0x10);

		struct WeatherSound
		{
		public:
			F4_HEAP_REDEFINE_NEW(WeatherSound);

			// members
			BGSSoundDescriptorForm*               soundForm;  // 00
			REX::EnumSet<SoundType, std::int32_t> type;       // 08
		};
		static_assert(sizeof(WeatherSound) == 0x10);

		struct WeatherSoundList :
			public BSSimpleList<WeatherSound*>
		{
		public:
		};
		static_assert(sizeof(WeatherSoundList) == 0x10);

		// members
		REX::EnumSet<SpellContext, std::int32_t> context;                              // 020
		TESTexture1024                           cloudTexture[32];                     // 028
		std::int8_t                              cloudLayerSpeedY[32];                 // 228
		std::int8_t                              cloudLayerSpeedX[32];                 // 248
		std::uint32_t                            cloudColorData[32][8];                // 268
		float                                    cloudAlpha[32][8];                    // 668
		std::uint32_t                            cloudLayerDisabledBits;               // A68
		std::int8_t                              weatherData[20];                      // A6C
		float                                    fogData[18];                          // A80
		std::uint32_t                            colorData[19][8];                     // AC8
		float                                    fogColorScales[4][8];                 // D28
		SpellData                                weatherSpellData[2];                  // DA8
		WeatherSoundList                         soundList;                            // DC8
		BSTArray<TESObjectSTAT*>                 skyStatics;                           // DD8
		std::uint32_t                            numCloudLayers;                       // DF0
		TESImageSpace*                           imageSpace[8];                        // DF8
		BGSGodRays*                              godRays[8];                           // E38
		BGSDirectionalAmbientLightingColors      directionalAmbientLightingColors[8];  // E78
		TESModel                                 aurora;                               // F78
		BGSLensFlare*                            sunGlareLensFlare;                    // FA8
		float                                    volatilityMult;                       // FB0
		float                                    visibilityMult;                       // FB4
		BGSShaderParticleGeometryData*           precipitationData;                    // FB8
		BGSReferenceEffect*                      referenceEffect;                      // FC0
	};
	static_assert(sizeof(TESWeather) == 0xFC8);

	struct WeatherEntry
	{
	public:
		F4_HEAP_REDEFINE_NEW(WeatherEntry);

		// members
		TESWeather*   weather;    // 00
		std::uint32_t chance;     // 08
		TESGlobal*    chanceVar;  // 10
	};
	static_assert(sizeof(WeatherEntry) == 0x18);

	class TESWeatherList :
		BSSimpleList<WeatherEntry*>
	{
	public:
	};
	static_assert(sizeof(TESWeatherList) == 0x10);

	class __declspec(novtable) TESClimate :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESClimate };
		static constexpr auto VTABLE{ VTABLE::TESClimate };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCLMT };

		// The places in data after the times of TransTime
		enum class MiscData
		{
			kVolatility = 0x4,
			kMoonData = 0x5,
			kNumSliders = 0x6
		};

		// The places in skyObjects
		enum class TextureType
		{
			kSun = 0x0,
			kGlare = 0x1,
			kCount = 0x2
		};

		// The places in data of the times
		enum class TransTime
		{
			kSunriseBegin = 0x0,
			kSunriseEnd = 0x1,
			kSunsetBegin = 0x2,
			kSunsetEnd = 0x3,
			kCount = 0x4
		};

		// members
		TESModel       nightSky;       // 20
		TESWeatherList weatherList;    // 50
		TESTexture     skyObjects[2];  // 60
		std::int8_t    data[6];        // 80
	};
	static_assert(sizeof(TESClimate) == 0x88);

	class __declspec(novtable) BGSShaderParticleGeometryData :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSShaderParticleGeometryData };
		static constexpr auto VTABLE{ VTABLE::BGSShaderParticleGeometryData };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSPGD };

		// the places in data
		enum class DATA_ID : std::uint32_t
		{
			kGravityVelocity = 0,
			kRotationVelocity = 1,
			kParticleSizeX = 2,
			kParticleSizeY = 3,
			kCenterOffsetMin = 4,
			kCenterOffsetMax = 5,
			kInitialRotationRange = 6,
			kNumSubtexturesX = 7,  // u
			kNumSubtexturesY = 8,  // u
			kType = 9,             // u - 0 rain, 1 snow
			kBoxSize = 10,         // u
			kParticleDensity = 11
		};

		/**
		 * Makes the geometry of this rain or snow, its emitter (BSParticleShaderRainEmitter or BSParticleShaderSnowEmitter) in its shader
		 * property. The angle is in radians.
		 */
		void CreateShaderGeometry(float a_windSpeed, float a_windAngle, NiPointer<BSGeometry>& a_geometry)
		{
			using func_t = decltype(&BGSShaderParticleGeometryData::CreateShaderGeometry);
			static REL::Relocation<func_t> func{ REL::RelocationID(1333148, 2199831) };  // VR: tested
			return func(this, a_windSpeed, a_windAngle, a_geometry);
		}

		/**
		 * Moves the particles of CreateShaderGeometry on by a_delta seconds, around the camera. a_boxSize is the emitter's
		 * envCubeSize; FLT_MAX for the wind keeps the one it has.
		 */
		static void UpdateShaderGeometry(BSGeometry* a_geometry, NiCamera* a_camera, float a_delta, float a_boxSize, float a_density, float a_windSpeed, float a_windAngle)
		{
			using func_t = decltype(&BGSShaderParticleGeometryData::UpdateShaderGeometry);
			static REL::Relocation<func_t> func{ REL::RelocationID(664025, 2199832) };  // VR: tested
			return func(a_geometry, a_camera, a_delta, a_boxSize, a_density, a_windSpeed, a_windAngle);
		}

		// members
		BSTArray<SETTING_VALUE> data;             // 20
		TESTexture              particleTexture;  // 38
		BSFixedString           materialName;     // 48
	};
	static_assert(sizeof(BGSShaderParticleGeometryData) == 0x50);

	class __declspec(novtable) BGSReferenceEffect :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSReferenceEffect };
		static constexpr auto VTABLE{ VTABLE::BGSReferenceEffect };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kRFCT };

		enum class Flag
		{
			kNone = 0,
			kFaceTarget = 1 << 0,
			kAttachToCamera = 1 << 1,
			kInheritRotation = 1 << 2
		};

		struct Data
		{
		public:
			// members
			BGSArtObject*                     artObject;     // 00
			TESEffectShader*                  effectShader;  // 08
			REX::EnumSet<Flag, std::uint32_t> flags;         // 10
		};
		static_assert(sizeof(Data) == 0x18);

		// members
		Data data;  // 20
	};
	static_assert(sizeof(BGSReferenceEffect) == 0x38);

	enum class REGION_DATA_ID : std::uint32_t
	{
		kNone = 0,
		kGeneralID = 1,
		kObjectsID = 2,
		kWeatherID = 3,
		kMapID = 4,
		kLandscapeID = 5,
		kGrassID = 6,
		kSoundID = 7,

		kTotal = 8
	};

	// The head of a region's data in its record
	struct REGION_DATA_BASE
	{
	public:
		// members
		REGION_DATA_ID dataTypeID;  // 0
		bool           override;    // 4
		std::uint8_t   priority;    // 5
	};
	static_assert(sizeof(REGION_DATA_BASE) == 0x8);

	// One kind of data of a region: its weathers, sounds, grass...
	class __declspec(novtable) TESRegionData
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionData };
		static constexpr auto VTABLE{ VTABLE::TESRegionData };

		virtual ~TESRegionData();  // 00

		// add
		virtual bool           LoadRegionData(REGION_DATA_BASE* a_data);                                         // 01
		virtual void           Initialize(TESRegion* a_region);                                                  // 02
		virtual REGION_DATA_ID GetID() = 0;                                                                      // 03
		virtual TESRegionData* Copy() = 0;                                                                       // 04
		virtual TESRegionData* Blend(TESRegionData* a_regionData) = 0;                                           // 05
		virtual void           BlendInto(const TESRegionData* a_regionData, std::uint32_t a_totalBlending) = 0;  // 06
		virtual bool           Validate() = 0;                                                                   // 07

		// members
		bool         override;  // 08
		bool         ignore;    // 09
		std::uint8_t priority;  // 0A
	};
	static_assert(sizeof(TESRegionData) == 0x10);

	class TESRegionPoint
	{
	public:
		// members
		NiPoint2 point;  // 0
	};
	static_assert(sizeof(TESRegionPoint) == 0x8);

	/**
	 * A region's data, one TESRegionData per kind.
	 */
	class TESRegionDataList
	{
	public:
		/**
		 * The region's data of one kind; null when it has none. A null list works too.
		 */
		[[nodiscard]] TESRegionData* Find(REGION_DATA_ID a_id) const
		{
			using func_t = decltype(&TESRegionDataList::Find);
			static REL::Relocation<func_t> func{ REL::RelocationID(657534, 2196228) };  // VR: tested
			return func(this, a_id);
		}

		// members
		BSSimpleList<TESRegionData*> data;      // 00
		bool                         ownsData;  // 10
	};
	static_assert(sizeof(TESRegionDataList) == 0x18);

	/**
	 * One outline of a region, a closed polygon in world units.
	 */
	class TESRegionPointList
	{
	public:
		/**
		 * Whether a world position is inside the outline; false with fewer than three points.
		 */
		[[nodiscard]] bool IsInsideRegion(const TESRegionPoint* a_point) const
		{
			using func_t = decltype(&TESRegionPointList::IsInsideRegion);
			static REL::Relocation<func_t> func{ REL::RelocationID(708775, 2196424) };  // VR: tested
			return func(this, a_point);
		}

		// members
		BSSimpleList<TESRegionPoint*> points;               // 00
		void*                         lastScale;            // 10 - the last point GetScaleBasedOnLocation answered
		bool                          ownsPoints;           // 18
		float                         minX;                 // 1C
		float                         minY;                 // 20
		float                         maxX;                 // 24
		float                         maxY;                 // 28
		std::uint32_t                 distanceInsideAtMax;  // 2C
		std::uint32_t                 pointCount;           // 30
	};
	static_assert(sizeof(TESRegionPointList) == 0x38);

	class __declspec(novtable) TESRegion :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegion };
		static constexpr auto VTABLE{ VTABLE::TESRegion };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kREGN };

		// add
		virtual bool Validate();  // 49

		// members
		TESRegionDataList*                 dataList;             // 20
		BSSimpleList<TESRegionPointList*>* pointLists;           // 28
		TESWorldSpace*                     worldSpace;           // 30
		TESWeather*                        currentWeather;       // 38
		NiColor                            emittanceColor;       // 40
		float                              lodDistanceModifier;  // 4C
		float                              occlusionAccuracy;    // 50
	};
	static_assert(sizeof(TESRegion) == 0x58);

	struct LOADED_CELL_DATA
	{
	public:
		struct AnimatedRefObject
		{
		public:
			// members
			ObjectRefHandle handle;         // 0
			std::int32_t    numSkipFrames;  // 4
		};
		static_assert(sizeof(AnimatedRefObject) == 0x8);

		// members
		BSTHashMap<ObjectRefHandle, TESForm*>                    emittanceSourceRefMap;      // 000
		BSTHashMap<ObjectRefHandle, NiNode*>                     emittanceLightRefMap;       // 030
		BSTHashMap<ObjectRefHandle, NiPointer<BSMultiBoundNode>> multiboundRefMap;           // 060
		BSTHashMap<BSMultiBoundNode*, ObjectRefHandle>           refMultiboundMap;           // 090
		BSTArray<NiPointer<NiNode>>                              preCombined;                // 0C0
		BSTArray<NiPointer<NiNode>>                              attachedTransitionCells;    // 0D8
		BSTArray<AnimatedRefObject>                              animatedRefs;               // 0F0
		BSTArray<ObjectRefHandle>                                flickeringLights;           // 108
		BSTArray<ObjectRefHandle>                                movingRefs;                 // 120
		BSTArray<ObjectRefHandle>                                decalRefs;                  // 138
		BSTArray<ObjectRefHandle>                                skyActors;                  // 150
		BSTArray<ObjectRefHandle>                                flightAvoidAreas;           // 168
		BSReadWriteLock                                          waterLock;                  // 180
		BGSCombinedCellGeometryDB::DataEntry*                    combinedGeometry;           // 188
		NiPointer<QueuedFile>                                    combinedGeometryTask;       // 190
		BSSimpleList<ObjectRefHandle>                            activatingRefs;             // 198
		BSSimpleList<ObjectRefHandle>                            waterRefs;                  // 1A8
		NiPointer<BSPortalGraph>                                 portalGraph;                // 1B8
		NiPointer<NiNode>                                        cell3D;                     // 1C0
		NiPointer<NiNode>                                        lightMarkerNode;            // 1C8
		NiPointer<NiNode>                                        soundMarkerNode;            // 1D0
		NiPointer<NiNode>                                        multiBoundNode;             // 1D8
		NiPointer<NiNode>                                        combinedObjects;            // 1E0
		NiPointer<NiNode>                                        combinedStaticCollision;    // 1E8
		BGSEncounterZone*                                        encounterZone;              // 1F0
		std::size_t                                              visibleDistantFadeInTime;   // 1F8
		std::int32_t                                             criticalQueuedRefCount;     // 200
		std::int32_t                                             queuedRefCount;             // 204
		std::int32_t                                             queuedDistantRefCount;      // 208
		std::uint32_t                                            refsAttachedDelay;          // 20C
		BSTAtomicValue<std::uint32_t>                            combinedObjectsAttached;    // 210
		bool                                                     decalsQueued;               // 214
		bool                                                     refsFullyLoaded;            // 215
		bool                                                     combinedObjectsRegistered;  // 216
		bool                                                     grassIsShown;               // 217
	};
	static_assert(sizeof(LOADED_CELL_DATA) == 0x218);

	struct EXTERIOR_DATA
	{
	public:
		// The quarters of the land that are hidden; the same four bits above them are the quarters with no land at all.
		enum class LandHideFlag : std::uint8_t
		{
			kNone = 0,
			kQuad1 = 1 << 0,
			kQuad2 = 1 << 1,
			kQuad3 = 1 << 2,
			kQuad4 = 1 << 3
		};

		// members
		std::int32_t                             cellX;          // 00
		std::int32_t                             cellY;          // 04
		std::uint8_t*                            maxHeightData;  // 08
		BGSTerrainVisibilityData*                lodVisData;     // 10
		float                                    maxHeight;      // 18
		float                                    worldX;         // 1C - the cell's corner, its lowest x and y
		float                                    worldY;         // 20
		REX::EnumSet<LandHideFlag, std::uint8_t> landHideFlags;  // 24
	};
	static_assert(sizeof(EXTERIOR_DATA) == 0x28);

	class __declspec(novtable) TESObjectCELL :
		public TESForm,     // 00
		public TESFullName  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectCELL };
		static constexpr auto VTABLE{ VTABLE::TESObjectCELL };
		struct IDecalRefFunctor;
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCELL };

		enum class CELL_STATE
		{
			kNotLoaded,
			kUnloading,
			kLoadingData,
			kLoading,
			kLoaded,
			kDetaching,
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
			// FO4VR has no attach queued state, so there kAttaching is 6 and kAttached 7, and the cross build's values
			// are flat's. Read from the writes and compares of cellState (byte 0x44): flat 1.10.163, 1.10.984 and
			// 1.11.240 write 0 to 8 and compare with 8 some 200 times; Fallout4VR.exe writes 0 to 7 and compares with 7
			// as often, the code that writes 7 and 8 on flat (0x3B1B6E, 0x3B9C6A) writing 6 and 7 on VR (0x39823E,
			// 0x3A033A), and flat's one write of 6 (0x1D354D) has no match there.
			kAttachQueued,
#endif
			kAttaching,
			kAttached
		};

		enum class Flag
		{
			kInterior = 1u << 0,
			kHasWater = 1u << 1,
			kWarnToLeave = 1u << 9,
		};

		// The children of the cell's 3D (GetChildNode)
		enum class CELLNODE
		{
			kActor = 0,
			kMarker = 1,
			kLand = 2,
			kStatic = 3,
			kDynamic = 4,
			kOcclusionPlane = 5,
			kPortal = 6,
			kMultibound = 7,
			kCollision = 8,
			kSmallObjects = 9,
			kLightMarker = 10,
			kSoundMarker = 11
		};

		enum class CELL_CULL_NODE
		{
			kActor = 0,
			kMarker = 1,
			kLand = 2,
			kStatic = 3,
			kDynamic = 4,
			kOcclusionPlane = 5,
			kPortal = 6,
			kMultibound = 7,
			kCollision = 8,
			kLightMarker = 9,
			kSoundMarker = 10,
			kWater = 11
		};

		enum class MARKERNODECHILD
		{
			kLightMarker = 0,
			kSoundMarker = 1
		};

		// What a quarter of the land is: shown, hidden by the cell, or not there
		enum class QUAD_HIDE_STATE
		{
			kNormal = 0,
			kCulled = 1,
			kMissing = 2
		};

		// What rendering the cell costs, as the engine's render test counts it
		struct RENDER_DATA
		{
		public:
			// members
			std::uint32_t geometryCount;       // 00
			std::uint32_t triangleCount;       // 04
			std::uint32_t newRenderPassCount;  // 08
			std::uint32_t activeLights;        // 0C
			std::uint64_t totalTime;           // 10
			std::uint32_t accumulateTime;      // 18
		};
		static_assert(sizeof(RENDER_DATA) == 0x20);

		void AttachReference3D(TESObjectREFR* a_ref, bool a_unk1, bool a_queueAttach)
		{
			using func_t = decltype(&TESObjectCELL::AttachReference3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(125567, 2200620) };  // VR: checked
			return func(this, a_ref, a_unk1, a_queueAttach);
		}

		[[nodiscard]] bhkWorld* GetbhkWorld() const
		{
			using func_t = decltype(&TESObjectCELL::GetbhkWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(1326073, 2200260) };  // VR: tested
			return func(this);
		}

		// The land height under the point, into a_height; false where the cell has no land there.
		bool GetLandHeight(const NiPoint3& a_point, float& a_height)
		{
			using func_t = decltype(&TESObjectCELL::GetLandHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(953304, 2200264) };  // VR: checked
			return func(this, a_point, a_height);
		}

		[[nodiscard]] bool GetCantWaitHere()
		{
			using func_t = decltype(&TESObjectCELL::GetCantWaitHere);
			static REL::Relocation<func_t> func{ REL::RelocationID(376940, 2200287) };
			return func(this);
		}

		[[nodiscard]] std::int32_t GetDataX()
		{
			using func_t = decltype(&TESObjectCELL::GetDataX);
			static REL::Relocation<func_t> func{ REL::RelocationID(445210, 2200213) };
			return func(this);
		}

		[[nodiscard]] std::int32_t GetDataY()
		{
			using func_t = decltype(&TESObjectCELL::GetDataY);
			static REL::Relocation<func_t> func{ REL::RelocationID(1322816, 2200214) };
			return func(this);
		}

		/**
		 * The exterior cell's grid coordinates; 0 and 0 for an interior cell or one without its exterior data.
		 */
		void GetDataXandY(std::int32_t& a_x, std::int32_t& a_y)
		{
			using func_t = decltype(&TESObjectCELL::GetDataXandY);
			static REL::Relocation<func_t> func{ REL::RelocationID(618356, 2200215) };  // VR: tested
			return func(this, a_x, a_y);
		}

		[[nodiscard]] BGSEncounterZone* GetEncounterZone() const
		{
			using func_t = decltype(&TESObjectCELL::GetEncounterZone);
			static REL::Relocation<func_t> func{ REL::RelocationID(1414637, 2200242) };
			return func(this);
		}

		[[nodiscard]] BGSLocation* GetLocation() const
		{
			using func_t = decltype(&TESObjectCELL::GetLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(868663, 2200179) };
			return func(this);
		}

		[[nodiscard]] TESForm* GetOwner()
		{
			using func_t = decltype(&TESObjectCELL::GetOwner);
			static REL::Relocation<func_t> func{ REL::RelocationID(910422, 2200236) };
			return func(this);
		}

		[[nodiscard]] TESRegionList* GetRegionList(bool a_createIfMissing)
		{
			using func_t = decltype(&TESObjectCELL::GetRegionList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1565031, 2200265) };
			return func(this, a_createIfMissing);
		}

		/**
		 * The worldspace of an exterior cell; null for an interior.
		 */
		[[nodiscard]] TESWorldSpace* GetWorldSpace() const
		{
			using func_t = decltype(&TESObjectCELL::GetWorldSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(968674, 2199522) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] NiAVObject* Pick(bhkPickData& pd)
		{
			using func_t = decltype(&TESObjectCELL::Pick);
			static REL::Relocation<func_t> func{ REL::RelocationID(434717, 2200263) };
			return func(this, pd);
		}

		// That child of the cell's 3D, null while the cell has none.
		[[nodiscard]] NiNode* GetChildNode(CELLNODE a_node)
		{
			using func_t = decltype(&TESObjectCELL::GetChildNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(567239, 2200115) };  // VR: tested
			return func(this, a_node);
		}

		// The height of the water at a_point, into a_height: the cell's, or a placed water's, whose reference a_waterRef gets if
		// it isn't null. False, and -FLT_MAX, where there is none.
		bool GetWaterHeight(const NiPoint3& a_point, float& a_height, ObjectRefHandle* a_waterRef)
		{
			using func_t = decltype(&TESObjectCELL::GetWaterHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(486913, 2200268) };  // VR: tested
			return func(this, a_point, a_height, a_waterRef);
		}

		/**
		 * Puts a_ref in the cell: sets its parent cell and adds it to the cell's reference list (and, for a loaded
		 * cell, its 3D). Does nothing for a null reference or one without a base object. a_onTop goes on to
		 * AttachReference3D.
		 */
		void AddReference(TESObjectREFR* a_ref, bool a_onTop)
		{
			using func_t = void (TESObjectCELL::*)(TESObjectREFR*, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(128520, 2200618) };  // VR: tested
			return func(this, a_ref, a_onTop);
		}

		/**
		 * AddReference with the reference behind a_ref; nothing for a handle that no longer resolves.
		 */
		void AddReference(const ObjectRefHandle& a_ref, bool a_onTop)
		{
			using func_t = void (TESObjectCELL::*)(const ObjectRefHandle&, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(923409, 2200619) };  // VR: tested
			return func(this, a_ref, a_onTop);
		}

		// Takes the reference out of the cell's lists and clears its parent cell. In a persistent cell it takes off the
		// ExtraPersistentCell instead, and the parent cell stays. The reference's 3D stays where it is.
		void RemoveReference(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESObjectCELL::RemoveReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(650855, 2200299) };  // VR: tested
			return func(this, a_ref);
		}

		// Hides or shows the cell's multibound markers.
		void SetCullCellMarkers(bool a_cull)
		{
			using func_t = decltype(&TESObjectCELL::SetCullCellMarkers);
			static REL::Relocation<func_t> func{ REL::VariantID(172461, 2192259, 0x1014D0) };  // VR: tested
			return func(this, a_cull);
		}

		void UpdateAllDecals()
		{
			using func_t = decltype(&TESObjectCELL::UpdateAllDecals);
			static REL::Relocation<func_t> func{ REL::VariantID(283071, 2200643, 0x3CA8B0) };  // VR: checked
			return func(this);
		}

		// Finishes the cell's load once none of its references is queued any more.
		void UpdateAllRefsLoaded()
		{
			using func_t = decltype(&TESObjectCELL::UpdateAllRefsLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(374552, 2200415) };  // VR: tested
			return func(this);
		}

		// Locks the cell's references against changes from other threads while they are walked, as the game does
		// (TESObjectCELL::AddMapMarkersToList); each call is paired with CellRefLockLeave.
		void CellRefLockEnter()
		{
			using func_t = decltype(&TESObjectCELL::CellRefLockEnter);
			static REL::Relocation<func_t> func{ REL::RelocationID(863785, 2200453) };  // VR: tested
			return func(this);
		}

		void CellRefLockLeave()
		{
			using func_t = decltype(&TESObjectCELL::CellRefLockLeave);
			static REL::Relocation<func_t> func{ REL::RelocationID(504673, 2200454) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] TESWaterForm* GetWaterType() const noexcept;
		[[nodiscard]] bool          HasWater() const noexcept { return cellFlags.all(Flag::kHasWater); }

		// Whether the cell is in the loaded world. FO4VR's states are one lower from kAttaching on.
		[[nodiscard]] bool IsAttached() const noexcept { return cellState.underlying() == (REL::Module::IsVR() ? 7 : 8); }

		// The exterior data, with the cell's place in the grid; null for an interior.
		[[nodiscard]] EXTERIOR_DATA* GetCoordinates() const noexcept { return IsExterior() ? cellDataExterior : nullptr; }

		BSContainer::ForEachResult ForEachReference(const std::function<BSContainer::ForEachResult(TESObjectREFR*)>& a_callback);
		BSContainer::ForEachResult ForEachReferenceInRange(const NiPoint3& a_origin, float a_radius, const std::function<BSContainer::ForEachResult(TESObjectREFR*)>& a_callback);

		[[nodiscard]] bool IsExterior() const noexcept { return !IsInterior(); }
		[[nodiscard]] bool IsInterior() const noexcept { return cellFlags.all(Flag::kInterior); }

		// One record of the render test's failure file: a 0x70-byte record of the engine's, not laid out here.
		struct RENDER_FAILURE_DATA;

		/**
		 * Makes the queued attach system's arrays once; a later call finds them made and does nothing.
		 */
		static void InitQueuedAttachSystem()
		{
			using func_t = decltype(&TESObjectCELL::InitQueuedAttachSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(194828, 2200660) };  // VR: tested
			return func();
		}

		/**
		 * Reads the render test's failure file: past its header line, one record per line (cell form ID, position,
		 * angles in degrees, five numbers), each appended to a_list. Nothing for a null file or list.
		 */
		static void LoadRenderFailureData(BSFile* a_file, BSSimpleList<RENDER_FAILURE_DATA*>* a_list)
		{
			using func_t = decltype(&TESObjectCELL::LoadRenderFailureData);
			static REL::Relocation<func_t> func{ REL::VariantID(337701, 2200394, 0x3A5EC0) };  // VR: tested
			return func(a_file, a_list);
		}

		/**
		 * The frame's step of the cell's animated references (its loaded data's), with the frame's parameters.
		 * Nothing unless the cell is attached. RunAnimationsParams isn't declared.
		 */
		void RunAnimations(RunAnimationsParams& a_params)
		{
			using func_t = decltype(&TESObjectCELL::RunAnimations);
			static REL::Relocation<func_t> func{ REL::RelocationID(1362341, 2200174) };  // VR: checked
			return func(this, a_params);
		}

		/**
		 * The frame's step of the cell's moving references (its loaded data's movingRefs), the references it moves
		 * going into a_moved. Nothing unless the cell is attached.
		 */
		void RunReferenceMovement(BSScrapArray<NiPointer<TESObjectREFR>>& a_moved)
		{
			using func_t = decltype(&TESObjectCELL::RunReferenceMovement);
			static REL::Relocation<func_t> func{ REL::RelocationID(1203820, 2200173) };  // VR: checked
			return func(this, a_moved);
		}

		/**
		 * The cell's land record (TESObjectLAND), or null.
		 */
		[[nodiscard]] TESObjectLAND* GetLand()
		{
			using func_t = decltype(&TESObjectCELL::GetLand);
			static REL::Relocation<func_t> func{ REL::RelocationID(297052, 2200223) };  // VR: tested
			return func(this);
		}

		/**
		 * The water height of an exterior cell with water: its own (waterHeight) when set, else its world's default.
		 */
		[[nodiscard]] float GetExteriorWaterHeight() const
		{
			using func_t = decltype(&TESObjectCELL::GetExteriorWaterHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1457825, 2200267) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a reference of the cell is part of the cell's precombined geometry.
		 */
		[[nodiscard]] bool IsCombinedObjectRef(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&TESObjectCELL::IsCombinedObjectRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(350700, 2200244) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Whether the precombined geometry of the cell is attached.
		 */
		[[nodiscard]] bool HasAttachedCombinedObjects() const
		{
			using func_t = decltype(&TESObjectCELL::HasAttachedCombinedObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(920984, 2200248) };  // VR: tested
			return func(this);
		}

		/**
		 * The encounter zone that applies to the cell, or null.
		 */
		[[nodiscard]] BGSEncounterZone* CalculateEncounterZone() const
		{
			using func_t = decltype(&TESObjectCELL::CalculateEncounterZone);
			static REL::Relocation<func_t> func{ REL::RelocationID(710612, 2200243) };  // VR: tested
			return func(this);
		}

		/**
		 * Attaches the cell to the loaded world under a_root: its 3D, collision, portal graph and combined objects,
		 * and sends the cell attach event.
		 */
		void AttachToWorld(NiNode* a_root)
		{
			using func_t = decltype(&TESObjectCELL::AttachToWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(1105920, 2200231) };  // VR: tested
			return func(this, a_root);
		}

		/**
		 * Makes the cell's data, exterior or interior as the cell is, in place of what it had.
		 */
		void CreateCellData()
		{
			using func_t = decltype(&TESObjectCELL::CreateCellData);
			static REL::Relocation<func_t> func{ REL::RelocationID(917757, 2200190) };  // VR: tested
			return func(this);
		}

		/**
		 * Counts down the cell's queued critical references (its loaded data's), not below 0.
		 */
		void DecCriticalQueuedRefCount()
		{
			using func_t = decltype(&TESObjectCELL::DecCriticalQueuedRefCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(174569, 2200422) };  // VR: tested
			return func(this);
		}

		/**
		 * Counts down the queued distant references of the cell a_ref stands in.
		 */
		void DecQueuedDistantRefCount(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESObjectCELL::DecQueuedDistantRefCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(865141, 2200424) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Counts down the cell's queued references (its loaded data's), not below 0.
		 */
		void DecQueuedRefCount()
		{
			using func_t = decltype(&TESObjectCELL::DecQueuedRefCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(533740, 2200419) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a_actor is on the cell's lock list.
		 */
		[[nodiscard]] bool GetActorInLockList(Actor& a_actor)
		{
			using func_t = decltype(&TESObjectCELL::GetActorInLockList);
			static REL::Relocation<func_t> func{ REL::RelocationID(388987, 2200250) };  // VR: tested
			return func(this, a_actor);
		}

		/**
		 * When the cell was detached (its ExtraDetachTime), 0 without one.
		 */
		[[nodiscard]] std::int32_t GetDetachTime()
		{
			using func_t = decltype(&TESObjectCELL::GetDetachTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(551379, 2200239) };  // VR: tested
			return func(this);
		}

		/**
		 * The key of the plugin group block the cell is in (by its grid place for an exterior).
		 */
		[[nodiscard]] std::uint32_t GetGroupBlockKey()
		{
			using func_t = decltype(&TESObjectCELL::GetGroupBlockKey);
			static REL::Relocation<func_t> func{ REL::RelocationID(1299873, 2200168) };  // VR: tested
			return func(this);
		}

		/**
		 * The key of the plugin group sub-block the cell is in (by its grid place for an exterior).
		 */
		[[nodiscard]] std::uint32_t GetGroupSubBlockKey()
		{
			using func_t = decltype(&TESObjectCELL::GetGroupSubBlockKey);
			static REL::Relocation<func_t> func{ REL::RelocationID(501879, 2200169) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the cell is a persistent cell (its form's persistent flag, formFlags bit 10).
		 */
		[[nodiscard]] bool GetPersistentCell() const
		{
			using func_t = decltype(&TESObjectCELL::GetPersistentCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1134779, 2200177) };  // VR: tested
			return func(this);
		}

		/**
		 * Tears down the engine's static state: the island activation listener leaves the physics world and the
		 * combined cell geometry database is freed. Static: no cell is involved.
		 */
		static void KillStatics()
		{
			using func_t = decltype(&TESObjectCELL::KillStatics);
			static REL::Relocation<func_t> func{ REL::RelocationID(647083, 2200458) };  // VR: tested
			return func();
		}

		/**
		 * Puts the cell's references that want 3D on the load queue, by their priority.
		 */
		void QueueReferences(bool a_highPriorityOnly)
		{
			using func_t = decltype(&TESObjectCELL::QueueReferences);
			static REL::Relocation<func_t> func{ REL::RelocationID(1465588, 2200293) };  // VR: checked
			return func(this, a_highPriorityOnly);
		}

		/**
		 * Adds back to the cell the references its combined objects stand for.
		 */
		void ReAddCombinedObjectRefs()
		{
			using func_t = decltype(&TESObjectCELL::ReAddCombinedObjectRefs);
			static REL::Relocation<func_t> func{ REL::RelocationID(1214859, 2200246) };  // VR: checked
			return func(this);
		}

		/**
		 * Sets or clears the cell's kHasTempData flag (cellFlags bit 4).
		 */
		void SetHasTempData(bool a_set)
		{
			using func_t = decltype(&TESObjectCELL::SetHasTempData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1103589, 2200380) };  // VR: tested
			return func(this, a_set);
		}

		/**
		 * Adds the cell's land collision to its physics world.
		 */
		void SetupCellHfCollision()
		{
			using func_t = decltype(&TESObjectCELL::SetupCellHfCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(621611, 2200261) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes the cell out of the loaded world: its references' 3D, land, physics and combined objects, back to the
		 * loaded state. Does nothing unless the cell is attached or attaching.
		 */
		void Detach(bool a_detachHavok, bool a_duringCellUnload)
		{
			using func_t = decltype(&TESObjectCELL::Detach);
			static REL::Relocation<func_t> func{ REL::RelocationID(1226169, 2200400) };  // VR: tested
			return func(this, a_detachHavok, a_duringCellUnload);
		}

		/**
		 * Makes the cell's 3D, its root node and child nodes, unless it has it already. Returns the root node.
		 */
		NiNode* Load3D()
		{
			using func_t = decltype(&TESObjectCELL::Load3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1116612, 2200233) };  // VR: tested
			return func(this);
		}

		/**
		 * The cell's root node (its loaded data's cell3D), null while the cell has no loaded data.
		 */
		[[nodiscard]] NiNode* Get3D() const
		{
			using func_t = decltype(&TESObjectCELL::Get3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(485340, 2200234) };  // VR: tested
			return func(this);
		}

		/**
		 * The node of the cell's light markers (its loaded data's lightMarkerNode), null without loaded data.
		 */
		[[nodiscard]] NiNode* LightMarkerNode()
		{
			using func_t = decltype(&TESObjectCELL::LightMarkerNode);
			static REL::Relocation<func_t> func{ REL::VariantID(203398, 2200396, 0x3A6290) };  // VR: tested
			return func(this);
		}

		/**
		 * The node of the cell's sound markers (its loaded data's soundMarkerNode), null without loaded data.
		 */
		[[nodiscard]] NiNode* SoundMarkerNode()
		{
			using func_t = decltype(&TESObjectCELL::SoundMarkerNode);
			static REL::Relocation<func_t> func{ REL::VariantID(282683, 2200397, 0x3A6340) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds the handles of the cell's map marker references to a_markers, under the cell's reference lock.
		 */
		void AddMapMarkersToList(BSTArray<ObjectRefHandle>& a_markers)
		{
			using func_t = decltype(&TESObjectCELL::AddMapMarkersToList);
			static REL::Relocation<func_t> func{ REL::VariantID(352576, 2200328, 0x39F8E0) };  // VR: tested
			return func(this, a_markers);
		}

		/**
		 * Sets or clears the cell's persistent flag (formFlags bit 10, GetPersistentCell).
		 */
		void SetPersistentCell(bool a_persistent)
		{
			using func_t = decltype(&TESObjectCELL::SetPersistentCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1573838, 2200178) };  // VR: tested
			return func(this, a_persistent);
		}

		/**
		 * Whether the cell's precombined geometry is loaded: its loaded data has some, or the cell has none to load.
		 */
		[[nodiscard]] bool HasLoadedCombinedObjects() const
		{
			using func_t = decltype(&TESObjectCELL::HasLoadedCombinedObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(309573, 2200247) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the cell's lock list applies: it has a lock list, and that list isn't an empty form list.
		 */
		[[nodiscard]] bool GetHasLockList()
		{
			using func_t = decltype(&TESObjectCELL::GetHasLockList);
			static REL::Relocation<func_t> func{ REL::RelocationID(216447, 2200249) };  // VR: tested
			return func(this);
		}

		/**
		 * The count of the cell's queued critical references (its loaded data's), 0 without loaded data.
		 */
		[[nodiscard]] std::int32_t GetCriticalQueuedRefCount()
		{
			using func_t = decltype(&TESObjectCELL::GetCriticalQueuedRefCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(706793, 2200420) };  // VR: tested
			return func(this);
		}

		/**
		 * Counts up the cell's queued critical references (its loaded data's, which it must have).
		 */
		void IncCriticalQueuedRefCount()
		{
			using func_t = decltype(&TESObjectCELL::IncCriticalQueuedRefCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(878972, 2200421) };  // VR: tested
			return func(this);
		}

		/**
		 * Counts up the cell's queued references (its loaded data's, which it must have).
		 */
		void IncQueuedRefCount()
		{
			using func_t = decltype(&TESObjectCELL::IncQueuedRefCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1238484, 2200418) };  // VR: tested
			return func(this);
		}

		/**
		 * Counts up the queued distant references of the cell a_ref stands in, as DecQueuedDistantRefCount counts down.
		 */
		void IncQueuedDistantRefCount(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESObjectCELL::IncQueuedDistantRefCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(519873, 2200423) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Loads the cell's precombined visibility data from its file in the plugin's folder, and attaches it.
		 */
		void LoadAndAttachVisibilityData()
		{
			using func_t = decltype(&TESObjectCELL::LoadAndAttachVisibilityData);
			static REL::Relocation<func_t> func{ REL::RelocationID(558001, 2200383) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes a physics world centred on a_center, for a_cell's interior (null for the exterior one). The middle is up to a step of
		 * the broad phase's grid (hkIntSpaceUtil::bitScaleInv) off it.
		 */
		static bhkWorld* CreateWorld(const NiPoint3& a_center, TESObjectCELL* a_cell)
		{
			using func_t = decltype(&TESObjectCELL::CreateWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(21152, 2200459) };  // VR: tested
			return func(a_center, a_cell);
		}

		/**
		 * Moves the origin of the exterior physics world (ExteriorCellSingleton) so that a_point is well inside of it. Nothing while
		 * a_point is within the world's border, 63,488 units from the origin on either axis; the new origin is one Havok's side
		 * works out, not a_point.
		 */
		static void MoveExteriorWorld(const NiPoint3& a_point)
		{
			using func_t = decltype(&TESObjectCELL::MoveExteriorWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(1123706, 2200460) };  // VR: tested
			return func(a_point);
		}

		/**
		* The music of the cell, or of its location or worldspace.
		*/
		[[nodiscard]] BGSMusicType* GetMusicType() const
		{
			using func_t = decltype(&TESObjectCELL::GetMusicType);
			static REL::Relocation<func_t> func{ REL::RelocationID(445431, 2200270) };  // VR: tested
			return func(this);
		}

		void SetImageSpace(TESImageSpace* a_imageSpace)
		{
			using func_t = decltype(&TESObjectCELL::SetImageSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(1482561, 2200274) };  // VR: tested
			return func(this, a_imageSpace);
		}

		/**
		 * Whether the cell's precomputed visibility is loaded.
		 */
		[[nodiscard]] bool HasPrecomputedVisibilityData() const
		{
			using func_t = decltype(&TESObjectCELL::HasPrecomputedVisibilityData);
			static REL::Relocation<func_t> func{ REL::RelocationID(475448, 2200436) };  // VR: tested
			return func(this);
		}

		/**
		 * Queues the load of the cell's combined object meshes (precombines); nothing with precombines off.
		 */
		void QueueCombinedObjectArt()
		{
			using func_t = decltype(&TESObjectCELL::QueueCombinedObjectArt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1411559, 2200253) };  // VR: tested
			return func(this);
		}

		/**
		 * Attaches the loaded combined object meshes to the cell's 3D.
		 */
		void AttachCombinedObjectArt()
		{
			using func_t = decltype(&TESObjectCELL::AttachCombinedObjectArt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1491658, 2200254) };  // VR: tested
			return func(this);
		}

		/**
		 * Takes the cell's combined object meshes off its 3D and drops them.
		 */
		void DetachCombinedObjectArt()
		{
			using func_t = decltype(&TESObjectCELL::DetachCombinedObjectArt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1408530, 2200255) };  // VR: tested
			return func(this);
		}

		/**
		 * Drops the cell's precalculated data: its references leave the combined meshes and get their own 3D back,
		 * and its previs data is forgotten.
		 */
		void ClearPreCalcedData()
		{
			using func_t = decltype(&TESObjectCELL::ClearPreCalcedData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1444398, 2200368) };  // VR: checked
			return func(this);
		}

		/**
		 * Loads the cell's temporary references from every plugin that has any now, on this thread; the IO manager is
		 * paused meanwhile.
		 */
		[[nodiscard]] bool LoadAllTempData()
		{
			using func_t = decltype(&TESObjectCELL::LoadAllTempData);
			static REL::Relocation<func_t> func{ REL::RelocationID(657440, 2200376) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether fast travel can't start here: an interior not flagged for it, or a world with TESWorldSpace::CantTravelFrom.
		 */
		[[nodiscard]] bool CantTravelFrom() const
		{
			using func_t = decltype(&TESObjectCELL::CantTravelFrom);
			static REL::Relocation<func_t> func{ REL::RelocationID(1426962, 2200288) };  // VR: tested
			return func(this);
		}

		/**
		 * How far north is turned here, in radians: an interior's extra data, an exterior's world. An exterior without a world crashes.
		 */
		[[nodiscard]] float GetNorthRotation() const
		{
			using func_t = decltype(&TESObjectCELL::GetNorthRotation);
			static REL::Relocation<func_t> func{ REL::RelocationID(915649, 2200402) };  // VR: tested
			return func(this);
		}

		/**
		 * The path of the cell's visibility data, "Data\Vis\<plugin>\<form ID>.uvd"; empty for a cell of no plugin, which has none.
		 */
		void GetVisibilityFileName(char* a_buffer, std::uint32_t a_size)
		{
			using func_t = decltype(&TESObjectCELL::GetVisibilityFileName);
			static REL::Relocation<func_t> func{ REL::VariantID(398742, 2200381, 0x3A4B60) };  // VR: tested
			return func(this, a_buffer, a_size);
		}

		/**
		 * Which of the cell's culling nodes a reference's 3D goes under.
		 */
		[[nodiscard]] std::uint32_t CalcCollectedObjectKeyForRef(TESObjectREFR& a_ref, BSTScrapHashMap<NiNode*, TESObjectREFR*>& a_nodes)
		{
			using func_t = decltype(&TESObjectCELL::CalcCollectedObjectKeyForRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1159863, 2200307) };  // VR: checked
			return func(this, a_ref, a_nodes);
		}

		/**
		 * Lets go of the 3D of the cell and its references, as the cell is detached.
		 */
		void ClearReference3D()
		{
			using func_t = decltype(&TESObjectCELL::ClearReference3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1084894, 2200327) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the lowest process level the cell keeps its actors at is middle low, by its extra data
		 * (kCellMidLowProcess).
		 */
		[[nodiscard]] bool GetLowestProcessMiddleLow()
		{
			using func_t = decltype(&TESObjectCELL::GetLowestProcessMiddleLow);
			static REL::Relocation<func_t> func{ REL::RelocationID(1452987, 2200181) };  // VR: tested
			return func(this);
		}

		/**
		 * Collects the loaded cells a box touches: the current interior, or the current worldspace's cells.
		 */
		static void GetOverlappedCells(NiPoint3& a_min, NiPoint3& a_max, BSTObjectArena<TESObjectCELL*, BSTObjectArenaScrapAlloc, 32>& a_cells)
		{
			using func_t = decltype(&TESObjectCELL::GetOverlappedCells);
			static REL::Relocation<func_t> func{ REL::RelocationID(347426, 2200187) };  // VR: checked
			return func(a_min, a_max, a_cells);
		}

		/**
		 * Moves a_file from a cell's record to its land record. False when the cell has none.
		 */
		[[nodiscard]] static bool FindLandDataInFile(TESFile* a_file)
		{
			using func_t = decltype(&TESObjectCELL::FindLandDataInFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(898709, 2200370) };  // VR: checked
			return func(a_file);
		}

		/**
		 * Puts a reference's 3D under one of the cell's nodes, or takes it out with null. a_testMultiBounds looks for
		 * the room of an interior it stands in and puts it there.
		 */
		void PerformCellNodeAttach(TESObjectREFR* a_ref, NiNode* a_parent, bool a_testMultiBounds)
		{
			using func_t = decltype(&TESObjectCELL::PerformCellNodeAttach);
			static REL::Relocation<func_t> func{ REL::VariantID(90562, 2200656, 0x3CB870) };  // VR: tested
			return func(this, a_ref, a_parent, a_testMultiBounds);
		}

		/**
		 * The last placed reference of the cell with a base object. Null without one.
		 */
		[[nodiscard]] TESObjectREFR* GetFirstRefr(TESObject* a_object, bool a_skipDeleted)
		{
			using func_t = decltype(&TESObjectCELL::GetFirstRefr);
			static REL::Relocation<func_t> func{ REL::RelocationID(1354585, 2200653) };  // VR: tested
			return func(this, a_object, a_skipDeleted);
		}

		/**
		 * Where the console's `coc` puts the player in this cell: a marker for it, else a door, a map marker or another reference.
		 */
		void DetermineCOCPlacement(NiPoint3& a_position, NiPoint3& a_angle)
		{
			using func_t = decltype(&TESObjectCELL::DetermineCOCPlacement);
			static REL::Relocation<func_t> func{ REL::RelocationID(154268, 2200344) };  // VR: tested
			return func(this, a_position, a_angle);
		}

		/**
		 * Makes the cell's grass, at once or in a task of its own as BGSGrassManager is set. Nothing for a cell without a land.
		 */
		void QueueGrassData()
		{
			using func_t = decltype(&TESObjectCELL::QueueGrassData);
			static REL::Relocation<func_t> func{ REL::RelocationID(714474, 2200438) };  // VR: checked
			return func(this);
		}

		// members
		BSSpinLock                             grassCreateLock;  // 30
		BSSpinLock                             grassTaskLock;    // 38
		REX::EnumSet<Flag, std::uint16_t>      cellFlags;        // 40
		std::uint16_t                          cellGameFlags;    // 42
		REX::EnumSet<CELL_STATE, std::uint8_t> cellState;        // 44
		bool                                   autoWaterLoaded;  // 45
		bool                                   cellDetached;     // 46
		BSTSmartPointer<ExtraDataList>         extraList;        // 48
		union
		{
			void*          cellData;
			EXTERIOR_DATA* cellDataExterior;
			INTERIOR_DATA* cellDataInterior;
		};                                                                               // 50
		TESObjectLAND*                                                     cellLand;     // 58
		float                                                              waterHeight;  // 60
		NavMeshArray*                                                      navMeshes;    // 68
		BSTArray<NiPointer<TESObjectREFR>>                                 references;   // 70
		BSTSmartPointer<BGSWaterCollisionManager::AutoWater>               autoWater;    // 77
		BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI>> waterSet;     // 80
		BSSpinLock                                                         spinLock;     // C0
		union
		{
			TESWorldSpace* worldSpace;
			std::uint32_t  tempDataOffset;
		};                                          // C8
		LOADED_CELL_DATA*    loadedData;            // D0
		BGSLightingTemplate* lightingTemplate;      // D8
		void*                visibilityData;        // E0 - TODO
		std::uint32_t        rootVisibilityCellID;  // E8
		std::uint16_t        visCalcDate;           // EC
		std::uint16_t        preCombineDate;        // F0
	};
	static_assert(sizeof(TESObjectCELL) == 0xF0);

	struct OBJ_LAND
	{
	public:
		enum class LAND
		{
			kHeightAltered = 1 << 0,
			kCLRAltered = 1 << 1,
			kTexAltered = 1 << 2,
			kLoaded = 1 << 3,
			kGoodNormals = 1 << 4,
			kHiResHeightfield = 1 << 5,

			kRemapped = 1 << 10,

			kDataAltered = kHeightAltered | kCLRAltered | kTexAltered | kHiResHeightfield,
		};

		// members
		REX::EnumSet<LAND, std::uint32_t> flags;  // 0
	};
	static_assert(sizeof(OBJ_LAND) == 0x4);

	// A normal, each part 127 times what it is
	struct CHAR_NORM
	{
	public:
		// members
		std::int8_t x;  // 0
		std::int8_t y;  // 1
		std::int8_t z;  // 2
	};
	static_assert(sizeof(CHAR_NORM) == 0x3);

	class __declspec(novtable) TESObjectLAND :
		public TESForm,      // 00
		public TESChildCell  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectLAND };
		static constexpr auto VTABLE{ VTABLE::TESObjectLAND };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLAND };

		enum class COORD_DATA_FLAGS
		{
			kVertexCoord = 1 << 0,
			kForceToVertex = 1 << 1,
			kCalcNearest = 1 << 2,
			kBlockOnly = 1 << 3,

			kDefaults = kVertexCoord | kCalcNearest
		};

		// The land of a loaded cell, in four quarters of 17 * 17 vertices
		struct LoadedLandData
		{
		public:
			/**
			 * A land's loaded data from the engine's pool: its free list's head (linked by next), else a new one. The
			 * pool counts it as in use.
			 */
			[[nodiscard]] static LoadedLandData* Request()
			{
				using func_t = decltype(&LoadedLandData::Request);
				static REL::Relocation<func_t> func{ REL::RelocationID(426482, 2200090) };  // VR: tested
				return func();
			}

			/**
			 * Gives a_data back to the pool: reset and put at the head of the free list while the pool holds fewer
			 * than 37, else destroyed and freed. Nothing for null.
			 */
			static void Release(LoadedLandData* a_data)
			{
				using func_t = decltype(&LoadedLandData::Release);
				static REL::Relocation<func_t> func{ REL::RelocationID(1556561, 2200091) };  // VR: tested
				return func(a_data);
			}

			// members
			NiNode*                             mesh[4];                    // 0000
			float                               heights[4][289];            // 0020
			std::uint8_t                        percentArrays[4][289][12];  // 1230
			std::uint8_t                        colors[4][289][3];          // 4860
			CHAR_NORM                           normals[4][289];            // 55EC
			BSTArray<hkRefPtr<const hknpShape>> saveLoadHFData;             // 6378
			NiPointer<BSTriShape>               geom[4];                    // 6390
			NiPointer<BSTriShape>               border;                     // 63B0
			NiPoint2                            heightExtents;              // 63B8 - the lowest and the highest
			TESLandTexture*                     defQuadTexture[4];          // 63C0
			TESLandTexture*                     quadTextureArray[4][12];    // 63E0
			std::int32_t                        cellX;                      // 6560
			std::int32_t                        cellY;                      // 6564
			float                               baseHeight;                 // 6568
			LoadedLandData*                     next;                       // 6570
		};
		static_assert(sizeof(LoadedLandData) == 0x6578);

		/**
		 * Attaches the land's 3D to its cell's: geometry, textures and visibility.
		 */
		void Attach3D(bool a_createPhysics)
		{
			using func_t = decltype(&TESObjectLAND::Attach3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(40873, 2200047) };  // VR: tested
			return func(this, a_createPhysics);
		}

		/**
		 * Sets up the blend of the land's textures with the world's distant terrain textures.
		 */
		void InitDistantTextureBlending()
		{
			using func_t = decltype(&TESObjectLAND::InitDistantTextureBlending);
			static REL::Relocation<func_t> func{ REL::RelocationID(622331, 2200080) };  // VR: checked
			return func(this);
		}

		/**
		 * Empty on PC (a console step): the engine still calls it when cells detach.
		 */
		static void ClearLandShaderBuffers()
		{
			using func_t = decltype(&TESObjectLAND::ClearLandShaderBuffers);
			static REL::Relocation<func_t> func{ REL::RelocationID(889889, 2715537) };  // VR: tested
			return func();
		}

		/**
		 * Empty on PC (a console step): TESObjectCELL::Detach still calls it on the cell's land.
		 */
		static void RemoveFromLandShaderBuffers(TESObjectLAND* a_land)
		{
			using func_t = decltype(&TESObjectLAND::RemoveFromLandShaderBuffers);
			static REL::Relocation<func_t> func{ REL::RelocationID(11899, 2715536, 11899, 4809833) };  // VR: tested
			return func(a_land);
		}

		/**
		 * Fills a_params, at most a_count, with the grasses at a vertex of the loaded land; the count filled. a_quadrant is one of
		 * the four quarters (0 to 3), a_vertex 17 * row + column in it. It reads the eight vertices around it too, for density:
		 * the row and the column have to be 1 to 15.
		 */
		[[nodiscard]] std::int32_t GetGrassParameters(std::int32_t a_quadrant, std::int32_t a_vertex, TESGrassAreaParam* a_params, std::uint32_t a_count) const
		{
			using func_t = decltype(&TESObjectLAND::GetGrassParameters);
			static REL::Relocation<func_t> func{ REL::RelocationID(1348019, 2200055) };  // VR: tested
			return func(this, a_quadrant, a_vertex, a_params, a_count);
		}

		/**
		 * The height of the land's own mesh under a_point; false, with the worldspace's default height, for a point off it.
		 */
		[[nodiscard]] bool GetLandHeight(const NiPoint3& a_point, float& a_height)
		{
			using func_t = decltype(&TESObjectLAND::GetLandHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(174422, 2200056) };  // VR: tested
			return func(this, a_point, a_height);
		}

		/**
		 * Makes the mesh of one of the four quarters of a cell's land.
		 */
		static void CreateGeometry(TESObjectLAND::LoadedLandData* a_data, std::uint32_t a_quad)
		{
			using func_t = decltype(&TESObjectLAND::CreateGeometry);
			static REL::Relocation<func_t> func{ REL::RelocationID(624032, 2200097) };  // VR: checked
			return func(a_data, a_quad);
		}

		// members
		OBJ_LAND              data;            // 28
		TESObjectCELL*        parentCell;      // 30
		NiPointer<QueuedFile> queuedTextures;  // 38
		LoadedLandData*       loadedData;      // 40
	};
	static_assert(sizeof(TESObjectLAND) == 0x48);

	struct DIALOGUE_DATA
	{
	public:
		// members
		std::int8_t   flags;    // 0
		std::int8_t   type;     // 1
		std::uint16_t subtype;  // 2
	};
	static_assert(sizeof(DIALOGUE_DATA) == 0x4);

	/**
	 * One line of an info as it is spoken, made from its TESResponse. DialogueItem owns it.
	 */
	class DialogueResponse
	{
	public:
		F4_HEAP_REDEFINE_NEW(DialogueResponse);

		/**
		 * The constructor: one line a speaker says, with its text, its voice file and its face.
		 */
		[[nodiscard]] DialogueResponse* ctor(TESTopic* a_topic, TESTopicInfo* a_info, TESObjectREFR* a_speaker, TESResponse* a_response, TESQuest* a_quest)
		{
			using func_t = decltype(&DialogueResponse::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(755245, 2227131) };  // VR: tested
			return func(this, a_topic, a_info, a_speaker, a_response, a_quest);
		}

		// members
		BSFixedStringCS         text;              // 00
		BGSKeyword*             animFaceArchType;  // 08
		std::uint16_t           percent;           // 10
		BSFixedString           voice;             // 18 - the voice file's path
		TESIdleForm*            speakerIdle;       // 20
		TESIdleForm*            listenIdle;        // 28
		BGSSoundDescriptorForm* voiceSound;        // 30
		bool                    useEmotion;        // 38
		bool                    soundLip;          // 39 - false when the info has kNoLIPFile
		bool                    endOnSceneEnd;     // 3A
	};
	static_assert(sizeof(DialogueResponse) == 0x40);

	/**
	 * An info about to be spoken: its lines, who says them and which one is next. The defaults are the engine
	 * constructor's; TESTopic::InitDialogueItem fills one. The destructor frees the lines, as the engine's does.
	 */
	class DialogueItem
	{
	public:
		DialogueItem() = default;
		DialogueItem(const DialogueItem&) = delete;
		DialogueItem& operator=(const DialogueItem&) = delete;

		~DialogueItem()
		{
			for (auto* response : responses) {
				delete response;
			}
		}

		[[nodiscard]] DialogueResponse* GetCurrentResponse() const noexcept
		{
			return currentResponse < responses.size() ? responses[currentResponse] : nullptr;
		}

		// members
		BSTArray<DialogueResponse*> responses;                                          // 00
		TESTopicInfo*               info{ nullptr };                                    // 18
		TESTopic*                   topic{ nullptr };                                   // 20
		TESQuest*                   quest{ nullptr };                                   // 28
		TESObjectREFR*              speaker{ nullptr };                                 // 30
		std::uint32_t               currentResponse{ static_cast<std::uint32_t>(-1) };  // 38
		bool                        endResponse{ false };                               // 3C
		bool                        canSkip{ false };                                   // 3D - set when the info has flag 0x4000
		bool                        subtitle{ false };                                  // 3E
	};
	static_assert(sizeof(DialogueItem) == 0x40);

	class __declspec(novtable) TESTopic :
		public TESForm,     // 00
		public TESFullName  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::TESTopic };
		static constexpr auto VTABLE{ VTABLE::TESTopic };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kDIAL };

		/**
		 * The topic's infos as a tree by info group (GetParentInfoGroup): a root node, then one node per info by its
		 * infoIndex. A node's firstChild and nextSibling are info indices, 0xFFFF for none.
		 */
		struct InfoTree
		{
		public:
			struct Node
			{
			public:
				// members
				std::uint16_t nextSibling;  // 00
				std::uint16_t firstChild;   // 02
			};
			static_assert(sizeof(Node) == 0x4);

			[[nodiscard]] Node* GetNodes() noexcept { return std::addressof(root) + 1; }

			// members
			Node root;  // 00 - its firstChild is the first info without a group; numTopicInfos nodes follow
		};
		static_assert(sizeof(InfoTree) == 0x4);

		/**
		 * Fills a_outItem with a_speaker's lines to a_target from this topic: a_info's, or with null those of the info the
		 * topic picks. False when there is none.
		 */
		bool InitDialogueItem(DialogueItem& a_outItem, TESObjectREFR* a_speaker, TESObjectREFR* a_target, TESTopicInfo* a_info, TESTopic* a_previousTopic, BSSimpleList<DialogueItem*>* a_conversationList = nullptr)
		{
			using func_t = decltype(&TESTopic::InitDialogueItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(49777, 2208360) };  // VR: tested
			return func(this, a_outItem, a_speaker, a_target, a_info, a_previousTopic, a_conversationList);
		}

		/**
		 * Appends to a_infos the topic's infos a_speaker may say to a_target now (their conditions pass). False, with
		 * nothing added, for a deleted topic, one without infos, or when its quest's conditions (QConditions) fail for
		 * a_speaker, which the player skips. a_dispositionFailure is set when an info
		 * was refused for the speaker's disposition.
		 */
		bool GetAllMatchingInfos(BSTArray<TESTopicInfo*>* a_infos, bool& a_dispositionFailure, TESObjectREFR* a_speaker, TESObjectREFR* a_target, bool a_isConversation, TESTopic* a_previousTopic)
		{
			using func_t = decltype(&TESTopic::GetAllMatchingInfos);
			static REL::Relocation<func_t> func{ REL::RelocationID(765603, 2208364) };  // VR: tested
			return func(this, a_infos, a_dispositionFailure, a_speaker, a_target, a_isConversation, a_previousTopic);
		}

		/**
		 * The info a_speaker would say to a_target now, by the infos' conditions; null for none.
		 */
		[[nodiscard]] TESTopicInfo* GetMatchingInfo(TESObjectREFR* a_speaker, TESObjectREFR* a_target)
		{
			using func_t = decltype(&TESTopic::GetMatchingInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(433331, 2208361) };  // VR: tested
			return func(this, a_speaker, a_target);
		}

		// members
		DIALOGUE_DATA      data;                     // 30
		std::uint32_t      priorityAndJournalIndex;  // 34
		BGSDialogueBranch* ownerBranch;              // 38
		TESQuest*          ownerQuest;               // 40
		BGSKeyword*        subtypeKeyword;           // 48
		TESTopicInfo**     topicInfos;               // 50
		InfoTree*          infoTree;                 // 58
		std::uint32_t      numTopicInfos;            // 60
		std::uint32_t      topicInfoAllocSize;       // 64
		std::uint32_t      firstFileOffset;          // 68
		BSFixedString      formEditorID;             // 70
	};
	static_assert(sizeof(TESTopic) == 0x78);

	struct TOPIC_INFO_DATA
	{
	public:
		enum class TOPIC_INFO_FLAGS : std::uint32_t
		{
			kNone = 0,
			kStartSceneOnEnd = 0x1,
			kRandom = 0x2,
			kSayOnce = 0x4,
			kRequirePlayerActivation = 0x8,
			kInfoRefusal = 0x10,
			kRandomEnd = 0x20,
			kEndRunningScene = 0x40,
			kIsForceGreet = 0x80,
			kPlaredAddress = 0x100,
			kGroupTracksData = 0x100,
			kForceSubtitle = 0x200,
			kGroupForceRandom = 0x200,
			kCanMoveWhileGreeitng = 0x400,
			kNoLIPFile = 0x800,
			kGroupDontDoAll = 0x800,
			kPostProcess = 0x1000,
			kCustomSoundOutpt = 0x2000,
			kDialogueInfoSaid = 0x4000,
			kHasCapsData = 0x4000,
			kAlreadySaidDoAllBeforeRepeating = 0x8000,
			kEditorOnly = 0x4000,
		};

		// members
		REX::EnumSet<TOPIC_INFO_FLAGS, std::uint16_t> flags;           // 0
		std::uint16_t                                 timeUntilReset;  // 2
	};
	static_assert(sizeof(TOPIC_INFO_DATA) == 0x4);

	struct TESResponse
	{
	public:
		struct RespData
		{
			std::uint16_t percent;
			std::uint8_t  responseID;
			bool          useEmotion;
		};
		static_assert(sizeof(RespData) == 0x4);

		const char* GetResponseText()
		{
			using func_t = decltype(&TESResponse::GetResponseText);
			static REL::Relocation<func_t> func{ REL::RelocationID(992447, 2208288) };
			return func(this);
		}

		/**
		 * The idle the speaker plays with this response, or null.
		 */
		[[nodiscard]] TESIdleForm* GetSpeakerIdle()
		{
			using func_t = decltype(&TESResponse::GetSpeakerIdle);
			static REL::Relocation<func_t> func{ REL::RelocationID(606043, 2208293) };  // VR: tested
			return func(this);
		}

		/**
		 * The voice file's name for this response of a_info, without folder or extension, into a_buffer (MAX_PATH chars):
		 * "<info form ID, 8 hex digits>_<response number>", with the topic's name in front when a_withTopicName. 1.10.163
		 * and later take the light plugin's 3 hex digits of the ID; VR all 6. Writes nothing when a_topic is null.
		 */
		void GetAudioFileName(char* a_buffer, TESTopic* a_topic, TESTopicInfo* a_info, bool a_withTopicName)
		{
			using func_t = decltype(&TESResponse::GetAudioFileName);
			static REL::Relocation<func_t> func{ REL::VariantID(713394, 2208290, 0x5FCE20) };  // VR: tested
			return func(this, a_buffer, a_topic, a_info, a_withTopicName);
		}

		/**
		 * The voice file's path for this response of a_info spoken in a_voiceType, into a_buffer (MAX_PATH chars):
		 * Data\Sound\Voice\<plugin>\<voice type's editor ID>\<name>.<ext>. False without a_voiceType, the info's file
		 * or the voice type's editor ID; a null a_info crashes. A null a_topic can still give true, but the file name isn't
		 * made: it is empty, and on VR whatever the buffer held. FalloutVRESL hooks it on VR for light plugins' voice files.
		 */
		bool GetAudioFullPath(char* a_buffer, BGSVoiceType* a_voiceType, TESTopic* a_topic, TESTopicInfo* a_info)
		{
			using func_t = decltype(&TESResponse::GetAudioFullPath);
			static REL::Relocation<func_t> func{ REL::RelocationID(506618, 2208307) };  // VR: verified
			return func(this, a_buffer, a_voiceType, a_topic, a_info);
		}

		// Members
		BGSLocalizedString                                    responseText;
		TESResponse*                                          pNext;
		TESResponse::RespData                                 data;
		BGSTypedKeywordValue<KeywordType::kAnimFaceArchetype> faceArcheType;
	};
	static_assert(sizeof(TESResponse) == 0x18);

	class ResponseListWrapper
	{
	public:
		// members
		TESResponse* head;  // 0
	};
	static_assert(sizeof(ResponseListWrapper) == 0x8);

	/**
	 * The scene an info starts and the phase it starts at, kept by the game in a table beside the info.
	 */
	struct TOPIC_INFO_SCENEDATA
	{
	public:
		// members
		BGSScene*     scene;  // 00
		std::uint32_t phase;  // 08
	};
	static_assert(sizeof(TOPIC_INFO_SCENEDATA) == 0x10);

	class __declspec(novtable) TESTopicInfo :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESTopicInfo };
		static constexpr auto VTABLE{ VTABLE::TESTopicInfo };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kINFO };

		enum Flags
		{
			kInfoGroup = (1 << 6),
		};

		enum CHARISMA_CHALLENGE_DIFFICULTY : std::uint32_t
		{
			CC_CHALLENGE_NONE = 0x0,
			CC_CHALLENGE_EASY = 0x1,
			CC_CHALLENGE_MEDIUM = 0x2,
			CC_CHALLENGE_HARD = 0x3,
			CC_CHALLENGE_ALWAYS_SUCCEEDS = 0x4,
			CC_CHALLENGE_EASY_REPEATABLE = 0x5,
			CC_CHALLENGE_MEDIUM_REPEATABLE = 0x6,
			CC_CHALLENGE_HARD_REPEATABLE = 0x7,
			CC_CHALLENGE_COUNT = 0x8,
		};

		enum CHARISMA_CHALLENGE_SUCCESS : std::uint32_t
		{
			CC_SUCCESS_NONE = 0xFFFFFFFF,
			CC_SUCCESS_FAIL = 0x0,
			CC_SUCCESS_SUCCEED = 0x1,
			CC_SUCCESS_COUNT = 0x2,
		};

		// Returns nullptr if no parent.
		TESTopicInfo* GetParentInfoGroup()
		{
			using func_t = decltype(&TESTopicInfo::GetParentInfoGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(163538, 2208435) };
			return func(this);
		}

		CHARISMA_CHALLENGE_DIFFICULTY GetSpeechChallengeLevel()
		{
			using func_t = decltype(&TESTopicInfo::GetSpeechChallengeLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(613016, 2208441) };
			return func(this);
		}

		CHARISMA_CHALLENGE_SUCCESS GetSuccessLevel()
		{
			using func_t = decltype(&TESTopicInfo::GetSuccessLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1023955, 2208444) };
			return func(this);
		}

		/**
		 * The scene the info starts (TOPIC_INFO_SCENEDATA), or null.
		 */
		[[nodiscard]] BGSScene* GetScene()
		{
			using func_t = decltype(&TESTopicInfo::GetScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(820897, 2208453) };  // VR: tested
			return func(this);
		}

		/**
		 * The actor the info is for, or null.
		 */
		[[nodiscard]] TESActorBase* GetSpeaker()
		{
			using func_t = decltype(&TESTopicInfo::GetSpeaker);
			static REL::Relocation<func_t> func{ REL::RelocationID(1048628, 2208449) };  // VR: tested
			return func(this);
		}

		/**
		 * Starts the info's scene (GetScene) for a_ref; nothing happens when the info has no scene.
		 */
		void StartScene(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESTopicInfo::StartScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(269139, 2208469) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * Starts the info's scene with a_ref's reference if the info has kStartSceneOnEnd, as the game does when the info's
		 * lines end. The scene, or null when the flag is off or a_ref is gone.
		 */
		BGSScene* StartSceneOnEnd(const BSPointerHandle<TESObjectREFR>& a_ref)
		{
			using func_t = decltype(&TESTopicInfo::StartSceneOnEnd);
			static REL::Relocation<func_t> func{ REL::RelocationID(376042, 2208466) };  // VR: tested
			return func(this, a_ref);
		}

		[[nodiscard]] bool IsEndRunningScene() const noexcept { return data.flags.all(TOPIC_INFO_DATA::TOPIC_INFO_FLAGS::kEndRunningScene); }
		[[nodiscard]] bool IsForceGreet() const noexcept { return data.flags.all(TOPIC_INFO_DATA::TOPIC_INFO_FLAGS::kIsForceGreet); }
		[[nodiscard]] bool IsRandom() const noexcept { return data.flags.all(TOPIC_INFO_DATA::TOPIC_INFO_FLAGS::kRandom); }
		[[nodiscard]] bool IsRandomEnd() const noexcept { return data.flags.all(TOPIC_INFO_DATA::TOPIC_INFO_FLAGS::kRandomEnd); }
		[[nodiscard]] bool IsSayOnce() const noexcept { return data.flags.all(TOPIC_INFO_DATA::TOPIC_INFO_FLAGS::kSayOnce); }
		[[nodiscard]] bool IsStartSceneOnEnd() const noexcept { return data.flags.all(TOPIC_INFO_DATA::TOPIC_INFO_FLAGS::kStartSceneOnEnd); }

		/**
		 * The line the player picks to have this said, the info group's when it has none of its own.
		 */
		[[nodiscard]] const char* GetPrompt()
		{
			using func_t = decltype(&TESTopicInfo::GetPrompt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1435199, 2208446) };  // VR: tested
			return func(this);
		}

		/**
		 * Which of a line's two script moments RunResult runs.
		 */
		enum class TOPIC_INFO_RESULT_SCRIPT : std::uint32_t
		{
			kBegin = 0,
			kEnd = 1
		};

		/**
		 * Sends the begin or end event of the line (its fragment and scripts) for a_speaker; the end also marks it as said. Unless
		 * a_skipScene, the begin starts the scene the line leads to, and that scene is the result; null without one.
		 */
		BGSScene* RunResult(TOPIC_INFO_RESULT_SCRIPT a_script, const ObjectRefHandle& a_speaker, bool a_skipScene)
		{
			using func_t = decltype(&TESTopicInfo::RunResult);
			static REL::Relocation<func_t> func{ REL::RelocationID(935523, 2208465) };  // VR: tested
			return func(this, a_script, a_speaker, a_skipScene);
		}

		/**
		 * Sets the text the player picks the info by; null or empty takes it away. For the session: no save keeps it.
		 */
		void SetPrompt(const char* a_prompt)
		{
			using func_t = decltype(&TESTopicInfo::SetPrompt);
			static REL::Relocation<func_t> func{ REL::RelocationID(105445, 2208447) };  // VR: tested
			return func(this, a_prompt);
		}

		/**
		 * Ties the line to the scene it is said in, in a table beside the lines; null takes it out.
		 * While a plugin's record is read, the game passes the scene's form ID in place of the pointer.
		 */
		void SetScene(BGSScene* a_scene)
		{
			using func_t = decltype(&TESTopicInfo::SetScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(979656, 2208455) };  // VR: tested
			return func(this, a_scene);
		}

		// members
		TESTopic*           parentTopic;       // 20
		TESGlobal*          resetGlobal;       // 28
		TESTopicInfo*       dataInfo;          // 30
		TESCondition        objConditions;     // 38
		std::uint16_t       infoIndex;         // 40
		std::int8_t         subtitlePriority;  // 42
		bool                saidOnce;          // 43
		TOPIC_INFO_DATA     data;              // 44
		ResponseListWrapper responses;         // 48
	};
	static_assert(sizeof(TESTopicInfo) == 0x50);

	struct IDLE_DATA
	{
	public:
		// members
		std::int8_t   loopMin;      // 0
		std::int8_t   loopMax;      // 1
		std::int8_t   flags;        // 2
		std::uint16_t replayDelay;  // 4
	};
	static_assert(sizeof(IDLE_DATA) == 0x6);

	struct IDLE_REPLAY_DELAY
	{
	public:
		// members
		const TESIdleForm* idleForm;  // 00
		float              delay;     // 08
	};
	static_assert(sizeof(IDLE_REPLAY_DELAY) == 0x10);

	class __declspec(novtable) TESIdleForm :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESIdleForm };
		static constexpr auto VTABLE{ VTABLE::TESIdleForm };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kIDLE };

		// The idle that plays when this one is asked for: itself, or the one its children's conditions lead to. Null when its own
		// conditions fail. a_replayDelays (HighProcessData::replayDelay, or null) leaves out idles played too recently.
		[[nodiscard]] TESIdleForm* GetIdleToPlay(ConditionCheckParams& a_params, BSTSmallArray<IDLE_REPLAY_DELAY, 1>* a_replayDelays)
		{
			using func_t = decltype(&TESIdleForm::GetIdleToPlay);
			static REL::Relocation<func_t> func{ REL::RelocationID(1239307, 2207233) };  // VR: tested
			return func(this, a_params, a_replayDelays);
		}

		// Whether the idle's own conditions hold, and with a_recurseUp those of every idle above it.
		[[nodiscard]] bool CheckConditions(TESObjectREFR* a_actionRef, TESObjectREFR* a_targetRef, bool a_recurseUp) const
		{
			if (!conditions.IsTrue(a_actionRef, a_targetRef)) {
				return false;
			}
			return !a_recurseUp || !parentIdle || parentIdle->CheckConditions(a_actionRef, a_targetRef, true);
		}

		// members
		TESCondition    conditions;         // 20
		IDLE_DATA       data;               // 28
		NiFormArray*    childIdles;         // 30
		TESIdleForm*    parentIdle;         // 38
		TESIdleForm*    prevIdle;           // 40
		BSFixedString   behaviorGraphName;  // 48
		BSFixedString   animEventName;      // 50
		BSFixedString   animFileName;       // 58
		BSStringT<char> formEditorID;       // 60
	};
	static_assert(sizeof(TESIdleForm) == 0x70);

	class __declspec(novtable) TESLoadScreen :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESLoadScreen };
		static constexpr auto VTABLE{ VTABLE::TESLoadScreen };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLSCR };

		// The model of the screen.
		struct LoadNIFData
		{
		public:
			// members
			TESBoundObject* loadNif;                 // 00
			std::int16_t    rotationConstraints[2];  // 08
			TESModel        cameraPath;              // 10
			BGSTransform*   transform;               // 40
			float           zoomConstraints[2];      // 48
		};
		static_assert(sizeof(LoadNIFData) == 0x50);

		/**
		* Whether the screen's conditions hold on the player.
		*/
		[[nodiscard]] bool CanDisplay() const
		{
			using func_t = decltype(&TESLoadScreen::CanDisplay);
			static REL::Relocation<func_t> func{ REL::RelocationID(78520, 2204239) };  // VR: tested
			return func(this);
		}

		// members
		TESCondition       conditions;   // 20
		LoadNIFData*       loadNIFData;  // 28
		BGSLocalizedString loadingText;  // 30
	};
	static_assert(sizeof(TESLoadScreen) == 0x38);

	class __declspec(novtable) TESObjectANIO :
		public TESForm,              // 00
		public BGSModelMaterialSwap  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectANIO };
		static constexpr auto VTABLE{ VTABLE::TESObjectANIO };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kANIO };

		// members
		BSFixedString formEditorID;     // 60
		BSFixedString unloadEventName;  // 68
	};
	static_assert(sizeof(TESObjectANIO) == 0x70);

	struct EffectShaderData
	{
	public:
		// members
		REX::EnumSet<_D3DBLEND, std::int32_t>   textureBlendModeSource;      // 00
		REX::EnumSet<_D3DBLENDOP, std::int32_t> textureBlendOperation;       // 04
		REX::EnumSet<_D3DCMPFUNC, std::int32_t> textureZTestFunction;        // 08
		std::uint32_t                           fillColor1;                  // 0C
		float                                   fillAlphaFadeInTime;         // 10
		float                                   fillAlphaFullTime;           // 14
		float                                   fillAlphaFadeOutTime;        // 18
		float                                   fillAlphaPersistentPercent;  // 1C
		float                                   fillAlphaPulseAmplitude;     // 20
		float                                   fillAlphaPulseFrequency;     // 24
		float                                   fillTextureUAnimSpeed;       // 28
		float                                   fillTextureVAnimSpeed;       // 2C
		float                                   edgeExponentValue;           // 30
		std::uint32_t                           edgeColor;                   // 34
		float                                   edgeAlphaFadeInTime;         // 38
		float                                   edgeAlphaFullTime;           // 3C
		float                                   edgeAlphaFadeOutTime;        // 40
		float                                   edgeAlphaPersistentPercent;  // 44
		float                                   edgeAlphaPulseAmplitude;     // 48
		float                                   edgeAlphaPulseFrequency;     // 4C
		float                                   fillAlphaFullPercent;        // 50
		float                                   edgeAlphaFullPercent;        // 54
		REX::EnumSet<_D3DBLEND, std::int32_t>   textureBlendModeDest;        // 58
		float                                   alphaTestStartTime;          // 5C
		float                                   alphaTestEndTime;            // 60
		float                                   alphaTestStartValue;         // 64
		float                                   alphaTestEndValue;           // 68
		BGSSoundDescriptorForm*                 ambientSound;                // 70
		std::uint32_t                           fillColor2;                  // 78
		std::uint32_t                           fillColor3;                  // 7C
		float                                   fillColorScaleA[3];          // 80
		float                                   fillColorTimeA[3];           // 8C
		std::uint32_t                           flags;                       // 98
		float                                   fillTextureUScale;           // 9C
		float                                   fillTextureVScale;           // A0
		std::int8_t                             boneDepth;                   // A4
	};
	static_assert(sizeof(EffectShaderData) == 0xA8);

	class __declspec(novtable) TESEffectShader :
		public TESForm,  // 000
		public TESModel  // 020
	{
	public:
		static constexpr auto RTTI{ RTTI::TESEffectShader };
		static constexpr auto VTABLE{ VTABLE::TESEffectShader };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kEFSH };

		/**
		 * Makes the data of this effect for a_object with one reference, which is the caller's. Null textures get the defaults.
		 */
		[[nodiscard]] BSEffectShaderData* CreateEffectShaderData(NiAVObject* a_object, NiTexture* a_shaderTexture, NiTexture* a_blockOutTexture, NiTexture* a_paletteTexture)
		{
			using func_t = decltype(&TESEffectShader::CreateEffectShaderData);
			static REL::Relocation<func_t> func{ REL::RelocationID(476355, 2197965) };  // VR: tested
			return func(this, a_object, a_shaderTexture, a_blockOutTexture, a_paletteTexture);
		}

		/**
		 * Sets each value of a_data from this form as it is at the effect's start.
		 */
		void ResetEffectShaderData(BSEffectShaderData& a_data, NiAVObject* a_object, NiTexture* a_shaderTexture, NiTexture* a_blockOutTexture, NiTexture* a_paletteTexture)
		{
			using func_t = decltype(&TESEffectShader::ResetEffectShaderData);
			static REL::Relocation<func_t> func{ REL::RelocationID(635671, 2197966) };  // VR: tested
			return func(this, a_data, a_object, a_shaderTexture, a_blockOutTexture, a_paletteTexture);
		}

		/**
		 * Puts the shader effect a_data on every geometry under a_object. ShaderReferenceEffect does it for a reference.
		 */
		void StartEffectShader(NiAVObject* a_object, BSEffectShaderData* a_data, bool a_unk3)
		{
			using func_t = decltype(&TESEffectShader::StartEffectShader);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112429, 2197967) };  // VR: tested
			return func(this, a_object, a_data, a_unk3);
		}

		// members
		EffectShaderData      data;                  // 050
		TESTexture            textureShaderTexture;  // 0F8
		TESTexture            blockOutTexture;       // 108
		TESTexture            paletteTexture;        // 118
		NiPointer<BSGeometry> shareableGeometry;     // 128
	};
	static_assert(sizeof(TESEffectShader) == 0x130);

	class __declspec(novtable) BGSDebris :
		public TESForm,        // 00
		public BGSPreloadable  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSDebris };
		static constexpr auto VTABLE{ VTABLE::BGSDebris };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kDEBR };

		/**
		 * Throws a_count pieces of the debris at a_position in a_cell; a_ref is what breaks, or null.
		 */
		void SpawnDebris(TESObjectCELL* a_cell, const NiPoint3& a_position, std::uint32_t a_count, float a_scale, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&BGSDebris::SpawnDebris);
			static REL::Relocation<func_t> func{ REL::RelocationID(794080, 2197355) };  // VR: tested
			return func(this, a_cell, a_position, a_count, a_scale, a_ref);
		}

		// members
		BSSimpleList<BGSDebrisData*> dataList;  // 28
	};
	static_assert(sizeof(BGSDebris) == 0x38);

	class __declspec(novtable) TESImageSpace :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESImageSpace };
		static constexpr auto VTABLE{ VTABLE::TESImageSpace };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kIMGS };

		// members
		ImageSpaceBaseData   data;          // 20
		TESTexture           lutTexture;    // 78
		NiPointer<NiTexture> niLutTexture;  // 88
	};
	static_assert(sizeof(TESImageSpace) == 0x90);

	class __declspec(novtable) TESImageSpaceModifier :
		public TESForm  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::TESImageSpaceModifier };
		static constexpr auto VTABLE{ VTABLE::TESImageSpaceModifier };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kIMAD };

		// The second index of keySize and interpolator
		enum class ImageSpaceModifierOperations
		{
			kMult = 0x0,
			kAdd = 0x1
		};

		struct ImageSpaceModifierData
		{
		public:
			// members
			bool          animatable;                           // 00
			float         duration;                             // 04
			std::uint32_t keySize[21][2];                       // 08
			std::uint32_t tintColorKeySize;                     // B0
			std::uint32_t blurKeySize;                          // B4
			std::uint32_t doubleKeySize;                        // B8
			std::uint32_t radialBlurStrengthKeySize;            // BC
			std::uint32_t radialBlurRampupKeySize;              // C0
			std::uint32_t radialBlurStartKeySize;               // C4
			bool          useTargetForRadialBlur;               // C8
			NiPoint2      radialBlurCenter;                     // CC
			std::uint32_t depthOfFieldStrengthKeySize;          // D4
			std::uint32_t depthOfFieldDistanceKeySize;          // D8
			std::uint32_t depthOfFieldRangeKeySize;             // DC
			bool          useTargetForDepthOfField;             // E0
			std::int8_t   depthOfFieldMode;                     // E1
			std::uint32_t radialBlurRampDownKeySize;            // E4
			std::uint32_t radialBlurDownStartKeySize;           // E8
			std::uint32_t fadeColorKeySize;                     // EC
			std::uint32_t motionBlurStrengthKeySize;            // F0
			std::uint32_t depthOfFieldVignetteRadiusKeySize;    // F4
			std::uint32_t depthOfFieldVignetteStrengthKeySize;  // F8
		};
		static_assert(sizeof(ImageSpaceModifierData) == 0xFC);

		// members
		ImageSpaceModifierData         data;                                      // 020
		NiPointer<NiFloatInterpolator> interpolator[21][2];                       // 120
		NiPointer<NiFloatInterpolator> blurInterpolator;                          // 270
		NiPointer<NiFloatInterpolator> doubleInterpolator;                        // 278
		NiPointer<NiColorInterpolator> tintColorInterpolator;                     // 280
		NiPointer<NiColorInterpolator> fadeColorInterpolator;                     // 288
		NiPointer<NiFloatInterpolator> radialBlurStrengthInterpolator;            // 290
		NiPointer<NiFloatInterpolator> radialBlurRampupInterpolator;              // 298
		NiPointer<NiFloatInterpolator> radialBlurStartInterpolator;               // 2A0
		NiPointer<NiFloatInterpolator> radialBlurRampDownInterpolator;            // 2A8
		NiPointer<NiFloatInterpolator> radialBlurDownStartInterpolator;           // 2B0
		NiPointer<NiFloatInterpolator> depthOfFieldStrengthInterpolator;          // 2B8
		NiPointer<NiFloatInterpolator> depthOfFieldDistanceInterpolator;          // 2C0
		NiPointer<NiFloatInterpolator> depthOfFieldRangeInterpolator;             // 2C8
		NiPointer<NiFloatInterpolator> depthOfFieldVignetteRadiusInterpolator;    // 2D0
		NiPointer<NiFloatInterpolator> depthOfFieldVignetteStrengthInterpolator;  // 2D8
		NiPointer<NiFloatInterpolator> motionBlurStrengthInterpolator;            // 2E0
		BSStringT<char>                formEditorID;                              // 2E8
	};
	static_assert(sizeof(TESImageSpaceModifier) == 0x2F8);

	class __declspec(novtable) BGSListForm :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSListForm };
		static constexpr auto VTABLE{ VTABLE::BGSListForm };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kFLST };

		void AddScriptAddedForm(TESForm* a_form)
		{
			using func_t = decltype(&BGSListForm::AddScriptAddedForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(1064874, 2203262) };
			return func(this, a_form);
		}

		/**
		 * Whether the list holds a_form, its script-added forms included, as the game's 1.10.163 688500 asks. Written
		 * here with GetItemIndex: 1.10.984 and 1.11.x inline it and have no function to call.
		 */
		[[nodiscard]] bool ContainsItem(const TESForm* a_form) { return a_form && GetItemIndex(*a_form).has_value(); }

		void ForEachForm(std::function<BSContainer::ForEachResult(TESForm*)> a_callback) const
		{
			for (const auto& form : arrayOfForms) {
				if (form && a_callback(form) == BSContainer::ForEachResult::kStop) {
					return;
				}
			}
			if (scriptAddedTempForms) {
				for (const auto& addedFormID : *scriptAddedTempForms) {
					const auto addedForm = TESForm::GetFormByID(addedFormID);
					if (addedForm && a_callback(addedForm) == BSContainer::ForEachResult::kStop) {
						return;
					}
				}
			}
		}

		[[nodiscard]] std::optional<std::uint32_t> GetItemIndex(const TESForm& a_item) const noexcept
		{
			if (scriptAddedTempForms) {
				const auto it = std::find(
					scriptAddedTempForms->begin(),
					scriptAddedTempForms->end(),
					a_item.formID);
				if (it != scriptAddedTempForms->end()) {
					return static_cast<std::uint32_t>(it - scriptAddedTempForms->begin());
				}
			}

			const auto it = std::find(
				arrayOfForms.begin(),
				arrayOfForms.end(),
				&a_item);
			if (it != arrayOfForms.end()) {
				const auto base = scriptAddedTempForms ? scriptAddedTempForms->size() : 0;
				return base + static_cast<std::uint32_t>(it - arrayOfForms.begin());
			}

			return std::nullopt;
		}

		/**
		 * The form at an index of the list the plugins made; null past its end.
		 */
		[[nodiscard]] TESForm* GetItemAtFormListIndex(std::uint32_t a_index) const
		{
			using func_t = decltype(&BGSListForm::GetItemAtFormListIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(28070, 2203258) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * Takes out what AddForm put in (Papyrus FormList.Revert).
		 */
		void RemoveAllScriptAddedForms()
		{
			using func_t = decltype(&BGSListForm::RemoveAllScriptAddedForms);
			static REL::Relocation<func_t> func{ REL::RelocationID(812852, 2203261) };  // VR: tested
			return func(this);
		}

		// members
		BSTArray<TESForm*>       arrayOfForms;          // 20
		BSTArray<std::uint32_t>* scriptAddedTempForms;  // 38
		std::uint32_t            scriptAddedFormCount;  // 40
	};
	static_assert(sizeof(BGSListForm) == 0x48);

	struct PerkData
	{
	public:
		// members
		bool        trait;     // 0
		std::int8_t level;     // 1
		std::int8_t numRanks;  // 2
		bool        playable;  // 3
		bool        hidden;    // 4
	};
	static_assert(sizeof(PerkData) == 0x5);

	class __declspec(novtable) BGSPerk :
		public TESForm,         // 00
		public TESFullName,     // 20
		public TESDescription,  // 30
		public TESIcon          // 48
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPerk };
		static constexpr auto VTABLE{ VTABLE::BGSPerk };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPERK };

		class FindPerkInRanksVisitor;

		class ApplyPerksVisitor;

		class AddPerkVisitor;

		/**
		 * Whether a perk's conditions on the sex allow it for a reference. Its other conditions aren't asked.
		 */
		[[nodiscard]] bool IsPerkAttainable(TESObjectREFR* a_ref) const
		{
			using func_t = decltype(&BGSPerk::IsPerkAttainable);
			static REL::Relocation<func_t> func{ REL::RelocationID(1339794, 2206552) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * The SPECIAL value a perk asks for and how much of it, from its first condition on an actor value. Null and 0 without one.
		 */
		void GetSPECIALForPerk(ActorValueInfo*& a_special, std::uint32_t& a_value) const
		{
			using func_t = decltype(&BGSPerk::GetSPECIALForPerk);
			static REL::Relocation<func_t> func{ REL::RelocationID(1070927, 2206560) };  // VR: tested
			return func(this, a_special, a_value);
		}

		// members
		PerkData                data;            // 58
		TESCondition            perkConditions;  // 60
		BSTArray<BGSPerkEntry*> perkEntries;     // 68
		BGSPerk*                nextPerk;        // 80
		BGSSoundDescriptorForm* sound;           // 88
		BSFixedStringCS         swfFile;         // 90
	};
	static_assert(sizeof(BGSPerk) == 0x98);

	/**
	 * The ENTRY_POINT_FUNCTION_DATA of a BGSEntryPointFunctionData (its GetType), as CreateFunctionDataOfType takes it.
	 */
	enum class ENTRY_POINT_FUNCTION_DATA
	{
		kNone = 0,
		kOneValue = 1,
		kTwoValue = 2,
		kLeveledList = 3,
		kActivateChoice = 4,
		kSpellItem = 5,
		kBooleanGraphVariable = 6,
		kText = 7,
		kAVAndValue = 8,
	};

	/**
	 * The data an entry point perk entry passes to its function, by ENTRY_POINT_FUNCTION_DATA. The perk's loader makes it
	 * (CreateFunctionDataOfType), so a mod reads it and never makes one.
	 */
	class __declspec(novtable) BGSEntryPointFunctionData
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointFunctionData };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointFunctionData };

		virtual ~BGSEntryPointFunctionData();  // 00

		// add
		virtual ENTRY_POINT_FUNCTION_DATA GetType() const = 0;                                  // 01
		virtual void                      InitItem(TESForm* a_form);                            // 02 - resolves the form IDs the record held
		virtual void                      ApplyOnAdd(TESForm* a_actor, BGSPerkEntry* a_entry);  // 03
		virtual bool                      CheckConvert(std::uint8_t a_function);                // 04
		virtual bool                      LoadImpl(TESFile* a_file) = 0;                        // 05

		// members
		BGSPerk*      perk;  // 08
		std::uint16_t id;    // 10 - 0xFFFF from the loader
	};
	static_assert(sizeof(BGSEntryPointFunctionData) == 0x18);

	class __declspec(novtable) BGSEntryPointFunctionDataOneValue :
		public BGSEntryPointFunctionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointFunctionDataOneValue };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointFunctionDataOneValue };

		// members
		float value;  // 18 - the record's 4 bytes, as loaded
	};
	static_assert(sizeof(BGSEntryPointFunctionDataOneValue) == 0x20);

	class __declspec(novtable) BGSEntryPointFunctionDataTwoValue :
		public BGSEntryPointFunctionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointFunctionDataTwoValue };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointFunctionDataTwoValue };

		// members
		float data[2];  // 18
	};
	static_assert(sizeof(BGSEntryPointFunctionDataTwoValue) == 0x20);

	class __declspec(novtable) BGSEntryPointFunctionDataLeveledList :
		public BGSEntryPointFunctionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointFunctionDataLeveledList };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointFunctionDataLeveledList };

		// members
		TESLevItem* leveledList;  // 18
	};
	static_assert(sizeof(BGSEntryPointFunctionDataLeveledList) == 0x20);

	class __declspec(novtable) BGSEntryPointFunctionDataActivateChoice :
		public BGSEntryPointFunctionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointFunctionDataActivateChoice };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointFunctionDataActivateChoice };

		// members
		BGSLocalizedString activateChoiceLabel;  // 18
		SpellItem*         spell;                // 20
		std::uint16_t      flags;                // 28
	};
	static_assert(sizeof(BGSEntryPointFunctionDataActivateChoice) == 0x30);

	class __declspec(novtable) BGSEntryPointFunctionDataSpellItem :
		public BGSEntryPointFunctionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointFunctionDataSpellItem };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointFunctionDataSpellItem };

		// members
		SpellItem* spell;  // 18
	};
	static_assert(sizeof(BGSEntryPointFunctionDataSpellItem) == 0x20);

	class __declspec(novtable) BGSEntryPointFunctionDataBooleanGraphVariable :
		public BGSEntryPointFunctionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointFunctionDataBooleanGraphVariable };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointFunctionDataBooleanGraphVariable };

		// members
		BSStringT<char> variableName;  // 18 - the animation graph variable ApplyOnAdd sets on the actor
	};
	static_assert(sizeof(BGSEntryPointFunctionDataBooleanGraphVariable) == 0x28);

	class __declspec(novtable) BGSEntryPointFunctionDataText :
		public BGSEntryPointFunctionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointFunctionDataText };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointFunctionDataText };

		// members
		BGSLocalizedString text;  // 18
	};
	static_assert(sizeof(BGSEntryPointFunctionDataText) == 0x20);

	class __declspec(novtable) BGSEntryPointFunctionDataAVAndValue :
		public BGSEntryPointFunctionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointFunctionDataAVAndValue };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointFunctionDataAVAndValue };

		// members
		ActorValueInfo* actorValue;  // 18 - the record's form ID until InitItem resolves it
		float           value;       // 20
	};
	static_assert(sizeof(BGSEntryPointFunctionDataAVAndValue) == 0x28);

	/**
	 * One entry of a perk (BGSPerk::perkEntries): ApplyPerkEntry gives an actor what it adds, RemovePerkEntry takes it
	 * back. The perk's loader makes it from the record (rank and priority from PRKE), so a mod reads it, never makes one.
	 */
	class __declspec(novtable) BGSPerkEntry
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPerkEntry };
		static constexpr auto VTABLE{ VTABLE::BGSPerkEntry };

		// add
		/**
		 * Whether the entry's conditions hold. a_args is an array of a_numArgs addresses of a pointer to a form or a
		 * reference (a BGSObjectInstance's address will do), each the subject of its own condition: a_params, which has the
		 * rest, gets it as actionRef.
		 */
		virtual bool                       EvaluateConditions(std::uint32_t a_numArgs, void* a_args, ConditionCheckParams* a_params);  // 00
		virtual std::uint8_t               GetFunction();                                                                              // 01
		virtual BGSEntryPointFunctionData* GetFunctionData() const;                                                                    // 02
		virtual ~BGSPerkEntry();                                                                                                       // 03
		virtual PERK_ENTRY_TYPE GetType() const = 0;                                                                                   // 04
		virtual void            ClearData();                                                                                           // 05
		virtual void            InitItem(TESForm* a_form);                                                                             // 06
		virtual bool            Load(TESFile* a_file);                                                                                 // 07
		/**
		 * Replaces the extra forms of a_params with the arguments in a_args that are forms (EntryPointData::argumentTypes),
		 * each form once and at most five.
		 */
		virtual void          FillExtraForms(ConditionCheckParams* a_params, void* a_args);  // 08
		virtual void          SetParent(BGSPerk* a_perk);                                    // 09
		virtual std::uint16_t Unk_0A();                                                      // 0A - the function data's unk10, 0xFFFF without one
		virtual void          ApplyPerkEntry(Actor* a_actor) = 0;                            // 0B
		virtual void          RemovePerkEntry(Actor* a_actor) = 0;                           // 0C

		// members
		std::uint8_t rank;      // 08
		std::uint8_t priority;  // 09
	};
	static_assert(sizeof(BGSPerkEntry) == 0x10);

	/**
	 * Starts a quest and sets its stage when applied.
	 */
	class __declspec(novtable) BGSQuestPerkEntry :
		public BGSPerkEntry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSQuestPerkEntry };
		static constexpr auto VTABLE{ VTABLE::BGSQuestPerkEntry };

		// members
		TESQuest*     quest;  // 10
		std::uint16_t stage;  // 18
	};
	static_assert(sizeof(BGSQuestPerkEntry) == 0x20);

	/**
	 * Adds an ability (a spell) to the actor when applied.
	 */
	class __declspec(novtable) BGSAbilityPerkEntry :
		public BGSPerkEntry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAbilityPerkEntry };
		static constexpr auto VTABLE{ VTABLE::BGSAbilityPerkEntry };

		// members
		SpellItem* ability;  // 10
	};
	static_assert(sizeof(BGSAbilityPerkEntry) == 0x18);

	/**
	 * Runs a function at an entry point (Actor::ForEachPerkEntry finds the actor's entries by entry point) when its
	 * conditions hold: one TESCondition per condition argument the entry point takes (numArgs).
	 */
	class __declspec(novtable) BGSEntryPointPerkEntry :
		public BGSPerkEntry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEntryPointPerkEntry };
		static constexpr auto VTABLE{ VTABLE::BGSEntryPointPerkEntry };

		/**
		 * The lock around the perk entries' condition checks, which share one temporary reference.
		 */
		[[nodiscard]] static BSSpinLock& GetConditionLock()
		{
			static REL::Relocation<BSSpinLock*> data{ REL::VariantID(97468, 2692049, 0x5A3BCD0, 4799341) };  // VR: checked
			return *data;
		}

		// members
		REX::EnumSet<BGSEntryPoint::ENTRY_POINT, std::uint8_t> entryPoint;    // 10
		std::uint8_t                                           function;      // 11 - GetFunction
		std::uint8_t                                           numArgs;       // 12
		BGSEntryPointFunctionData*                             functionData;  // 18
		TESCondition*                                          conditions;    // 20 - numArgs of them
		BGSPerk*                                               perk;          // 28
	};
	static_assert(sizeof(BGSEntryPointPerkEntry) == 0x30);

	/**
	 * Visits an actor's perk entries of one entry point (Actor::ForEachPerkEntry). Visit returns 1 to go on and anything
	 * else to stop; the engine compares the whole 32-bit value, so it is not a bool.
	 */
	class PerkEntryVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::PerkEntryVisitor };
		static constexpr auto VTABLE{ VTABLE::PerkEntryVisitor };

		virtual std::uint32_t Visit(BGSPerkEntry* a_entry) = 0;  // 00
	};
	static_assert(sizeof(PerkEntryVisitor) == 0x8);

	struct PART_DATA
	{
	public:
		// members
		float             damageMult;                    // 00
		BGSDebris*        explosionGenericDebris;        // 08
		BGSExplosion*     explosion;                     // 10
		float             explosionGenericDebrisScale;   // 18
		BGSDebris*        dismemberGenericDebris;        // 20
		BGSExplosion*     dismemberExplosion;            // 28
		float             dismemberGenericDebrisScale;   // 30
		BGSDebris*        onCrippleGenericDebris;        // 38
		BGSExplosion*     onCrippleExplosion;            // 40
		float             onCrippleGenericDebrisScale;   // 48
		NiPoint3          goreTranslate;                 // 4C
		NiPoint3          goreRotate;                    // 58
		BGSImpactDataSet* dismemberImpactDataSet;        // 68
		BGSImpactDataSet* explosionImpactDataSet;        // 70
		BGSImpactDataSet* onCrippleImpactDataSet;        // 78
		ActorValueInfo*   actorValue;                    // 80
		BGSArtObject*     artObject;                     // 88
		float             explosionSpecialDebrisScale;   // 90
		std::uint8_t      flags;                         // 94
		std::uint8_t      type;                          // 95
		std::uint8_t      healthPercent;                 // 96
		std::uint8_t      toHitChance;                   // 97
		std::uint8_t      explosionChance;               // 98
		std::uint8_t      nonLethalDismembermentChance;  // 99
		std::uint8_t      dismemberGenericDebrisCount;   // 9A
		std::uint8_t      onCrippleGenericDebrisCount;   // 9B
		std::uint8_t      explosionGenericDebrisCount;   // 9C
		std::uint8_t      dismemberDecalCount;           // 9D
		std::uint8_t      onCrippleDecalCount;           // 9E
		std::uint8_t      explosionDecalCount;           // 9F
		std::uint8_t      geometrySegmentIndex;          // A0
	};
	static_assert(sizeof(PART_DATA) == 0xA8);

	class BGSBodyPart
	{
	public:
		// members
		BSFixedString                    nodeName;                      // 000
		BSFixedString                    targetName;                    // 008
		BSFixedString                    hitReactionVariablePrefix;     // 010
		BGSBodyPartDefs::HitReactionData runtimeHitReactionData;        // 018
		BGSLocalizedString               partName;                      // 040
		BSFixedString                    goreObjectName;                // 048
		TESModel                         explosionSpecialDebris;        // 050
		PART_DATA                        data;                          // 080
		BGSArtObject*                    dismemberBlood;                // 128
		BGSMaterialType*                 bloodImpactMaterial;           // 130
		BGSMaterialType*                 onCrippleBloodImpactMaterial;  // 138
		BGSTextureSet*                   meatCapTextureSet;             // 140
		BGSTextureSet*                   meatCollarTextureSet;          // 148
	};
	static_assert(sizeof(BGSBodyPart) == 0x150);

	class __declspec(novtable) BGSBodyPartData :
		public TESForm,        // 000
		public TESModel,       // 020
		public BGSPreloadable  // 050
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSBodyPartData };
		static constexpr auto VTABLE{ VTABLE::BGSBodyPartData };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kBPTD };

		enum PartType
		{
			Torso,
			Head1,
			Eye,
			LookAt,
			FlyGrab,
			Head2,
			LeftArm1,
			LeftArm2,
			RightArm1,
			RightArm2,
			LeftLeg1,
			LeftLeg2,
			LeftLeg3,
			RightLeg1,
			RightLeg2,
			RightLeg3,
			Brain,
			Weapon,
			Root,
			COM,
			Pelvis,
			Camera,
			OffsetRoot,
			LeftFoot,
			RightFoot,
			FaceTargetSource
		};

		/**
		 * The part of a limb, null when the data has none.
		 */
		[[nodiscard]] BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM a_limb)
		{
			using func_t = decltype(&BGSBodyPartData::GetBodyPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(643681, 2206215) };  // VR: tested
			return func(this, a_limb);
		}

		// members
		BGSBodyPart*                     partArray[26];           // 058
		BGSBodyPartDefs::HitReactionData defaultHitReactionData;  // 128
	};
	static_assert(sizeof(BGSBodyPartData) == 0x150);

	class __declspec(novtable) BGSCameraShot :
		public TESForm,                     // 00
		public TESModel,                    // 20
		public TESImageSpaceModifiableForm  // 50
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSCameraShot };
		static constexpr auto VTABLE{ VTABLE::BGSCameraShot };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCAMS };

		enum class CAM_ACTION
		{
			kShoot = 0x0,
			kFly = 0x1,
			kHit = 0x2,
			kZoom = 0x3,
			kTotal = 0x4
		};

		enum class CAM_OBJECT
		{
			kAttacker = 0x0,
			kProjectile = 0x1,
			kTarget = 0x2,
			kLeadActor = 0x3,
			kTotal = 0x4
		};

		enum class CAM_USER
		{
			kNone = 0x0,
			kVATS = 0x1,
			kDialogue = 0x2
		};

		enum class CAM_ZOOM
		{
			kDefault = 0x0,
			kDisable = 0x1,
			kShotList = 0x2
		};

		struct CAMERA_SHOT_DATA
		{
		public:
			// members
			REX::EnumSet<CAM_ACTION, std::int32_t> cameraAction;                // 00
			REX::EnumSet<CAM_OBJECT, std::int32_t> location;                    // 04
			REX::EnumSet<CAM_OBJECT, std::int32_t> target;                      // 08
			std::uint32_t                          flags;                       // 0C
			float                                  playerTimeMult;              // 10
			float                                  targetTimeMult;              // 14
			float                                  globalTimeMult;              // 18
			float                                  maxTime;                     // 1C
			float                                  minTime;                     // 20
			float                                  targetPercentBetweenActors;  // 24
			float                                  nearTargetDistance;          // 28
			float                                  locationSpring;              // 2C
			float                                  targetSpring;                // 30
			float                                  rotationOffsetX;             // 34
			float                                  rotationOffsetY;             // 38
			float                                  rotationOffsetZ;             // 3C
		};
		static_assert(sizeof(CAMERA_SHOT_DATA) == 0x40);

		// members
		CAMERA_SHOT_DATA data;        // 60
		TESCondition     conditions;  // A0
	};
	static_assert(sizeof(BGSCameraShot) == 0xA8);

	struct PATH_DATA
	{
	public:
		// members
		std::int8_t flags;  // 0
	};
	static_assert(sizeof(PATH_DATA) == 0x1);

	class __declspec(novtable) BGSCameraPath :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSCameraPath };
		static constexpr auto VTABLE{ VTABLE::BGSCameraPath };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCPTH };

		// members
		TESCondition                 conditions;  // 20
		BSSimpleList<BGSCameraShot*> shots;       // 28
		PATH_DATA                    data;        // 38
		NiFormArray*                 childPaths;  // 40
		BGSCameraPath*               parentPath;  // 48
		BGSCameraPath*               prevPath;    // 50
	};
	static_assert(sizeof(BGSCameraPath) == 0x58);

	struct VOICE_TYPE_DATA
	{
	public:
		// members
		std::int8_t flags;
	};
	static_assert(sizeof(VOICE_TYPE_DATA) == 0x1);

	class __declspec(novtable) BGSVoiceType :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSVoiceType };
		static constexpr auto VTABLE{ VTABLE::BGSVoiceType };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kVTYP };

		// members
		VOICE_TYPE_DATA data;          // 20
		BSStringT<char> formEditorID;  // 28
	};
	static_assert(sizeof(BGSVoiceType) == 0x38);

	class __declspec(novtable) BGSMaterialType :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMaterialType };
		static constexpr auto VTABLE{ VTABLE::BGSMaterialType };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMATT };

		// members
		TESModel          breakableFXModel;    // 20
		BGSMaterialType*  parentType;          // 50
		BGSImpactDataSet* havokImpactDataSet;  // 58
		BSFixedString     materialName;        // 60
		std::uint32_t     materialID;          // 68
		NiColor           materialColor;       // 6C
		float             buoyancy;            // 78
		std::uint32_t     flags;               // 7C
	};
	static_assert(sizeof(BGSMaterialType) == 0x80);

	struct DECAL_DATA_DATA
	{
	public:
		// members
		float         decalMinWidth;   // 00
		float         decalMaxWidth;   // 04
		float         decalMinHeight;  // 08
		float         decalMaxHeight;  // 0C
		float         depth;           // 10
		float         shininess;       // 14
		float         parallaxScale;   // 18
		std::int8_t   parallaxPasses;  // 1C
		std::int8_t   flags;           // 1D
		std::uint32_t color;           // 20
	};
	static_assert(sizeof(DECAL_DATA_DATA) == 0x24);

	class DecalData
	{
	public:
		// members
		DECAL_DATA_DATA data;  // 00
	};
	static_assert(sizeof(DecalData) == 0x24);

	class __declspec(novtable) BGSImpactData :
		public TESForm,  // 00
		public TESModel  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSImpactData };
		static constexpr auto VTABLE{ VTABLE::BGSImpactData };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kIPCT };

		// How an impact's effect is turned: by the surface, the shot, or the shot thrown back by the surface.
		enum class ORIENTATION
		{
			kSurfaceNormal = 0,
			kProjVector = 1,
			kProjReflect = 2
		};

		struct IMPACT_DATA_DATA
		{
		public:
			// members
			float                                   effectDuration;   // 00
			REX::EnumSet<ORIENTATION, std::int32_t> orient;           // 04
			float                                   angleThreshold;   // 08
			float                                   placementRadius;  // 0C
			REX::EnumSet<SOUND_LEVEL, std::int32_t> soundLevel;       // 10
			std::int8_t                             flags;            // 14
			std::int8_t                             resultOverride;   // 15
		};
		static_assert(sizeof(IMPACT_DATA_DATA) == 0x18);

		/**
		 * The unit vector an impact's effect points along: the surface's normal, back along the way the shot came, or the shot's
		 * reflection. a_direction is the way the shot flies; for the back face the last two are that way on. 1.10.984 and later have it
		 * inlined.
		 */
		static void CalculateOrientationVector(ORIENTATION a_orientation, const NiPoint3A& a_direction, const NiPoint3A& a_normal, bool a_backFace, NiPoint3A& a_result)
		{
			using func_t = decltype(&BGSImpactData::CalculateOrientationVector);
			static REL::Relocation<func_t> func{ REL::RelocationID(1081454, 0) };  // VR: tested
			return func(a_orientation, a_direction, a_normal, a_backFace, a_result);
		}

		// members
		IMPACT_DATA_DATA        data;                     // 50
		BGSTextureSet*          decalTextureSet;          // 68
		BGSTextureSet*          decalTextureSet2;         // 70
		BGSSoundDescriptorForm* sound1;                   // 78
		BGSSoundDescriptorForm* sound2;                   // 80
		BGSExplosion*           explosion;                // 88
		BGSHazard*              hazard;                   // 90
		DecalData               decalData;                // 98
		float                   maxFootstepParticleDist;  // BC
	};
	static_assert(sizeof(BGSImpactData) == 0xC0);

	class __declspec(novtable) BGSImpactDataSet :
		public TESForm,        // 00
		public BGSPreloadable  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSImpactDataSet };
		static constexpr auto VTABLE{ VTABLE::BGSImpactDataSet };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kIPDS };

		// members
		BSTHashMap<const BGSMaterialType*, BGSImpactData*> impactMap;  // 28
	};
	static_assert(sizeof(BGSImpactDataSet) == 0x58);

	struct ENCOUNTER_ZONE_GAME_DATA
	{
	public:
		// members
		std::uint32_t detachTime;  // 00
		std::uint32_t attachTime;  // 04
		std::uint32_t resetTime;   // 08
		std::uint16_t zoneLevel;   // 0C
	};
	static_assert(sizeof(ENCOUNTER_ZONE_GAME_DATA) == 0x10);

	struct ENCOUNTER_ZONE_DATA
	{
	public:
		enum class FLAG
		{
			kNeverReset = 1u << 0,
			kMatchPCBelowMin = 1u << 1,
			kDisableCombatBoundary = 1u << 2,
			kWorkshopZone = 1u << 3
		};

		// members
		TESForm*                         zoneOwner;  // 00
		BGSLocation*                     location;   // 08
		std::int8_t                      ownerRank;  // 10
		std::int8_t                      minLevel;   // 11
		REX::EnumSet<FLAG, std::uint8_t> flags;      // 12
		std::int8_t                      maxLevel;   // 13
	};
	static_assert(sizeof(ENCOUNTER_ZONE_DATA) == 0x18);

	class __declspec(novtable) BGSEncounterZone :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEncounterZone };
		static constexpr auto VTABLE{ VTABLE::BGSEncounterZone };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kECZN };

		[[nodiscard]] bool NeverResets() const noexcept { return data.flags.all(ENCOUNTER_ZONE_DATA::FLAG::kNeverReset); }
		[[nodiscard]] bool IsWorkshop() const noexcept { return data.flags.all(ENCOUNTER_ZONE_DATA::FLAG::kWorkshopZone); }

		void SetDetachTime(std::uint32_t a_time)
		{
			gameData.detachTime = a_time;
			AddChange(CHANGE_TYPE::kEncounterZoneGameData);
		}

		/**
		 * The level the zone has for the player's level now, within the zone's minimum and maximum.
		 */
		[[nodiscard]] std::uint16_t GetCalcedZoneLevel()
		{
			using func_t = decltype(&BGSEncounterZone::GetCalcedZoneLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(917456, 2199472) };  // VR: tested
			return func(this);
		}

		// members
		ENCOUNTER_ZONE_DATA      data;      // 20
		ENCOUNTER_ZONE_GAME_DATA gameData;  // 38
	};
	static_assert(sizeof(BGSEncounterZone) == 0x48);

	struct UnloadedRefData
	{
	public:
		// members
		std::uint32_t refID;          // 0
		std::uint32_t parentSpaceID;  // 4
		std::uint32_t cellKey;        // 8
	};
	static_assert(sizeof(UnloadedRefData) == 0xC);

	struct SpecialRefData
	{
	public:
		// members
		BGSLocationRefType* type;     // 00
		UnloadedRefData     refData;  // 08
	};
	static_assert(sizeof(SpecialRefData) == 0x18);

	struct UniqueNPCData
	{
	public:
		// members
		TESNPC*       npc;        // 00
		std::uint32_t refID;      // 08
		BGSLocation*  editorLoc;  // 10
	};
	static_assert(sizeof(UniqueNPCData) == 0x18);

	class __declspec(novtable) BGSLocation :
		public TESForm,        // 000
		public TESFullName,    // 020
		public BGSKeywordForm  // 030
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSLocation };
		static constexpr auto VTABLE{ VTABLE::BGSLocation };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLCTN };

		struct KEYWORD_DATA
		{
		public:
			// members
			BGSKeyword* keyword;  // 00
			float       data;     // 08
		};
		static_assert(sizeof(KEYWORD_DATA) == 0x10);

		bool IsChild(const BGSLocation* a_possibleChild) const;
		bool IsParent(const BGSLocation* a_possibleParent) const;

		/**
		 * This location when it has the keyword, else the nearest parent that has it; null when none does.
		 */
		[[nodiscard]] BGSLocation* FindLocationWithKeyword(BGSKeyword* a_keyword) const
		{
			using func_t = decltype(&BGSLocation::FindLocationWithKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(1342993, 2199627) };  // VR: tested
			return func(this, a_keyword);
		}

		/**
		 * Makes a_ref a special reference of the location with a_refType, as a created reference: in the location's
		 * new special references, and the location and type in the reference's extra data. A null a_refType takes it off them.
		 */
		void AddNewSpecialRef(TESObjectREFR* a_ref, BGSLocationRefType* a_refType)
		{
			using func_t = decltype(&BGSLocation::AddNewSpecialRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1454942, 2199648) };  // VR: tested
			return func(this, a_ref, a_refType);
		}

		/**
		 * Marks the location cleared or not; clearing it sends the story manager's clear location event.
		 */
		void SetLocationCleared(bool a_cleared)
		{
			using func_t = decltype(&BGSLocation::SetLocationCleared);
			static REL::Relocation<func_t> func{ REL::RelocationID(106472, 2199628) };  // VR: tested
			return func(this, a_cleared);
		}

		/**
		 * The location's encounter zone; without one and with a_checkParents, the nearest parent's. Null when none has one.
		 */
		[[nodiscard]] BGSEncounterZone* GetEncounterZone(bool a_checkParents) const
		{
			using func_t = decltype(&BGSLocation::GetEncounterZone);
			static REL::Relocation<func_t> func{ REL::RelocationID(26501, 2199626) };  // VR: tested
			return func(this, a_checkParents);
		}

		[[nodiscard]] static bool AreLocationsLinked(BGSLocation& a_first, BGSLocation& a_second, BGSKeyword& a_keyword)
		{
			using func_t = decltype(&BGSLocation::AreLocationsLinked);
			static REL::Relocation<func_t> func{ REL::RelocationID(1248762, 2199663) };  // VR: tested
			return func(a_first, a_second, a_keyword);
		}

		/**
		 * Links two locations by a keyword, as a workshop's supply line does.
		 */
		static void AddLocationLink(BGSLocation& a_first, BGSLocation& a_second, BGSKeyword& a_keyword)
		{
			using func_t = decltype(&BGSLocation::AddLocationLink);
			static REL::Relocation<func_t> func{ REL::RelocationID(1303439, 2199661) };  // VR: tested
			return func(a_first, a_second, a_keyword);
		}

		static void RemoveLocationLink(BGSLocation& a_first, BGSLocation& a_second, BGSKeyword& a_keyword)
		{
			using func_t = decltype(&BGSLocation::RemoveLocationLink);
			static REL::Relocation<func_t> func{ REL::VariantID(1448873, 2199662, 0x367A20) };  // VR: tested
			return func(a_first, a_second, a_keyword);
		}

		/**
		 * Fills a_links, emptied first, with the pairs of locations that a_keyword links, by form ID.
		 */
		static void GetLinkedLocations(const BGSKeyword& a_keyword, BSTArray<BSTTuple<std::uint32_t, std::uint32_t>>& a_links)
		{
			using func_t = decltype(&BGSLocation::GetLinkedLocations);
			static REL::Relocation<func_t> func{ REL::RelocationID(63721, 2199665) };  // VR: tested
			return func(a_keyword, a_links);
		}

		/**
		 * Adds to a_locations every location that a_keyword links to a_location, directly or through others: the settlements a
		 * supply line joins.
		 */
		static void CollectLinkedLocations(const BGSLocation& a_location, const BGSKeyword& a_keyword, BSScrapArray<BGSLocation*>& a_locations)
		{
			using func_t = decltype(&BGSLocation::CollectLinkedLocations);
			static REL::Relocation<func_t> func{ REL::RelocationID(357110, 2199664) };  // VR: tested
			return func(a_location, a_keyword, a_locations);
		}

		/**
		 * What FindUnloadedSpecialRefs looks for, and where it puts it.
		 */
		struct UnloadedSpecialRefQuery
		{
		public:
			// members
			BSTArray<SpecialRefData>* refs;            // 00 - the result
			BGSLocationRefType*       type;            // 08
			BGSBaseAlias*             alias;           // 10 - the one to fill
			bool                      allowDead;       // 18
			bool                      allowDisabled;   // 19
			bool                      allowReserved;   // 1A
			bool                      allowDestroyed;  // 1B
		};
		static_assert(sizeof(UnloadedSpecialRefQuery) == 0x20);

		/**
		 * Collects the location's references of a reference type that aren't loaded, for an alias to be filled with.
		 * In the engine it is ForEachSpecialRef with a visitor; the name is ours.
		 */
		void FindUnloadedSpecialRefs(UnloadedSpecialRefQuery& a_query)
		{
			using func_t = decltype(&BGSLocation::FindUnloadedSpecialRefs);
			static REL::Relocation<func_t> func{ REL::RelocationID(293207, 2207884) };  // VR: tested
			return func(this, a_query);
		}

		// members
		BGSLocation*                                           parentLoc;               // 050
		TESFaction*                                            unreportedCrimeFaction;  // 058
		BGSMusicType*                                          musicType;               // 060
		BGSEncounterZone*                                      zone;                    // 068
		ObjectRefHandle                                        worldLocMarker;          // 070
		float                                                  worldLocRadius;          // 074
		float                                                  actorFadeMult;           // 078
		ObjectRefHandle                                        horseLocMarker;          // 07C
		BSTArray<SpecialRefData>                               specialRefs;             // 080
		BSTArray<UniqueNPCData>                                uniqueNPCs;              // 098
		OverrideData*                                          overrideData;            // 0B0
		BSTArray<std::uint32_t>                                newUnloadedRefs;         // 0B8
		BSTArray<BSTTuple<BGSLocationRefType*, std::uint32_t>> newSpecialRefs;          // 0D0
		NiPointer<QueuedPromoteLocationReferencesTask>         promoteRefsTask;         // 0E8
		BSTArray<ObjectRefHandle>                              promotedRefsArray;       // 0F0
		volatile std::int32_t                                  loadedCount;             // 108
		std::uint32_t                                          fileOffset;              // 10C
		BSTArray<KEYWORD_DATA>                                 keywordData;             // 110
		BSSpinLock                                             locLoadedLock;           // 128
		std::uint32_t                                          lastChecked;             // 130
		bool                                                   cleared;                 // 134
		bool                                                   everCleared;             // 135
		BSReadWriteLock                                        locker;                  // 138
	};
	static_assert(sizeof(BGSLocation) == 0x140);

	struct MESSAGEBOX_BUTTON
	{
	public:
		F4_HEAP_REDEFINE_NEW(MESSAGEBOX_BUTTON);

		// members
		BGSLocalizedString text;        // 00
		TESCondition       conditions;  // 08
	};
	static_assert(sizeof(MESSAGEBOX_BUTTON) == 0x10);

	class __declspec(novtable) BGSMessage :
		public TESForm,        // 00
		public TESFullName,    // 20
		public TESDescription  // 30
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMessage };
		static constexpr auto VTABLE{ VTABLE::BGSMessage };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMESG };

		void AddButton(MESSAGEBOX_BUTTON* btn)
		{
			using func_t = decltype(&BGSMessage::AddButton);
			static REL::Relocation<func_t> func{ REL::VariantID(236744, 2203350, 0x49E620) };  // VR: tested
			return func(this, btn);
		}

		std::uint32_t GetConvertedDescription(BSFixedString& a_result)
		{
			using func_t = decltype(&BGSMessage::GetConvertedDescription);
			static REL::Relocation<func_t> func{ REL::RelocationID(8331, 2203353) };
			return func(this, a_result);
		}

		/**
		 * The bits of the record's flags.
		 */
		enum class MessageFlag : std::uint32_t
		{
			kNone = 0,
			kMessageBox = 1u << 0,  // a box with buttons, not a line in the corner
			kInitialDelay = 1u << 1
		};

		// members
		BGSMenuIcon*                     icon;         // 48
		TESQuest*                        ownerQuest;   // 50
		BSSimpleList<MESSAGEBOX_BUTTON*> buttonList;   // 58
		BSFixedStringCS                  swfFile;      // 68
		BGSLocalizedString               shortName;    // 70
		std::uint32_t                    flags;        // 78
		std::uint32_t                    displayTime;  // 7C
	};
	static_assert(sizeof(BGSMessage) == 0x80);

	class __declspec(novtable) BGSLightingTemplate :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSLightingTemplate };
		static constexpr auto VTABLE{ VTABLE::BGSLightingTemplate };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLGTM };

		// members
		INTERIOR_DATA                       data;                              // 20
		BGSGodRays*                         godRays;                           // B0
		BGSDirectionalAmbientLightingColors directionalAmbientLightingColors;  // B8
	};
	static_assert(sizeof(BGSLightingTemplate) == 0xD8);

	class __declspec(novtable) BGSMusicType :
		public TESForm,      // 00
		public BSIMusicType  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMusicType };
		static constexpr auto VTABLE{ VTABLE::BGSMusicType };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMUSC };

		// members
		BSFixedString formEditorID;  // 70
	};
	static_assert(sizeof(BGSMusicType) == 0x78);

	class __declspec(novtable) BGSFootstep :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSFootstep };
		static constexpr auto VTABLE{ VTABLE::BGSFootstep };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kFSTP };

		// members
		BSFixedString     tagString;  // 20
		BGSImpactDataSet* impactSet;  // 28
	};
	static_assert(sizeof(BGSFootstep) == 0x30);

	class __declspec(novtable) BGSFootstepSet :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSFootstepSet };
		static constexpr auto VTABLE{ VTABLE::BGSFootstepSet };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kFSTS };

		// members
		BSTArray<BGSFootstep*> entries[5];  // 20
	};
	static_assert(sizeof(BGSFootstepSet) == 0x98);

	enum class DIALOGUE_TYPE
	{
		kPlayerDialogue = 0x0,
		kCommandDialogue = 0x1,
		kSceneDialogue = 0x2,
		kCombat = 0x3,
		kFavors = 0x4,
		kDetection = 0x5,
		kService = 0x6,
		kMiscellaneous = 0x7,
	};

	enum class DIALOGUE_SUBTYPE
	{
		kPlayerDialogue_Custom = 0x0,
		kPlayerDialogue_Force_Greet = 0x1,
		kPlayerDialogue_Player_Rumor = 0x2,
		kPlayerDialogue_End = 0x3,
		kCommandDialogue_Custom = 0x3,
		kCommandDialogue_Call = 0x4,
		kCommandDialogue_Follow = 0x5,
		kCommandDialogue_Move = 0x6,
		kCommandDialogue_Attack = 0x7,
		kCommandDialogue_Inspect = 0x8,
		kCommandDialogue_Retrieve = 0x9,
		kCommandDialogue_Stay = 0xA,
		kCommandDialogue_Release = 0xB,
		kCommandDialogue_ShowRelationships = 0xC,
		kCommandDialogue_Reject = 0xD,
		kCommandDialogue_Heal = 0xE,
		kCommandDialogue_Assign = 0xF,
		kCommandDialogue_Enter = 0x10,
		kSceneDialogue_Custom = 0x11,
		kFavor_Show = 0x12,
		kFavor_Agree = 0x13,
		kFavor_Refuse = 0x14,
		kFavor_Exit_State = 0x15,
		kFavor_Morality_Refuse = 0x16,
		kFavor_Trade = 0x17,
		kFavor_Pathing_Reject = 0x18,
		kCombat_Attack = 0x19,
		kCombat_Power_Attack = 0x1A,
		kCombat_Bash = 0x1B,
		kCombat_Hit = 0x1C,
		kCombat_Flee = 0x1D,
		kCombat_Bleed_Out = 0x1E,
		kCombat_Avoid_Threat = 0x1F,
		kCombat_Death = 0x20,
		kCombat_Block = 0x21,
		kCombat_Taunt = 0x22,
		kCombat_Throw_Grenade = 0x23,
		kCombat_Ally_Killed = 0x24,
		kCombat_Order_Fallback = 0x25,
		kCombat_Order_Advance = 0x26,
		kCombat_Order_Flank = 0x27,
		kCombat_Order_Take_Cover = 0x28,
		kCombat_Fallback = 0x29,
		kCombat_Request_Support = 0x2A,
		kCombat_Provide_Support = 0x2B,
		kCombat_Crippled_Limb = 0x2C,
		kCombat_Paired_Attack = 0x2D,
		kCombat_Steal = 0x2E,
		kCombat_Yield = 0x2F,
		kCombat_Accept_Yield = 0x30,
		kCombat_Pickpocket = 0x31,
		kCombat_Assault = 0x32,
		kCombat_Murder = 0x33,
		kCombat_Assault_NC = 0x34,
		kCombat_Murder_NC = 0x35,
		kCombat_Pickpocket_NC = 0x36,
		kCombat_Steal_NC = 0x37,
		kCombat_Trespass_NC = 0x38,
		kCombat_Guard_Trespass = 0x39,
		kCombat_Unused = 0x3A,
		kCombat_Voice_Power_Start = 0x3B,
		kCombat_Voice_Power_Start_Short = 0x3B,
		kCombat_Voice_Power_Start_Long = 0x3C,
		kCombat_Voice_Power_End_Short = 0x3D,
		kCombat_Voice_Power_End_Long = 0x3E,
		kCombat_Voice_Power_End = 0x3E,
		kDetection_Alert_Idle = 0x3F,
		kDetection_Lost_Idle = 0x40,
		kDetection_Normal_To_Alert = 0x41,
		kDetection_Normal_To_Combat = 0x42,
		kDetection_Normal_To_Lost = 0x43,
		kDetection_Alert_To_Normal = 0x44,
		kDetection_Alert_To_Combat = 0x45,
		kDetection_Combat_To_Normal = 0x46,
		kDetection_Combat_To_Lost = 0x47,
		kDetection_Lost_To_Normal = 0x48,
		kDetection_Lost_To_Combat = 0x49,
		kDetection_Detect_Friend_Die = 0x4A,
		kService_Refusal = 0x4B,
		kService_Repair = 0x4C,
		kService_Travel = 0x4D,
		kService_Training = 0x4E,
		kService_Barter_Exit = 0x4F,
		kService_Repair_Exit = 0x50,
		kService_Recharge = 0x51,
		kService_Recharge_Exit = 0x52,
		kService_Training_Exit = 0x53,
		kMisc_Observe_Combat = 0x54,
		kMisc_Corpse = 0x55,
		kMisc_Time_To_Go = 0x56,
		kMisc_Goodbye = 0x57,
		kMisc_Hello = 0x58,
		kMisc_Player_Action_Swing_Melee_Weapon = 0x59,
		kMisc_Player_Action_Shoot_Bow = 0x5A,
		kMisc_Player_Action_Z_Key_Object = 0x5B,
		kMisc_Player_Action_Jumping = 0x5C,
		kMisc_Player_Action_Knocking_Over_Objects = 0x5D,
		kMisc_Player_Action_Destroy_Object = 0x5E,
		kMisc_Player_Action_Stand_On_Furniture = 0x5F,
		kMisc_Player_Action_Locked_Object = 0x60,
		kMisc_Player_Action_Pickpocket = 0x61,
		kMisc_Pursue_Idle = 0x62,
		kMisc_InfoData = 0x63,
		kMisc_SceneChoice = 0x64,
		kMisc_Player_Action_Cast_Projectile_Spell = 0x65,
		kMisc_Player_Action_Cast_Self_Spell = 0x66,
		kMisc_Player_Action_Shout = 0x67,
		kMisc_Idle = 0x68,
		kMisc_Breath_Sprint_Sound = 0x69,
		kMisc_Breath_Enter_Bow_Zoom_Sound = 0x6A,
		kMisc_Breath_Exit_Bow_Zoom_Sound = 0x6B,
		kMisc_Actor_Collide_With_Actor = 0x6C,
		kMisc_Player_Iron_Sights = 0x6D,
		kMisc_Out_Off_Breath_Sound = 0x6E,
		kMisc_Combat_Grunt = 0x6F,
		kMisc_Breath_Leave_Water = 0x70,
		kMisc_Impatient_Positive = 0x71,
		kMisc_Impatient_Negative = 0x72,
		kMisc_Impatient_Neutral = 0x73,
		kMisc_Impatient_Question = 0x74,
		kMisc_Waiting_Player_Input = 0x75,
		kMisc_Greeting = 0x76,
		kMisc_Player_Activate_Door = 0x77,
		kMisc_Player_Activate_Terminals = 0x78,
		kMisc_Player_Activate_Furniture = 0x79,
		kMisc_Player_Activate_Activators = 0x7A,
		kMisc_Player_Activate_Container = 0x7B,
		kMisc_Player_Aquire_Featured_Item = 0x7C,
	};

	class __declspec(novtable) BGSDialogueBranch :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSDialogueBranch };
		static constexpr auto VTABLE{ VTABLE::BGSDialogueBranch };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kDLBR };

		// members
		std::uint32_t                             flags;          // 20
		TESQuest*                                 quest;          // 28
		TESTopic*                                 startingTopic;  // 30
		REX::EnumSet<DIALOGUE_TYPE, std::int32_t> type;           // 38
	};
	static_assert(sizeof(BGSDialogueBranch) == 0x40);

	class __declspec(novtable) BGSMusicTrackFormWrapper :
		public TESForm,       // 00
		public BSIMusicTrack  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMusicTrackFormWrapper };
		static constexpr auto VTABLE{ VTABLE::BGSMusicTrackFormWrapper };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMUST };

		// members
		BGSMusicTrack* trackImpl;  // 30
	};
	static_assert(sizeof(BGSMusicTrackFormWrapper) == 0x38);

	class __declspec(novtable) TESWordOfPower :
		public TESForm,     // 00
		public TESFullName  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWordOfPower };
		static constexpr auto VTABLE{ VTABLE::TESWordOfPower };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kWOOP };

		// members
		BGSLocalizedString translation;  // 30
	};
	static_assert(sizeof(TESWordOfPower) == 0x38);

	class __declspec(novtable) TESShout :
		public TESForm,               // 00
		public TESFullName,           // 20
		public BGSMenuDisplayObject,  // 30
		public BGSEquipType,          // 40
		public TESDescription         // 50
	{
	public:
		static constexpr auto RTTI{ RTTI::TESShout };
		static constexpr auto VTABLE{ VTABLE::TESShout };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSHOU };

		struct Variation
		{
		public:
			// members
			TESWordOfPower* word;          // 00
			SpellItem*      spell;         // 08
			float           recoveryTime;  // 10
		};
		static_assert(sizeof(Variation) == 0x18);

		struct VariationIDs
		{
			enum VariationID : std::uint32_t
			{
				kNone = static_cast<std::underlying_type_t<VariationID>>(-1),
				kOne = 0,
				kTwo,
				kThree,

				kTotal
			};
		};
		using VariationID = VariationIDs::VariationID;

		// members
		Variation variations[3];  // 68
	};
	static_assert(sizeof(TESShout) == 0xB0);

	class __declspec(novtable) BGSEquipSlot :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEquipSlot };
		static constexpr auto VTABLE{ VTABLE::BGSEquipSlot };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kEQUP };

		/**
		 * The slot among this slot's parents that has an equip index and no parents of its own, null without one.
		 */
		[[nodiscard]] BGSEquipSlot* GetBaseSlot(std::uint32_t a_index)
		{
			using func_t = decltype(&BGSEquipSlot::GetBaseSlot);
			static REL::Relocation<func_t> func{ REL::RelocationID(133107, 2206322) };  // VR: tested
			return func(this, a_index);
		}

		// members
		BSTArray<BGSEquipSlot*> parentSlots;          // 20
		std::uint32_t           flags;                // 38
		ActorValueInfo*         conditionActorValue;  // 40
	};
	static_assert(sizeof(BGSEquipSlot) == 0x48);

	class __declspec(novtable) BGSRelationship :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSRelationship };
		static constexpr auto VTABLE{ VTABLE::BGSRelationship };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kRELA };

		enum class RELATIONSHIP_LEVEL
		{
			kLover = 0,
			kAlly = 1,
			kConfidant = 2,
			kFriend = 3,
			kAcquaintance = 4,
			kRival = 5,
			kFoe = 6,
			kEnemy = 7,
			kArchnemesis = 8,
			kCount = 9,
		};

		[[nodiscard]] RELATIONSHIP_LEVEL GetRelationshipLevel() const noexcept { return static_cast<RELATIONSHIP_LEVEL>(packedData & 0x7FFFFFFF); }

		// members
		TESNPC*             npc1;        // 20
		TESNPC*             npc2;        // 28
		BGSAssociationType* assocType;   // 30
		std::uint32_t       packedData;  // 38
	};
	static_assert(sizeof(BGSRelationship) == 0x40);

	struct BGSScenePhase
	{
	public:
		/**
		 * Whether the phase's start conditions hold, run on the player with the scene's parent quest.
		 */
		[[nodiscard]] bool CheckStartConditions(BGSScene* a_scene)
		{
			using func_t = decltype(&BGSScenePhase::CheckStartConditions);
			static REL::Relocation<func_t> func{ REL::RelocationID(943546, 2207058) };  // VR: tested
			return func(this, a_scene);
		}

		/**
		 * Starts phase a_index of a_scene unless it is active: when its start conditions hold and its start fragment
		 * isn't queued (scriptEndRun), queues it and returns false; once runEnd is set, makes it active and returns true.
		 */
		bool StartPhase(BGSScene* a_scene, std::uint32_t a_index)
		{
			using func_t = decltype(&BGSScenePhase::StartPhase);
			static REL::Relocation<func_t> func{ REL::RelocationID(1330164, 2207055) };  // VR: tested
			return func(this, a_scene, a_index);
		}

		/**
		 * Ends active phase a_index of a_scene: when its completion conditions hold (or it has none and a_force) and its
		 * end fragment isn't queued, queues it and returns false; once runEnd is set, clears active and returns true.
		 */
		bool EndPhase(BGSScene* a_scene, std::uint32_t a_index, bool a_force)
		{
			using func_t = decltype(&BGSScenePhase::EndPhase);
			static REL::Relocation<func_t> func{ REL::RelocationID(957325, 2207056) };  // VR: tested
			return func(this, a_scene, a_index, a_force);
		}

		/**
		 * The save's writer of the phase: runEnd, scriptEndRun, then active, one byte each. It uses only the buffer's
		 * BGSSaveGameBuffer part.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer)
		{
			using func_t = decltype(&BGSScenePhase::SaveGame);
			static REL::Relocation<func_t> func{ REL::VariantID(1022926, 2207060, 0x58A2B0) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * The save's reader of the phase: the three bytes SaveGame wrote, in its order (BGSLoadGameBuffer::LoadDataEndian).
		 */
		void LoadGame(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&BGSScenePhase::LoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1555270, 2207059) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * Clears active, scriptEndRun and runEnd; a_buffer isn't read. BGSScene's revert and SetSceneActive run it.
		 */
		void Revert(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&BGSScenePhase::Revert);
			static REL::Relocation<func_t> func{ REL::RelocationID(1102605, 2207061) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * The phase fragment's completion callback: sets runEnd of phase a_phaseIndex of the scene with form ID a_sceneID,
		 * only while that scene is active (BGSScene::BOOL_BITS::kActive) and the index is in range.
		 */
		static void ScriptCallback(std::uint32_t a_sceneID, std::uint32_t a_phaseIndex)
		{
			using func_t = decltype(&BGSScenePhase::ScriptCallback);
			static REL::Relocation<func_t> func{ REL::VariantID(771011, 2207057, 0x58A1C0) };  // VR: tested
			return func(a_sceneID, a_phaseIndex);
		}

		// members
		TESCondition  startConditions;       // 00
		TESCondition  completionConditions;  // 08
		std::uint16_t phaseFlags;            // 10
		bool          active;                // 12
		bool          scriptEndRun;          // 13
		bool          runEnd;                // 14
	};
	static_assert(sizeof(BGSScenePhase) == 0x18);

	/**
	 * A scene actor's flag: an index into BGSScene::actorFlags, two bits per flag.
	 */
	enum class SCENE_ACTOR_FLAG : std::uint32_t
	{
		kNoPlayerActivation = 0x0,
		kOption = 0x1,
		kRunOnlyScenePackages = 0x2,
		kNoCommandState = 0x3,
		kCount = 0x4
	};

	class __declspec(novtable) BGSScene :
		public TESForm,          // 00
		public IKeywordFormBase  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSScene };
		static constexpr auto VTABLE{ VTABLE::BGSScene };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSCEN };

		// The bits of flags, by index.
		enum class FLAG
		{
			kBeginOnQuestStart = 0x0,
			kStopQuestOnEnd = 0x1,
			kShowAllTextInEditor = 0x2,
			kRepeats = 0x3,
			kInterruptible = 0x4,
			kPlayerDialogue = 0x5,
			kNoPlayerExitDialogue = 0x6,
			kPlayerRadioStation = 0x7,
			kBroadCastScene = 0x8,
			kPauseActorsCurrentSceneinDialogue = 0x9,
			kLookAhead = 0xA,
			kAllowDialogueCamera = 0xB,
			kNoFollowerIdleChatter = 0xC,
		};

		// The bits of niFlags: the scene's state.
		enum class BOOL_BITS
		{
			kActive = 0x1,
			kPhaseActionDone = 0x2,
			kPauseScene = 0x4,
			kSceneScriptFinished = 0x8,
			kNeedsToEnd = 0x10,
			kRandom = 0x20,
			kCombatPause = 0x40,
			kDialoguePause = 0x80,
			kObserveCombatPause = 0x100,
			kPlayerWalkedAway = 0x200,
			kNoUpdate = 0x400,
			kInheritedPhases = 0x800,
			kQueueActive = 0x100000,
			kSceneJumpActive = 0x200000,
			kGamePause = 0x400000,
		};

		/**
		 * Resets each of the scene's actions (slot 0D of each, with false).
		 */
		void ResetAllSceneActions()
		{
			using func_t = decltype(&BGSScene::ResetAllSceneActions);
			static REL::Relocation<func_t> func{ REL::RelocationID(1356678, 2206864) };  // VR: tested
			return func(this);
		}

		/**
		 * Starts the scene (true) or ends it (false); either clears BOOL_BITS::kQueueActive first.
		 */
		void SetSceneActive(bool a_active)
		{
			using func_t = decltype(&BGSScene::SetSceneActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(820354, 2206845) };  // VR: tested
			return func(this, a_active);
		}

		/**
		 * The scene's actor alias IDs: those of the last scene in its template chain (templateScene), else actors.
		 */
		[[nodiscard]] BSTArray<std::uint32_t>* GetActors()
		{
			using func_t = decltype(&BGSScene::GetActors);
			static REL::Relocation<func_t> func{ REL::RelocationID(215023, 2206830) };  // VR: tested
			return func(this);
		}

		/**
		* Copies the phases and actions of the scene's template (templateScene) into it, once: the engine sets flag
		* 0x800 at +0x28 after; the record loader calls it.
		*/
		void CopyInheritedPhasesAndActions()
		{
			using func_t = decltype(&BGSScene::CopyInheritedPhasesAndActions);
			static REL::Relocation<func_t> func{ REL::RelocationID(1106085, 2206829) };  // VR: tested
			return func(this);
		}

		/**
		 * The number of the scene's actor alias IDs (GetActors).
		 */
		[[nodiscard]] std::uint32_t GetActorCount()
		{
			using func_t = decltype(&BGSScene::GetActorCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1092339, 2206831) };  // VR: tested
			return func(this);
		}

		/**
		 * The reference of the alias that spoke last (speakerID): the player's handle for 0xFFFFFFFE, else the parent
		 * quest's aliased reference (TESQuest::GetAliasedRef).
		 */
		BSPointerHandle<TESObjectREFR>* GetLastSpeaker(BSPointerHandle<TESObjectREFR>* a_result)
		{
			using func_t = decltype(&BGSScene::GetLastSpeaker);
			static REL::Relocation<func_t> func{ REL::RelocationID(71349, 2206853) };  // VR: tested
			return func(this, a_result);
		}

		/**
		 * The scene's target reference (targetRef).
		 */
		BSPointerHandle<TESObjectREFR>* GetLastTarget(BSPointerHandle<TESObjectREFR>* a_result) const
		{
			using func_t = decltype(&BGSScene::GetLastTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(1467139, 2206855) };  // VR: tested
			return func(this, a_result);
		}

		/**
		 * Sets speakerID, the alias that spoke last, but only in a player dialogue scene or one that allows the
		 * dialogue camera (QAllowDialogueCamera).
		 */
		void SetLastSpeakerID(std::uint32_t a_aliasID)
		{
			using func_t = decltype(&BGSScene::SetLastSpeakerID);
			static REL::Relocation<func_t> func{ REL::RelocationID(683136, 2206854) };  // VR: tested
			return func(this, a_aliasID);
		}

		/**
		 * Whether the scene is a player dialogue scene (FLAG::kPlayerDialogue of the last scene of its template chain).
		 */
		[[nodiscard]] bool QPlayerDialogueScene() const
		{
			using func_t = decltype(&BGSScene::QPlayerDialogueScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(1206086, 2196793) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the dialogue camera may run in the scene: FLAG::kAllowDialogueCamera, read inverted in a player dialogue
		 * scene.
		 */
		[[nodiscard]] bool QAllowDialogueCamera() const
		{
			using func_t = decltype(&BGSScene::QAllowDialogueCamera);
			static REL::Relocation<func_t> func{ REL::RelocationID(1565420, 2206931) };  // VR: tested
			return func(this);
		}

		/**
		 * The actor alias ID under which a reference plays in the scene (the parent quest's alias that holds it),
		 * 0xFFFFFFFF when it plays in none.
		 */
		[[nodiscard]] std::uint32_t GetReferencesSceneID(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&BGSScene::GetReferencesSceneID);
			static REL::Relocation<func_t> func{ REL::RelocationID(396844, 2206871) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Sets or clears BOOL_BITS::kPlayerWalkedAway, unless the scene (or its template) has FLAG::kNoPlayerExitDialogue;
		 * the dialogue menu calls it when the player leaves a conversation.
		 */
		void SetPlayerWalkAway(bool a_walkedAway)
		{
			using func_t = decltype(&BGSScene::SetPlayerWalkAway);
			static REL::Relocation<func_t> func{ REL::RelocationID(586676, 2206861) };  // VR: tested
			return func(this, a_walkedAway);
		}

		/**
		 * Ends the current actions of a type (a BGSSceneAction::SCENE_ACTION_TYPE) that a reference plays in the scene,
		 * as TESObjectREFR::SetCurrentSceneActionComplete does.
		 */
		void SetCurrentActionComplete(TESObjectREFR* a_ref, std::uint32_t a_actionType)
		{
			using func_t = decltype(&BGSScene::SetCurrentActionComplete);
			static REL::Relocation<func_t> func{ REL::RelocationID(523816, 2206849) };  // VR: tested
			return func(this, a_ref, a_actionType);
		}
		/**
		 * The scene's actor flags (SCENE_ACTOR_FLAG, two bits each): those of the last scene of its template chain.
		 */
		[[nodiscard]] BSTArray<std::uint32_t>* GetActorFlags()
		{
			using func_t = decltype(&BGSScene::GetActorFlags);
			static REL::Relocation<func_t> func{ REL::RelocationID(121642, 2206832) };  // VR: tested
			return func(this);
		}

		/**
		 * The scene's actor progression flags: those of the last scene of its template chain.
		 */
		[[nodiscard]] BSTArray<std::uint32_t>* GetActorProgressionFlags()
		{
			using func_t = decltype(&BGSScene::GetActorProgressionFlags);
			static REL::Relocation<func_t> func{ REL::VariantID(998893, 2206833, 0x5776F0) };  // VR: tested
			return func(this);
		}

		/**
		 * The first action whose uniqueID (its low 30 bits) is a_id, null when none.
		 */
		[[nodiscard]] BGSSceneAction* GetActionFromID(std::uint32_t a_id)
		{
			using func_t = decltype(&BGSScene::GetActionFromID);
			static REL::Relocation<func_t> func{ REL::RelocationID(853833, 2206827) };  // VR: tested
			return func(this, a_id);
		}

		/**
		 * Whether the action a_id (GetActionFromID) has completed: its status's kComplete bit; false without the action.
		 */
		[[nodiscard]] bool GetSceneActionComplete(std::uint32_t a_id)
		{
			using func_t = decltype(&BGSScene::GetSceneActionComplete);
			static REL::Relocation<func_t> func{ REL::RelocationID(430242, 2206850) };  // VR: tested
			return func(this, a_id);
		}

		/**
		 * How far the action a_id (GetActionFromID) has got, as the action's own slot 11 gives it; 0 without the action.
		 */
		[[nodiscard]] float GetSceneActionPercent(std::uint32_t a_id)
		{
			using func_t = decltype(&BGSScene::GetSceneActionPercent);
			static REL::Relocation<func_t> func{ REL::RelocationID(164600, 2206851) };  // VR: tested
			return func(this, a_id);
		}

		/**
		 * The two quest stages the engine keeps for the scene in a map of its own (not in the form); both are the
		 * engine's default stage value while it keeps none.
		 */
		void GetQuestStages(std::uint16_t& a_first, std::uint16_t& a_second) const
		{
			using func_t = decltype(&BGSScene::GetQuestStages);
			static REL::Relocation<func_t> func{ REL::RelocationID(294166, 2206834) };  // VR: tested
			return func(this, a_first, a_second);
		}

		/**
		 * Sets the two quest stages GetQuestStages reads; both at the default stage value remove the scene's entry.
		 */
		void SetQuestStages(std::uint16_t a_first, std::uint16_t a_second)
		{
			using func_t = decltype(&BGSScene::SetQuestStages);
			static REL::Relocation<func_t> func{ REL::RelocationID(812742, 2206835) };  // VR: tested
			return func(this, a_first, a_second);
		}

		/**
		 * Changes the scene's state for a progression event: a_type 1 is a pause by a_actionType (1 combat, 2 dialogue,
		 * 3 observing combat; BOOL_BITS::kCombatPause, kDialoguePause, kObserveCombatPause), set while !a_clear and
		 * lifted with a_clear on an active scene, which runs again once no pause is left; a_type 2 with !a_clear sets
		 * BOOL_BITS::kQueueActive.
		 */
		void EvaluateProgressionFlag(std::uint32_t a_type, bool a_clear, std::uint32_t a_actionType)
		{
			using func_t = decltype(&BGSScene::EvaluateProgressionFlag);
			static REL::Relocation<func_t> func{ REL::RelocationID(1365738, 2206844) };  // VR: tested
			return func(this, a_type, a_clear, a_actionType);
		}

		/**
		 * Ends (EndAction) each running action that a_ref plays.
		 */
		void CompleteActionforRef(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&BGSScene::CompleteActionforRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(408888, 2206842) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Ends every running action (EndAction; marked complete first when its actor is gone and it doesn't loop), then
		 * calls each action's slot 0F with the scene.
		 */
		void StopAllActions()
		{
			using func_t = decltype(&BGSScene::StopAllActions);
			static REL::Relocation<func_t> func{ REL::RelocationID(1471900, 2206879) };  // VR: tested
			return func(this);
		}

		/**
		 * Marks every action whose endPhase is below a_phase as no longer running (and complete unless it loops), then
		 * sets currentActivePhase to 0xFFFFFFFF.
		 */
		void CompleteAllActions(std::uint32_t a_phase)
		{
			using func_t = decltype(&BGSScene::CompleteAllActions);
			static REL::Relocation<func_t> func{ REL::RelocationID(825008, 2206865) };  // VR: tested
			return func(this, a_phase);
		}

		/**
		* The scene's update while it runs (TESQuest::RunActiveScenes calls it): checks its conditions and actors,
		* steps the current phase's actions, and ends or advances the scene.
		*/
		void RunScene()
		{
			using func_t = decltype(&BGSScene::RunScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(1103094, 2206837) };  // VR: tested
			return func(this);
		}

		/**
		* Starts or ends the scene by its state: a start checks its actors can run it, gives them the scene, sets the
		* quest stage, sends TESSceneEvent and restarts the current phase's actions.
		*/
		void StartOrEndScene()
		{
			using func_t = decltype(&BGSScene::StartOrEndScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(264, 2206836) };  // VR: tested
			return func(this);
		}

		/**
		* Gives every actor of the scene the scene as its current one (a_add true) or takes it away
		* (TESObjectREFR::SetCurrentScene).
		*/
		void AddorRemoveSceneOnActors(bool a_add)
		{
			using func_t = decltype(&BGSScene::AddorRemoveSceneOnActors);
			static REL::Relocation<func_t> func{ REL::RelocationID(314420, 2206880) };  // VR: tested
			return func(this, a_add);
		}

		/**
		* Restarts the running actions of the current phase that the actor in alias a_aliasID plays, after giving the
		* alias's reference the scene again.
		*/
		void RestartActiveActionForAlias(std::uint32_t a_aliasID)
		{
			using func_t = decltype(&BGSScene::RestartActiveActionForAlias);
			static REL::Relocation<func_t> func{ REL::RelocationID(537704, 2206848) };  // VR: tested
			return func(this, a_aliasID);
		}

		/**
		* Calls StartAction again on each running action (status bit 0 set, bit 1 clear) that isn't a dialogue, player
		* dialogue or NPC response action; no EndAction comes before it.
		*/
		void RestartAllCurrentPhaseActions()
		{
			using func_t = decltype(&BGSScene::RestartAllCurrentPhaseActions);
			static REL::Relocation<func_t> func{ REL::RelocationID(1312564, 2206877) };  // VR: tested
			return func(this);
		}

		/**
		 * Resets the speech challenge state of each player dialogue action's response topics
		 * (BGSSceneActionPlayerDialogue::ResetSpeechChallengeInfo).
		 */
		void ResetSpeechChallengeInfos()
		{
			using func_t = decltype(&BGSScene::ResetSpeechChallengeInfos);
			static REL::Relocation<func_t> func{ REL::RelocationID(1450292, 2206863) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the scene's actors can run it now (each actor alias's reference checked; for a player dialogue scene,
		 * also the game's dialogue state). Calls SetSceneRandomDialoguePack first. An actor in another scene is taken out of
		 * it when that one is over or can be broken off. A random scene also has to wait for the one before it, and sets the
		 * wait for the next.
		 */
		[[nodiscard]] bool CanActorsRunScene()
		{
			using func_t = decltype(&BGSScene::CanActorsRunScene);
			static REL::Relocation<func_t> func{ REL::RelocationID(796086, 2206838) };  // VR: checked
			return func(this);
		}

		/**
		 * Moves currentActivePhase forward to the first phase from it whose phaseFlags has bit 0 (the phase count when
		 * none has): where the scene goes when the player walks away.
		 */
		void StartWalkAway()
		{
			using func_t = decltype(&BGSScene::StartWalkAway);
			static REL::Relocation<func_t> func{ REL::VariantID(838743, 2206862, 0x5799A0) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives each running radio action that a_ref plays the sound a_sound with the sound ID a_soundID
		 * (BGSSceneActionRadio::topicSound and soundID).
		 */
		void SetSoundForRadioAction(TESObjectREFR* a_ref, BGSSoundDescriptorForm* a_sound, std::uint32_t a_soundID)
		{
			using func_t = decltype(&BGSScene::SetSoundForRadioAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1156723, 2206867) };  // VR: tested
			return func(this, a_ref, a_sound, a_soundID);
		}

		/**
		 * On an active scene: each actor alias's reference whose GetCurrentScene is this one gets
		 * StopCurrentDialogue(false), then the engine's dialogue for the scene's form ID is ended.
		 */
		void EndAllSceneDialogue()
		{
			using func_t = decltype(&BGSScene::EndAllSceneDialogue);
			static REL::Relocation<func_t> func{ REL::RelocationID(904456, 2206866) };  // VR: checked
			return func(this);
		}

		/**
		 * The player's field of view the running dialogue actions ask for: written to a_out and returned (0 when none).
		 */
		float GetDialogueActionPlayerFOV(float& a_out)
		{
			using func_t = decltype(&BGSScene::GetDialogueActionPlayerFOV);
			static REL::Relocation<func_t> func{ REL::VariantID(329568, 2206841, 0x578290) };  // VR: tested
			return func(this, a_out);
		}

		/**
		 * Whether a_action is the only action that can't end on its own (slot 09 false) and isn't complete among those
		 * of the scene with its endPhase.
		 */
		[[nodiscard]] bool GetOnlyStartSceneActionActiveInPhase(BGSSceneActionStartScene* a_action)
		{
			using func_t = decltype(&BGSScene::GetOnlyStartSceneActionActiveInPhase);
			static REL::Relocation<func_t> func{ REL::RelocationID(265520, 2206868) };  // VR: tested
			return func(this, a_action);
		}

		/**
		 * Whether a running action of the scene runs a_package on a_actor (BGSSceneAction::IsPackageActive of each).
		 */
		[[nodiscard]] bool IsScenePackageActionActive(TESPackage* a_package, Actor* a_actor)
		{
			using func_t = decltype(&BGSScene::IsScenePackageActionActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(762459, 2206856) };  // VR: tested
			return func(this, a_package, a_actor);
		}

		/**
		 * For a random scene (BOOL_BITS::kRandom) only: counts the wait for the next random scene down. When that is over
		 * and the actors of its first two actor aliases are loaded and free, starts them talking, or sets
		 * BOOL_BITS::kQueueActive when they can't.
		 */
		void SetSceneRandomDialoguePack()
		{
			using func_t = decltype(&BGSScene::SetSceneRandomDialoguePack);
			static REL::Relocation<func_t> func{ REL::RelocationID(924157, 2206847) };  // VR: checked
			return func(this);
		}

		/**
		 * Hands a_actor's running package action (the first running action a_actor plays that is a package action) its
		 * package again; nothing when it has none.
		 */
		void CheckforScenePackage(Actor* a_actor)
		{
			using func_t = decltype(&BGSScene::CheckforScenePackage);
			static REL::Relocation<func_t> func{ REL::VariantID(595788, 2206840, 0x578260) };  // VR: checked
			return func(this, a_actor);
		}

		/**
		 * The scene fragment's completion callback: sets BOOL_BITS::kSceneScriptFinished on the form with ID a_sceneID
		 * while its kActive bit is set (the form's type isn't checked).
		 */
		static void ScriptCallback(std::uint32_t a_sceneID)
		{
			using func_t = decltype(&BGSScene::ScriptCallback);
			static REL::Relocation<func_t> func{ REL::VariantID(337217, 2206852, 0x579050) };  // VR: tested
			return func(a_sceneID);
		}

		/**
		 * Shows the speech challenge of the player dialogue the scene is at, with its choices. False when it has none to show.
		 */
		bool DisplayPlayerSpeechChallenge()
		{
			using func_t = decltype(&BGSScene::DisplayPlayerSpeechChallenge);
			static REL::Relocation<func_t> func{ REL::RelocationID(1526859, 2206872) };  // VR: tested
			return func(this);
		}

		/**
		 * What happens to an actor of a running scene from outside of it.
		 */
		enum class ACTOR_ACTION_TYPE : std::uint32_t
		{
			kDeath = 0,
			kCombat = 1,
			kDialogue = 2,
			kPackageInterrupt = 3
		};

		/**
		 * What the scene does about it.
		 */
		enum class PROGRESSION_TYPE : std::uint32_t
		{
			kNone = 0,
			kFirst = 1,
			kSecond = 2
		};

		/**
		 * Whether one of the scene's actors has a flag, by the scene's own list or the one of the scene it is a
		 * template of. kOption is also true for an alias whose own flag says so.
		 */
		[[nodiscard]] bool ComputeSceneActorFlagValue(TESObjectREFR* a_actor, SCENE_ACTOR_FLAG a_flag)
		{
			using func_t = decltype(&BGSScene::ComputeSceneActorFlagValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(55778, 2206828) };  // VR: tested
			return func(this, a_actor, a_flag);
		}

		/**
		 * Tells the scene that something has happened to one of its actors: it pauses, goes on or ends as the actor's
		 * progression flags ask for. a_ended is true when the action is over.
		 */
		void EvaluateOutsideActorAction(TESObjectREFR* a_actor, ACTOR_ACTION_TYPE a_action, bool a_ended)
		{
			using func_t = decltype(&BGSScene::EvaluateOutsideActorAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(315787, 2206843) };  // VR: checked
			return func(this, a_actor, a_action, a_ended);
		}

		/**
		 * The middle of the scene's actors, by their bounds. The player is never counted: the engine doesn't read a_withPlayer.
		 */
		[[nodiscard]] NiPoint3 FindSceneCenterPoint(bool a_withPlayer)
		{
			using func_t = decltype(&BGSScene::FindSceneCenterPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(344859, 2206869) };  // VR: checked
			return func(this, a_withPlayer);
		}

		/**
		 * What the scene does when an action happens to the actor with an alias ID: the first of the two bits that is
		 * set for it, kNone when neither is.
		 */
		[[nodiscard]] PROGRESSION_TYPE GetSceneProgressionType(std::uint32_t a_aliasID, ACTOR_ACTION_TYPE a_action)
		{
			using func_t = decltype(&BGSScene::GetSceneProgressionType);
			static REL::Relocation<func_t> func{ REL::RelocationID(269995, 2206823) };  // VR: tested
			return func(this, a_aliasID, a_action);
		}

		// members
		NiTFlags<std::uint32_t, BGSScene> niFlags;                 // 28 BOOL_BITS
		BSTArray<BGSScenePhase*>          phases;                  // 30
		BSTArray<std::uint32_t>           actors;                  // 48
		BSTArray<std::uint32_t>           actorFlags;              // 60
		BSTArray<std::uint32_t>           actorProgressionFlags;   // 78
		BSTArray<BGSSceneAction*>         actions;                 // 90
		TESQuest*                         parentQuest;             // A8
		BGSScene*                         templateScene;           // B0
		std::uint32_t                     flags;                   // B8 bits by FLAG
		TESCondition                      repeatConditions;        // C0
		std::uint32_t                     speakerID;               // C8
		std::uint32_t                     currentActivePhase;      // CC
		std::uint32_t                     startPhase;              // D0
		float                             randomSceneTimer;        // D4
		float                             maxREFDistanceCenter;    // D8
		ObjectRefHandle                   targetRef;               // DC
		bool                              shouldNotRotateToTrack;  // E0
	};
	static_assert(sizeof(BGSScene) == 0xE8);

	class __declspec(novtable) BGSAssociationType :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAssociationType };
		static constexpr auto VTABLE{ VTABLE::BGSAssociationType };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kASTP };

		// The first index of associationLabel. The second is the member's SEX.
		enum class Member
		{
			kParent = 0,
			kChild = 1,
			kCount = 2,
		};

		// The bits of flags.
		enum class Flags : std::uint32_t
		{
			kFamily = 1 << 0,
		};

		// members
		BSFixedStringCS associationLabel[2][2];  // 20
		std::uint32_t   flags;                   // 40
	};
	static_assert(sizeof(BGSAssociationType) == 0x48);

	class __declspec(novtable) BGSOutfit :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSOutfit };
		static constexpr auto VTABLE{ VTABLE::BGSOutfit };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kOTFT };

		// members
		BSTArray<TESForm*> outfitItems;  // 20
	};
	static_assert(sizeof(BGSOutfit) == 0x38);

	class __declspec(novtable) BGSMaterialObject :
		public TESForm,          // 00
		public TESModel,         // 20
		public BSMaterialObject  // 50
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMaterialObject };
		static constexpr auto VTABLE{ VTABLE::BGSMaterialObject };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMATO };

		struct FILE_DATA
		{
		public:
			// members
			std::int8_t*  nuffer;      // 00
			std::uint32_t bufferSize;  // 08
		};
		static_assert(sizeof(FILE_DATA) == 0x10);

		// members
		BSTArray<FILE_DATA> fileData;  // A0
	};
	static_assert(sizeof(BGSMaterialObject) == 0xB8);

	class __declspec(novtable) BGSMovementType :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMovementType };
		static constexpr auto VTABLE{ VTABLE::BGSMovementType };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMOVT };

		// members
		Movement::TypeData movementTypeData;  // 20
	};
	static_assert(sizeof(BGSMovementType) == 0xA0);

	class __declspec(novtable) BGSSoundDescriptorForm :
		public TESForm,            // 00
		public BSISoundDescriptor  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSoundDescriptorForm };
		static constexpr auto VTABLE{ VTABLE::BGSSoundDescriptorForm };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSNDR };

		[[nodiscard]] bool GetIsLoop() const
		{
			using func_t = decltype(&BGSSoundDescriptorForm::GetIsLoop);
			static REL::Relocation<func_t> func{ REL::RelocationID(13527, 2203593) };  // VR: tested
			return func(this);
		}

		// members
		BGSSoundDescriptor* impl;  // 28
	};
	static_assert(sizeof(BGSSoundDescriptorForm) == 0x30);

	class __declspec(novtable) BGSSoundCategory :
		public TESForm,          // 00
		public TESFullName,      // 20
		public BSISoundCategory  // 30
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSoundCategory };
		static constexpr auto VTABLE{ VTABLE::BGSSoundCategory };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSNCT };

		// members
		BGSSoundCategory* parentCategory;       // 38
		BGSSoundCategory* sliderCategory;       // 40
		float             volumeMult;           // 48
		float             snapshotMult;         // 4C
		float             currCompressionMult;  // 50
		float             fullyCompressedMult;  // 54
		float             frequencyMult;        // 58
		float             minFrequencyMult;     // 5C
		std::uint32_t     appFlags;             // 60
		std::uint16_t     attenuation[6];       // 64
		std::uint16_t     stateFlags;           // 70
		std::uint16_t     staticMult;           // 72
		std::uint16_t     defaultMenuValue;     // 74
	};
	static_assert(sizeof(BGSSoundCategory) == 0x78);

	class __declspec(novtable) BGSSoundOutput :
		public TESForm,             // 00
		public BSISoundOutputModel  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSoundOutput };
		static constexpr auto VTABLE{ VTABLE::BGSSoundOutput };
		struct DynamicAttenuationCharacteristics;
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSOPM };

		enum class SPEAKER_OUTPUT_MODE;

		struct DynamicAttenuationCharacteristics;
		struct SpeakerArrays;

		// members
		DynamicAttenuationCharacteristics*              attenuation;          // 28
		SpeakerArrays*                                  speakerOutputArrays;  // 30
		BGSAudioEffectChain*                            effectChain;          // 38
		std::uint32_t                                   flags;                // 40
		REX::EnumSet<SPEAKER_OUTPUT_MODE, std::int32_t> mode;                 // 44
		std::uint16_t                                   staticAttenuation;    // 48
	};
	static_assert(sizeof(BGSSoundOutput) == 0x50);

	class __declspec(novtable) BGSCollisionLayer :
		public TESForm,        // 00
		public TESDescription  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSCollisionLayer };
		static constexpr auto VTABLE{ VTABLE::BGSCollisionLayer };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCOLL };

		// members
		std::uint32_t                collisionIdx;  // 38
		std::uint32_t                debugColor;    // 3C
		std::uint32_t                flags;         // 40
		BSFixedString                name;          // 48
		BSTArray<BGSCollisionLayer*> collidesWith;  // 50
	};
	static_assert(sizeof(BGSCollisionLayer) == 0x68);

	class __declspec(novtable) BGSColorForm :
		public TESForm,     // 00
		public TESFullName  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSColorForm };
		static constexpr auto VTABLE{ VTABLE::BGSColorForm };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCLFM };

		// The bits of flags.
		enum class Flags : std::int32_t
		{
			kPlayable = 0x1,
			kRemappingIndex = 0x2,  // remappingIndex, not color
			kExtendedLUT = 0x4      // the CLFM record's Extended LUT flag; Fallout4.esm has forms with it
		};

		// members
		union
		{
			std::uint32_t color;
			float         remappingIndex;
		};                         // 30
		TESCondition  conditions;  // 38
		std::uint32_t flags;       // 40
	};
	static_assert(sizeof(BGSColorForm) == 0x48);

	class __declspec(novtable) BGSReverbParameters :
		public TESForm,       // 00
		public BSIReverbType  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSReverbParameters };
		static constexpr auto VTABLE{ VTABLE::BGSReverbParameters };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kREVB };

		struct ReverbParams
		{
		public:
			// members
			std::uint16_t decayTime;        // 0
			std::uint16_t hfReference;      // 2
			std::int8_t   roomFilter;       // 4
			std::int8_t   roomHFFilter;     // 5
			std::int8_t   reflections;      // 6
			std::int8_t   reverb;           // 7
			std::int8_t   decayHFRatio;     // 8
			std::int8_t   reflectionDelay;  // 9
			std::int8_t   reverbDelay;      // A
			std::int8_t   diffusionPct;     // B
			std::int8_t   densityPct;       // C
		};
		static_assert(sizeof(ReverbParams) == 0xE);

		// members
		ReverbParams  data;         // 28
		std::uint32_t reverbClass;  // 38
	};
	static_assert(sizeof(BGSReverbParameters) == 0x40);

	class __declspec(novtable) BGSPackIn :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackIn };
		static constexpr auto VTABLE{ VTABLE::BGSPackIn };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPKIN };
	};
	static_assert(sizeof(BGSPackIn) == 0x20);

	class __declspec(novtable) BGSAimModel :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAimModel };
		static constexpr auto VTABLE{ VTABLE::BGSAimModel };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kAMDL };

		struct Data
		{
		public:
			// members
			float         aimModelMinConeDegrees;             // 00
			float         aimModelMaxConeDegrees;             // 04
			float         aimModelConeIncreasePerShot;        // 08
			float         aimModelConeDecreasePerSec;         // 0C
			std::uint32_t aimModelConeDecreaseDelayMs;        // 10
			float         aimModelConeSneakMultiplier;        // 14
			float         aimModelRecoilDiminishSpringForce;  // 18
			float         aimModelRecoilDiminishSightsMult;   // 1C
			float         aimModelRecoilMaxDegPerShot;        // 20
			float         aimModelRecoilMinDegPerShot;        // 24
			float         aimModelRecoilHipMult;              // 28
			std::uint32_t aimModelRecoilShotsForRunaway;      // 2C
			float         aimModelRecoilArcDeg;               // 30
			float         aimModelRecoilArcRotateDeg;         // 34
			float         aimModelConeIronSightsMultiplier;   // 38
			float         aimModelBaseStability;              // 3C
		};
		static_assert(sizeof(Data) == 0x40);

		// members
		Data aimModelData;  // 20
	};
	static_assert(sizeof(BGSAimModel) == 0x60);

	class __declspec(novtable) BGSConstructibleObject :
		public TESForm,                 // 00
		public BGSPickupPutdownSounds,  // 20
		public TESDescription           // 38
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSConstructibleObject };
		static constexpr auto VTABLE{ VTABLE::BGSConstructibleObject };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCOBJ };

		struct ConstructibleObjectData
		{
		public:
			// members
			std::uint16_t numConstructed;    // 0
			std::uint16_t workshopPriority;  // 2
		};
		static_assert(sizeof(ConstructibleObjectData) == 0x4);

		// The first recipe that makes the form, or a form list that has it; null for none.
		[[nodiscard]] static BGSConstructibleObject* FindRecipeForCreatedForm(const TESForm* a_form)
		{
			using func_t = decltype(&BGSConstructibleObject::FindRecipeForCreatedForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(1036659, 2197324) };  // VR: tested
			return func(a_form);
		}

		[[nodiscard]] TESForm*      GetCreatedItem() const noexcept { return createdItem; }
		[[nodiscard]] std::uint16_t GetWorkshopPriority() const noexcept { return data.workshopPriority; }

		// Whether the recipe's conditions hold for the player, as they do where it has none.
		[[nodiscard]] bool PlayerPassesConditions()
		{
			using func_t = decltype(&BGSConstructibleObject::PlayerPassesConditions);
			static REL::Relocation<func_t> func{ REL::VariantID(293575, 2197318, 0x2CDE60) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a_ref's inventory has all of a_required, components counted by what holds them. a_found, null for none, gets the
		 * items it would take; a_scaleCost scales the cost as building does.
		 */
		[[nodiscard]] static bool RefHasRequiredItems(BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* a_required, TESObjectREFR& a_ref, BSScrapArray<BSTTuple<TESBoundObject*, std::uint32_t>>* a_found, bool a_scaleCost)
		{
			using func_t = decltype(&BGSConstructibleObject::RefHasRequiredItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(107365, 2197320) };  // VR: tested
			return func(a_required, a_ref, a_found, a_scaleCost);
		}

		/**
		 * The art a workshop's menu shows for the recipe instead of what it makes (the record's ANAM); null for none.
		 */
		[[nodiscard]] BGSArtObject* GetMenuArt()
		{
			using func_t = decltype(&BGSConstructibleObject::GetMenuArt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1025891, 2197315) };  // VR: tested
			return func(this);
		}

		// members
		BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* requiredItems;   // 50
		TESCondition                                                    conditions;      // 58
		TESForm*                                                        createdItem;     // 60
		BGSKeyword*                                                     benchKeyword;    // 68
		BGSConstructibleObject::ConstructibleObjectData                 data;            // 70
		BGSTypedKeywordValueArray<KeywordType::kRecipeFilter>           filterKeywords;  // 78
	};
	static_assert(sizeof(BGSConstructibleObject) == 0x88);

	namespace nsWorkbenchUtils
	{

		/**
		 * Gives back what scrapped items were worth beyond a recipe's cost: the components of a_consumed (item and count) less
		 * a_cost, to a_container, or to the player for null. With a_scaleCost the cost is taken as building charges it.
		 */
		inline void GiveSpareChangeToPlayer(const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* a_cost, BSScrapArray<BSTTuple<TESBoundObject*, std::uint32_t>>& a_consumed, TESObjectREFR* a_container, bool a_scaleCost)
		{
			using func_t = decltype(&GiveSpareChangeToPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1266109, 2223089) };  // VR: tested
			return func(a_cost, a_consumed, a_container, a_scaleCost);
		}
	}

	class __declspec(novtable) BGSMaterialSwap :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMaterialSwap };
		static constexpr auto VTABLE{ VTABLE::BGSMaterialSwap };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMSWP };

		struct Entry
		{
		public:
			// members
			BSFixedString swapMaterial;         // 00
			float         colorRemappingIndex;  // 08
		};
		static_assert(sizeof(Entry) == 0x10);

		// members
		BSTHashMap<BSFixedString, Entry> swapMap;  // 20
	};
	static_assert(sizeof(BGSMaterialSwap) == 0x50);

	class __declspec(novtable) BGSZoomData :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSZoomData };
		static constexpr auto VTABLE{ VTABLE::BGSZoomData };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kZOOM };

		// The values of Data::overlay
		enum class Overlay : std::uint32_t
		{
			kDefault = 0x0,
			kFine = 0x1,
			kDuplex = 0x2,
			kGerman = 0x3,
			kDot = 0x4,
			kMilDot = 0x5,
			kCircle = 0x6,
			kOldRangefind = 0x7,
			kModernRangefind = 0x8,
			kSvd = 0x9,
			kHandPainted = 0xA,
			kBinoculars = 0xB,
			kCross = 0xC,
			kDoubleZero = 0xD,
			kRangefinder1 = 0xE,
			kRangefinder2 = 0xF,
			kRectangle = 0x10,
			kCount = 0x11
		};

		struct Data
		{
		public:
			// members
			float         fovMult;       // 00
			std::uint32_t overlay;       // 04
			std::uint32_t isModFormID;   // 08
			NiPoint3      cameraOffset;  // 0C
		};
		static_assert(sizeof(Data) == 0x18);

		// members
		Data                   zoomData;  // 20
		TESImageSpaceModifier* isMod;     // 38
	};
	static_assert(sizeof(BGSZoomData) == 0x40);

	class __declspec(novtable) BGSInstanceNamingRules :
		public TESForm  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSInstanceNamingRules };
		static constexpr auto VTABLE{ VTABLE::BGSInstanceNamingRules };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kINNR };

		class RuleData
		{
		public:
			// members
			BGSLocalizedString text;                      // 00
			BGSKeywordForm     keywords;                  // 08
			float              compareVal;                // 28
			std::int8_t        propertyBridgeArrayIndex;  // 2C
			std::int8_t        operatorType;              // 2D
			std::uint16_t      index;                     // 2E
			bool               revert;                    // 30
		};
		static_assert(sizeof(RuleData) == 0x38);

		struct RuleSet :
			public BSTArray<RuleData>  // 00
		{
		public:
		};
		static_assert(sizeof(RuleSet) == 0x18);

		// members
		REX::EnumSet<ENUM_FORM_ID, std::int32_t> type;          // 020
		RuleSet                                  ruleSets[10];  // 028
		BSTArray<const BGSInstanceNamingRules*>  mergeSources;  // 118
	};
	static_assert(sizeof(BGSInstanceNamingRules) == 0x130);

	class __declspec(novtable) BGSSoundKeywordMapping :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSoundKeywordMapping };
		static constexpr auto VTABLE{ VTABLE::BGSSoundKeywordMapping };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kKSSM };

		// members
		BSTSet<BGSKeyword*>                                keywordSet;         // 20
		BSTHashMap<std::uint32_t, BGSSoundDescriptorForm*> reverbDescMap;      // 50
		BGSSoundDescriptorForm*                            descriptor;         // 80
		BGSSoundDescriptorForm*                            exteriorTail;       // 88
		BGSSoundDescriptorForm*                            vatsDescriptor;     // 90
		float                                              vatsDescThreshold;  // 98
	};
	static_assert(sizeof(BGSSoundKeywordMapping) == 0xA0);

	class __declspec(novtable) BGSAudioEffectChain :
		public TESForm,             // 00
		public BSIAudioEffectChain  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAudioEffectChain };
		static constexpr auto VTABLE{ VTABLE::BGSAudioEffectChain };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kAECH };

		// members
		BSTArray<BSIAudioEffectParameters*> effects;  // 28
	};
	static_assert(sizeof(BGSAudioEffectChain) == 0x40);

	class __declspec(novtable) BGSAttractionRule :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAttractionRule };
		static constexpr auto VTABLE{ VTABLE::BGSAttractionRule };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kAORU };

		struct ATTRACTION_RULE_DATA
		{
		public:
			// members
			float radius;        // 00
			float minDelay;      // 04
			float maxDelay;      // 08
			bool  requiresLOS;   // 0C
			bool  combatTarget;  // 0D
		};
		static_assert(sizeof(ATTRACTION_RULE_DATA) == 0x10);

		// members
		ATTRACTION_RULE_DATA data;          // 20
		BSFixedString        formEditorID;  // 30
	};
	static_assert(sizeof(BGSAttractionRule) == 0x38);

	class __declspec(novtable) BGSSoundCategorySnapshot :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSoundCategorySnapshot };
		static constexpr auto VTABLE{ VTABLE::BGSSoundCategorySnapshot };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSCSN };

		// members
		BSTHashMap<BGSSoundCategory*, float> categoryMult;  // 20
		std::int8_t                          priority;      // 50
	};
	static_assert(sizeof(BGSSoundCategorySnapshot) == 0x58);

	class __declspec(novtable) BGSSoundTagSet :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSoundTagSet };
		static constexpr auto VTABLE{ VTABLE::BGSSoundTagSet };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSTAG };

		// members
		BSTHashMap<BSFixedString, BGSSoundDescriptorForm*> soundTags;  // 20
	};
	static_assert(sizeof(BGSSoundTagSet) == 0x50);

	class BSLensFlareSpriteData
	{
	public:
		enum class Flags
		{
			kRotates = 0x1,
			kShrinks = 0x2
		};

		// members
		NiColor                            color;        // 00
		float                              width;        // 0C
		float                              height;       // 10
		float                              position;     // 14
		float                              angularFade;  // 18
		float                              opacity;      // 1C
		REX::EnumSet<Flags, std::uint32_t> flags;        // 20
	};
	static_assert(sizeof(BSLensFlareSpriteData) == 0x24);

	/**
	 * One sprite of a lens flare, with its texture.
	 */
	class __declspec(novtable) BSLensFlareSpriteRenderData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLensFlareSpriteRenderData };
		static constexpr auto VTABLE{ VTABLE::BSLensFlareSpriteRenderData };

		// add
		virtual void StartTextureLoad();  // 02 - requests textureName from the texture database

		// members
		BSLensFlareSpriteData data;           // 10
		BSFixedString         textureName;    // 38
		void*                 textureHandle;  // 40 - BSResource::RHandleType of BSTextureDB
		NiPointer<NiTexture>  texture;        // 48
	};
	static_assert(sizeof(BSLensFlareSpriteRenderData) == 0x50);

	/**
	 * A sprite of a BGSLensFlare form; StartTextureLoad takes the texture's name from spriteTexture.
	 */
	class __declspec(novtable) BGSLensFlareSprite :
		public BSLensFlareSpriteRenderData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSLensFlareSprite };
		static constexpr auto VTABLE{ VTABLE::BGSLensFlareSprite };

		// members
		TESTexture spriteTexture;  // 50
	};
	static_assert(sizeof(BGSLensFlareSprite) == 0x60);

	class BSLensFlareRenderData
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLensFlareRenderData };

		// members
		float                                            fadeDistRadiusScale;  // 00
		float                                            colorInfluence;       // 04
		BSTArray<NiPointer<BSLensFlareSpriteRenderData>> sprites;              // 08
		BSSpinLock                                       lock;                 // 20
		std::uint32_t                                    refCount;             // 28
	};
	static_assert(sizeof(BSLensFlareRenderData) == 0x30);

	class __declspec(novtable) BGSLensFlare :
		public TESForm,               // 00
		public BSLensFlareRenderData  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSLensFlare };
		static constexpr auto VTABLE{ VTABLE::BGSLensFlare };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLENS };
	};
	static_assert(sizeof(BGSLensFlare) == 0x50);

	class __declspec(novtable) BGSGodRays :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSGodRays };
		static constexpr auto VTABLE{ VTABLE::BGSGodRays };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kGDRY };

		struct GodRaysData
		{
		public:
			// members
			NiColor colorAir;     // 00
			NiColor colorBack;    // 0C
			NiColor colorFwd;     // 18
			float   intensity;    // 24
			float   scatterAir;   // 28
			float   scatterBack;  // 2C
			float   scatterFwd;   // 30
			float   phaseBack;    // 34
			float   phaseFwd;     // 38
		};
		static_assert(sizeof(GodRaysData) == 0x3C);

		// members
		GodRaysData data;  // 20
	};
	static_assert(sizeof(BGSGodRays) == 0x60);

	/**
	 * A TESRegionData of the engine's.
	 */
	class __declspec(novtable) TESRegionDataLandscape :
		public TESRegionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionDataLandscape };
		static constexpr auto VTABLE{ VTABLE::TESRegionDataLandscape };

		// add
		virtual bool LoadRegionDataLandscape(TESFile* a_file);  // 08
		virtual void GetCanopyShadowTexture();                  // 09 - PDB: TESRegionDataLandscape::GetCanopyShadowTexture(BSStringT<char,-1,DynamicMemoryManagementPol>&)
		virtual void SetCanopyShadowTexture();                  // 0A - PDB: TESRegionDataLandscape::SetCanopyShadowTexture(BSStringT<char,-1,DynamicMemoryManagementPol>&)

		// members
		TESTexture* icon;  // 10
	};
	static_assert(sizeof(TESRegionDataLandscape) == 0x18);

	/**
	 * A TESRegionData of the engine's.
	 */
	class __declspec(novtable) TESRegionDataGrass :
		public TESRegionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionDataGrass };
		static constexpr auto VTABLE{ VTABLE::TESRegionDataGrass };

		// add
		virtual bool LoadRegionDataGrass(TESFile* a_file);  // 08
		virtual void Unk_09();                              // 09

		// members
		TESRegionGrassObjectList* objects;  // 10
	};
	static_assert(sizeof(TESRegionDataGrass) == 0x18);

	/**
	 * A TESRegionData of the engine's.
	 */
	class __declspec(novtable) TESRegionDataSound :
		public TESRegionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionDataSound };
		static constexpr auto VTABLE{ VTABLE::TESRegionDataSound };

		// add
		virtual bool LoadRegionDataSound(TESFile* a_file);  // 08

		// members
		BGSMusicType* musicType;     // 10
		std::uint8_t  sounds[0x18];  // 18 - a BSTArray
	};
	static_assert(sizeof(TESRegionDataSound) == 0x30);

	/**
	 * A TESRegionData of the engine's.
	 */
	class __declspec(novtable) TESRegionDataWeather :
		public TESRegionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionDataWeather };
		static constexpr auto VTABLE{ VTABLE::TESRegionDataWeather };

		// add
		virtual void Unk_08();  // 08

		// members
		std::uint8_t weathers[0x10];  // 10 - a BSSimpleList
	};
	static_assert(sizeof(TESRegionDataWeather) == 0x20);

	/**
	 * A TESRegionData of the engine's.
	 */
	class __declspec(novtable) TESRegionDataMap :
		public TESRegionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionDataMap };
		static constexpr auto VTABLE{ VTABLE::TESRegionDataMap };

		// members
		BGSLocalizedString mapName;  // 10
	};
	static_assert(sizeof(TESRegionDataMap) == 0x18);

	/**
	 * A BSISoundOutputModel::BSIAttenuationCharacteristics of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) BGSSoundOutput::DynamicAttenuationCharacteristics :
		public BSISoundOutputModel::BSIAttenuationCharacteristics  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSoundOutput__DynamicAttenuationCharacteristics };
		static constexpr auto VTABLE{ VTABLE::BGSSoundOutput__DynamicAttenuationCharacteristics };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSSoundOutput::DynamicAttenuationCharacteristics) == 0x20);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) TESWeather::SkyStaticFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWeather__SkyStaticFunctor };
		static constexpr auto VTABLE{ VTABLE::TESWeather__SkyStaticFunctor };

		// add
		virtual BSContainer::ForEachResult operator()(TESObjectSTAT* a_static);  // 00
	};
	static_assert(sizeof(TESWeather::SkyStaticFunctor) == 0x8);

	/**
	 * A TESForm of the engine's. It adds no fields to TESForm.
	 */
	class __declspec(novtable) BGSReferenceGroup :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSReferenceGroup };
		static constexpr auto VTABLE{ VTABLE::BGSReferenceGroup };
	};
	static_assert(sizeof(BGSReferenceGroup) == 0x20);

	/**
	 * A TESRegionData of the engine's.
	 */
	class __declspec(novtable) TESRegionDataObjects :
		public TESRegionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionDataObjects };
		static constexpr auto VTABLE{ VTABLE::TESRegionDataObjects };

		// add
		virtual bool LoadRegionDataObjectsOld(TESFile* a_file);  // 08
		virtual bool LoadRegionDataObjects(TESFile* a_file);     // 09
		virtual void Unk_0A();                                   // 0A
		virtual void Unk_0B();                                   // 0B
		virtual void Unk_0C();                                   // 0C

		// members
		TESRegionObjectList* objects;  // 10
		std::uint64_t        unk18;    // 18
	};
	static_assert(sizeof(TESRegionDataObjects) == 0x20);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) TESObjectCELL::IDecalRefFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectCELL__IDecalRefFunctor };
		static constexpr auto VTABLE{ VTABLE::TESObjectCELL__IDecalRefFunctor };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01
	};
	static_assert(sizeof(TESObjectCELL::IDecalRefFunctor) == 0x8);

	/**
	 * A form's child forms (an idle's or a camera path's children), which CreateChildArray allocates. The engine
	 * derives it from its own NiTLargePrimitiveArray<TESForm*> class, which adds nothing to NiTLargeArray.
	 */
	class __declspec(novtable) NiFormArray :
		public NiTLargePrimitiveArray<TESForm*>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiFormArray };
		static constexpr auto VTABLE{ VTABLE::NiFormArray };
	};
	static_assert(sizeof(NiFormArray) == 0x20);

	namespace BGSSoundCategoryUtils
	{
		/**
		 * The volume of a sound category that is on the audio settings page was set.
		 */
		struct MenuCategoryVolumeChangedEvent
		{
		public:
			// members
			BGSSoundCategory* category;  // 00
			float             volume;    // 08 - 0 to 1
		};
		static_assert(sizeof(MenuCategoryVolumeChangedEvent) == 0x10);
	}

	/**
	 * Adds a perk to an actor, by the ranks of its line.
	 */
	class __declspec(novtable) BGSPerk::AddPerkVisitor :
		public PerkRankVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPerk__AddPerkVisitor };
		static constexpr auto VTABLE{ VTABLE::BGSPerk__AddPerkVisitor };

		// override (PerkRankVisitor)
		BSContainer::ForEachResult operator()(PerkRankData* a_data) override;  // 00

		// members
		Actor*       actor;  // 08
		BGSPerk*     perk;   // 10 - the perk to add, a rank of its line
		std::uint8_t rank;   // 18
		bool         found;  // 19
	};
	static_assert(sizeof(BGSPerk::AddPerkVisitor) == 0x20);

	/**
	 * Applies the perks an actor has.
	 */
	class __declspec(novtable) BGSPerk::ApplyPerksVisitor :
		public PerkRankVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPerk__ApplyPerksVisitor };
		static constexpr auto VTABLE{ VTABLE::BGSPerk__ApplyPerksVisitor };

		// override (PerkRankVisitor)
		BSContainer::ForEachResult operator()(PerkRankData* a_data) override;  // 00

		// members
		Actor* actor;  // 08
	};
	static_assert(sizeof(BGSPerk::ApplyPerksVisitor) == 0x10);

	/**
	 * Looks for a perk among an actor's ranks.
	 */
	class __declspec(novtable) BGSPerk::FindPerkInRanksVisitor :
		public PerkRankVisitor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPerk__FindPerkInRanksVisitor };
		static constexpr auto VTABLE{ VTABLE::BGSPerk__FindPerkInRanksVisitor };

		// override (PerkRankVisitor)
		BSContainer::ForEachResult operator()(PerkRankData* a_data) override;  // 00

		// members
		BGSPerk*      perk;   // 08 - the perk to look for
		PerkRankData* found;  // 10 - null until it is found
	};
	static_assert(sizeof(BGSPerk::FindPerkInRanksVisitor) == 0x18);

	/**
	 * Looks for an object among a weather's sky statics.
	 */
	class __declspec(novtable) SkyStaticFindFunctor :
		public TESWeather::SkyStaticFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SkyStaticFindFunctor };
		static constexpr auto VTABLE{ VTABLE::SkyStaticFindFunctor };

		// override (TESWeather::SkyStaticFunctor)
		BSContainer::ForEachResult operator()(TESObjectSTAT* a_static) override;  // 00

		// members
		TESBoundObject* object;  // 08 - the object to look for
		bool            found;   // 10
	};
	static_assert(sizeof(SkyStaticFindFunctor) == 0x18);
}

namespace std
{
	[[nodiscard]] inline std::string to_string(RE::ENUM_FORM_ID a_formType)
	{
		return RE::TESForm::GetFormTypeString(a_formType);
	}
}

#ifdef FMT_VERSION
namespace fmt
{
	template <>
	struct formatter<RE::ENUM_FORM_ID>
	{
		template <class ParseContext>
		constexpr auto parse(ParseContext& a_ctx)
		{
			return a_ctx.begin();
		}

		template <class FormatContext>
		auto format(const RE::ENUM_FORM_ID& a_formType, FormatContext& a_ctx)
		{
			return fmt::format_to(a_ctx.out(), "{}", RE::TESForm::GetFormTypeString(a_formType));
		}
	};
}
#endif

#ifdef __cpp_lib_format
namespace std
{
	template <class CharT>
	struct formatter<RE::ENUM_FORM_ID, CharT> : std::formatter<std::string_view, CharT>
	{
		template <class FormatContext>
		auto format(RE::ENUM_FORM_ID a_formType, FormatContext& a_ctx)
		{
			return formatter<std::string_view, CharT>::format(RE::TESForm::GetFormTypeString(a_formType), a_ctx);
		}
	};
}
#endif
