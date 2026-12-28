#pragma once

#include "RE/Bethesda/BGSCharacterMorph.h"
#include "RE/Bethesda/BGSCharacterTint.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESBoundObjects.h"
#include "RE/Bethesda/TESCondition.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BipedAnim;
	class BGSObjectInstance;

	class Actor;

	enum class CREATURE_SOUND;
	enum class LOCK_LEVEL;

	namespace TESObjectACTIDefs
	{
		struct RadioReceiverData;
	}

	enum class TES_LIGHT_FLAGS
	{
		kNone = 0,
		kDynamic = 1 << 0,
		kCanCarry = 1 << 1,
		kNegative = 1 << 2,
		kFlicker = 1 << 3,
		kDeepCopy = 1 << 4,
		kOffByDefault = 1 << 5,
		kFlickerSlow = 1 << 6,
		kPulse = 1 << 7,
		kPulseSlow = 1 << 8,
		kSpotlight = 1 << 9,
		kSpotShadow = 1 << 10,
		kHemiShadow = 1 << 11,
		kOmniShadow = 1 << 12,
		kPortalStrict = 1 << 13,
		kNonShadowSpot = 1 << 14,
		kNonSpecular = 1 << 15,
		kAttenutationOnly = 1 << 16,
		kNonShadowBox = 1 << 17,
		kIgnoreRougness = 1 << 18,
		kNoRimLighting = 1 << 19,
		kAmbientOnly = 1 << 20,
		kUnknown = 1 << 21,  // only in [001C7F0C] <RandomSpot01GR>

		kType = kNonShadowBox | kNonShadowSpot | kOmniShadow | kHemiShadow | kSpotShadow
	};

	class BGSTextureSet;
	class BSLight;
	class MenuOpenCloseEvent;
	class NiAVObject;
	class NiLight;
	class TESObjectREFR;

	class __declspec(novtable) TESBoundAnimObject :
		public TESBoundObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESBoundAnimObject };
		static constexpr auto VTABLE{ VTABLE::TESBoundAnimObject };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNONE };
	};
	static_assert(sizeof(TESBoundAnimObject) == 0x68);

	namespace TESSoundDefs
	{
		struct RepeaterData
		{
		public:
			// members
			float minDelay;   // 0
			float maxDelay;   // 4
			bool  stackable;  // 8
		};
		static_assert(sizeof(RepeaterData) == 0xC);
	}

	class __declspec(novtable) TESSound :
		public TESBoundAnimObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESSound };
		static constexpr auto VTABLE{ VTABLE::TESSound };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSOUN };

		// members
		BGSSoundDescriptorForm*    descriptor;  // 68
		TESSoundDefs::RepeaterData repeatData;  // 70
	};
	static_assert(sizeof(TESSound) == 0x80);
	static_assert(sizeof(TESEyes) == 0x48);

	class __declspec(novtable) TESObjectACTI :
		public TESBoundAnimObject,         // 000
		public TESFullName,                // 068
		public BGSModelMaterialSwap,       // 078
		public TESMagicTargetForm,         // 120
		public BGSDestructibleObjectForm,  // 0B8
		public BGSOpenCloseForm,           // 0C8
		public BGSKeywordForm,             // 0D0
		public BGSPropertySheet,           // 0F0
		public BGSForcedLocRefType,        // 100
		public BGSNativeTerminalForm,      // 110
		public BGSNavmeshableObject        // 120
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectACTI };
		static constexpr auto VTABLE{ VTABLE::TESObjectACTI };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kACTI };

		// The bits of flags
		enum class ActiFlags
		{
			kNoDisplacement = 1 << 0,
			kNoSandbox = 1 << 1,
			kIsProceduralWater = 1 << 2,
			kIsLODWater = 1 << 3,
			kIsRadio = 1 << 4
		};

		/**
		 * Copies the activator's radio receiver data into a_data, when it has one; a_data is left as it is otherwise.
		 */
		void QReceiverData(TESObjectACTIDefs::RadioReceiverData& a_data)
		{
			using func_t = decltype(&TESObjectACTI::QReceiverData);
			static REL::Relocation<func_t> func{ REL::RelocationID(373780, 2198391) };  // VR: tested
			return func(this, a_data);
		}

		/**
		 * Whether a_form is an activator or furniture with the default object's switch keyword, as a workshop's power switch.
		 */
		[[nodiscard]] static bool IsSwitch(TESForm* a_form)
		{
			using func_t = decltype(&TESObjectACTI::IsSwitch);
			static REL::Relocation<func_t> func{ REL::RelocationID(750140, 2198378) };  // VR: tested
			return func(a_form);
		}

		// members
		BGSSoundDescriptorForm* soundLoop;      // 128
		BGSSoundDescriptorForm* soundActivate;  // 130
		TESWaterForm*           waterForm;      // 138
		std::uint16_t           flags;          // 140
	};
	static_assert(sizeof(TESObjectACTI) == 0x148);

	class __declspec(novtable) BGSTalkingActivator :
		public TESObjectACTI  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSTalkingActivator };
		static constexpr auto VTABLE{ VTABLE::BGSTalkingActivator };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kTACT };

		// add
		virtual bool GetReflectedByAutoWater() { return false; }  // 67

		// members
		TESObjectREFR* tempRef;    // 148
		BGSVoiceType*  voiceType;  // 150
	};
	static_assert(sizeof(BGSTalkingActivator) == 0x158);

	struct CONT_DATA
	{
	public:
		// members
		std::int8_t contFlags;  // 0
	};
	static_assert(sizeof(CONT_DATA) == 0x1);

	class __declspec(novtable) TESObjectCONT :
		public TESBoundAnimObject,         // 000
		public TESContainer,               // 068
		public TESFullName,                // 080
		public BGSModelMaterialSwap,       // 090
		public TESWeightForm,              // 0D0
		public TESMagicCasterForm,         // 148
		public TESMagicTargetForm,         // 148
		public BGSDestructibleObjectForm,  // 0E0
		public BGSOpenCloseForm,           // 0F0
		public BGSKeywordForm,             // 0F8
		public BGSForcedLocRefType,        // 118
		public BGSPropertySheet,           // 128
		public BGSNativeTerminalForm       // 138
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectCONT };
		static constexpr auto VTABLE{ VTABLE::TESObjectCONT };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCONT };

		// The bits of data.contFlags
		enum class Flags : std::int8_t
		{
			kRespawn = 1 << 1,
			kShowOwner = 1 << 2
		};

		// members
		CONT_DATA               data;              // 149
		BGSSoundDescriptorForm* openSound;         // 150
		BGSSoundDescriptorForm* closeSound;        // 158
		BGSSoundDescriptorForm* takeAllSound;      // 160
		BGSListForm*            containsOnlyList;  // 168
	};
	static_assert(sizeof(TESObjectCONT) == 0x170);

	class __declspec(novtable) TESObjectDOOR :
		public TESBoundAnimObject,         // 000
		public TESFullName,                // 068
		public BGSModelMaterialSwap,       // 078
		public TESMagicCasterForm,         // 100
		public TESMagicTargetForm,         // 100
		public BGSDestructibleObjectForm,  // 0B8
		public BGSOpenCloseForm,           // 0C8
		public BGSKeywordForm,             // 0D0
		public BGSNativeTerminalForm       // 0F0
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectDOOR };
		static constexpr auto VTABLE{ VTABLE::TESObjectDOOR };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kDOOR };

		/**
		 * Whether an actor may open a door whatever its lock says: the owner or a follower of the player, an automatic door and
		 * the like.
		 */
		[[nodiscard]] static bool CanActorIgnoreLock(TESObjectREFR* a_door, Actor* a_actor, bool a_unk3, bool a_unk4)
		{
			using func_t = decltype(&TESObjectDOOR::CanActorIgnoreLock);
			static REL::Relocation<func_t> func{ REL::RelocationID(983195, 2198700) };  // VR: tested
			return func(a_door, a_actor, a_unk3, a_unk4);
		}

		/**
		 * Whether an actor can get through a door's lock: CanActorIgnoreLock, no lock that is on, its key, or a bobby pin, which sets
		 * a_byPicking. A pin is no help where a key is required.
		 */
		[[nodiscard]] static bool CanActorUnlock(TESObjectREFR* a_door, Actor* a_actor, bool& a_byPicking)
		{
			using func_t = decltype(&TESObjectDOOR::CanActorUnlock);
			static REL::Relocation<func_t> func{ REL::VariantID(185639, 2198701, 0x323F10) };  // VR: tested
			return func(a_door, a_actor, a_byPicking);
		}

		/**
		 * Takes the player through a load door of this base object.
		 */
		void HandlePlayerTeleport(const ObjectRefHandle& a_door)
		{
			using func_t = decltype(&TESObjectDOOR::HandlePlayerTeleport);
			static REL::Relocation<func_t> func{ REL::RelocationID(232839, 2198691) };  // VR: checked
			return func(this, a_door);
		}

		// members
		BGSLocalizedString      altOpenText;      // 108
		BGSLocalizedString      altCloseText;     // 110
		BGSSoundDescriptorForm* openSound;        // 118
		BGSSoundDescriptorForm* closeSound;       // 120
		BGSSoundDescriptorForm* loopSound;        // 128
		std::int8_t             flags;            // 130
		BSTArray<TESForm*>      randomTeleports;  // 138
	};
	static_assert(sizeof(TESObjectDOOR) == 0x150);

	struct ColorStruct
	{
	public:
		// members
		std::uint8_t red;    // 0
		std::uint8_t green;  // 1
		std::uint8_t blue;   // 2
		std::uint8_t alpha;  // 3
	};
	static_assert(sizeof(ColorStruct) == 0x4);

	struct OBJ_LIGH
	{
	public:
		// members
		std::int32_t                                 time;                       // 00
		std::uint32_t                                radius;                     // 04
		ColorStruct                                  color;                      // 08
		REX::EnumSet<TES_LIGHT_FLAGS, std::uint32_t> flags;                      // 0C
		float                                        fallOffExponent;            // 10
		float                                        fov;                        // 14
		float                                        nearDistance;               // 18
		float                                        flickerPeriodRecip;         // 1C
		float                                        flickerIntensityAmplitude;  // 20
		float                                        flickerMovementAmplitude;   // 24
		float                                        attenConstant;              // 28
		float                                        attenScalar;                // 2C
		float                                        attenExponent;              // 30
		float                                        godrayNearClipDistance;     // 34
	};
	static_assert(sizeof(OBJ_LIGH) == 0x38);

	class __declspec(novtable) TESObjectLIGH :
		public TESBoundAnimObject,         // 000
		public BGSModelMaterialSwap,       // 068
		public TESIcon,                    // 0A8
		public BGSMessageIcon,             // 0B8
		public TESWeightForm,              // 0D0
		public TESValueForm,               // 0E0
		public BGSDestructibleObjectForm,  // 0F0
		public BGSEquipType,               // 100
		public BGSPropertySheet,           // 110
		public BGSOpenCloseForm,           // 120
		public BGSKeywordForm              // 128
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectLIGH };
		static constexpr auto VTABLE{ VTABLE::TESObjectLIGH };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLIGH };

		// Build the light under a_parent: a new NiPointLight (or the one already there) filled from this form, and
		// its BSLight, added to the scene and returned in a_bsLight. The form's values are copied only here; a live
		// light keeps them until it is built again. a_ref's own light settings apply when given, and its radius
		// unless a_ignoreRefRadius. a_dynamic makes the light dynamic, and a_noShadows builds it without shadows
		// whatever its flags. PlayerCharacter::ShowPipboyLight passes (nullptr, node, true, true, false, ..., false).
		NiLight* GenDynamic(TESObjectREFR* a_ref, NiAVObject* a_parent, bool a_dynamic, bool a_ignoreRefRadius, bool a_affectRequesterOnly, NiPointer<BSLight>* a_bsLight, float a_shadowDepthBias, bool a_noShadows)
		{
			using func_t = decltype(&TESObjectLIGH::GenDynamic);
			static REL::Relocation<func_t> func{ REL::RelocationID(30546, 2198256) };  // VR: checked
			return func(this, a_ref, a_parent, a_dynamic, a_ignoreRefRadius, a_affectRequesterOnly, a_bsLight, a_shadowDepthBias, a_noShadows);
		}

		/**
		 * Takes the light of a placed light reference away or, with false, gives it back, on the task queue. A light with
		 * an open animation plays that instead (BGSOpenCloseForm::SetOpenState).
		 */
		static void SwitchLight(TESObjectREFR& a_ref, bool a_off)
		{
			using func_t = decltype(&TESObjectLIGH::SwitchLight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1360621, 2198253) };  // VR: tested
			return func(a_ref, a_off);
		}

		/**
		 * One frame of a placed light: its flicker or pulse, moved and dimmed as the light's record says, with a_ref's fade.
		 */
		void Update(NiPointer<NiLight>& a_light, TESObjectREFR* a_ref, float a_delta)
		{
			using func_t = decltype(&TESObjectLIGH::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(1022957, 2198261) };  // VR: tested
			return func(this, a_light, a_ref, a_delta);
		}

		// members
		OBJ_LIGH                data;            // 148
		float                   fade;            // 180
		BGSSoundDescriptorForm* sound;           // 188
		TESTexture              goboTexture;     // 190
		NiColor                 emittanceColor;  // 1A0
		BGSLensFlare*           lensFlare;       // 1B0
		BGSGodRays*             godRays;         // 1B8
	};
	static_assert(sizeof(TESObjectLIGH) == 0x1C0);

	class __declspec(novtable) TESFlora :
		public TESObjectACTI,  // 000
		public TESProduceForm  // 148
	{
	public:
		static constexpr auto RTTI{ RTTI::TESFlora };
		static constexpr auto VTABLE{ VTABLE::TESFlora };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kFLOR };

		// a plant is harvested; BGSOpenCloseForm, another base, has a function of the name too
		using TESProduceForm::HandleActivate;
	};
	static_assert(sizeof(TESFlora) == 0x168);

	struct WorkbenchData
	{
	public:
		enum class Type
		{
			kNone,
			kCreateObject,
			kWeapons,
			kEnchanting,
			kEnchantingExperiment,
			kAlchemy,
			kAlchemyExperiment,
			kArmor,
			kPowerArmor,
			kRobotMod
		};

		// members
		REX::EnumSet<Type, std::int8_t> type;  // 0
	};
	static_assert(sizeof(WorkbenchData) == 0x1);

	class BSFurnitureMarker
	{
	public:
		// members
		NiPoint3      position;              // 00
		BGSKeyword*   actorMustHaveKeyword;  // 10
		float         heading;               // 18
		std::uint32_t allowedAnimations;     // 1C
	};
	static_assert(sizeof(BSFurnitureMarker) == 0x20);

	class __declspec(novtable) TESFurniture :
		public TESObjectACTI  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::TESFurniture };
		static constexpr auto VTABLE{ VTABLE::TESFurniture };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kFURN };

		struct EntryPointData
		{
		public:
			// members
			std::uint32_t entryPoint;  // 0
			std::uint32_t flags;       // 4
		};
		static_assert(sizeof(EntryPointData) == 0x8);

		[[nodiscard]] TESContainer* GetContainer()
		{
			using func_t = decltype(&TESFurniture::GetContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1049933, 2198043) };
			return func(this);
		}

		// Whether actors path through it as if it weren't there: by its record's flag, or as a power armor frame.
		[[nodiscard]] bool ShouldIgnoreNavmeshObstacleCutting()
		{
			using func_t = decltype(&TESFurniture::ShouldIgnoreNavmeshObstacleCutting);
			static REL::Relocation<func_t> func{ REL::RelocationID(508846, 2198061) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the furniture is a bed.
		 */
		[[nodiscard]] bool CanSleepOn() const
		{
			using func_t = decltype(&TESFurniture::CanSleepOn);
			static REL::Relocation<func_t> func{ REL::RelocationID(1329538, 2198038) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the furniture's marker is enabled, its bit of furnFlags; false from 22 up.
		 */
		[[nodiscard]] bool GetMarkerEnabled(std::uint32_t a_marker) const
		{
			using func_t = decltype(&TESFurniture::GetMarkerEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(797927, 2198041) };  // VR: tested
			return func(this, a_marker);
		}

		/**
		 * GetContainer, making an empty container for a furniture that has none.
		 */
		[[nodiscard]] TESContainer* GetOrAddContainer()
		{
			using func_t = decltype(&TESFurniture::GetOrAddContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(42437, 2198064) };  // VR: verified
			return func(this);
		}

		// members
		BSTArray<EntryPointData>    entryPointDataArray;  // 148
		BGSAttachParentArray        attachParents;        // 160
		WorkbenchData               wbData;               // 178
		std::uint32_t               furnFlags;            // 17C
		TESForm*                    associatedForm;       // 180
		BSTArray<BSFurnitureMarker> markersArray;         // 188
	};
	static_assert(sizeof(TESFurniture) == 0x1A0);

	class __declspec(novtable) TESActorBase :
		public TESBoundAnimObject,         // 000
		public TESActorBaseData,           // 068
		public TESContainer,               // 0D0
		public TESSpellList,               // 0E8
		public TESAIForm,                  // 0F8
		public TESFullName,                // 120
		public ActorValueOwner,            // 130
		public BGSDestructibleObjectForm,  // 138
		public BGSSkinForm,                // 148
		public BGSKeywordForm,             // 158
		public BGSAttackDataForm,          // 178
		public BGSPerkRankArray,           // 188
		public BGSPropertySheet            // 1A0
	{
	public:
		static constexpr auto RTTI{ RTTI::TESActorBase };
		static constexpr auto VTABLE{ VTABLE::TESActorBase };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNONE };

		// add
		virtual bool            GetHasPLSpecTex() const { return false; }    // 67
		virtual TESCombatStyle* GetCombatStyle() { return nullptr; }         // 68
		virtual void            SetCombatStyle(TESCombatStyle*) { return; }  // 69
		virtual TESForm*        GetAsForm() { return nullptr; }              // 6A
	};
	static_assert(sizeof(TESActorBase) == 0x1B0);

	struct NPC_DATA
	{
	public:
		// members
		std::int16_t  autoCalcHealth;        // 0
		std::int16_t  autoCalcActionPoints;  // 2
		std::uint16_t farDistance;           // 4
		std::int8_t   gearedUpWeapons;       // 6
	};
	static_assert(sizeof(NPC_DATA) == 0x8);

	class CreatureSounds
	{
	public:
		// members
		BSTArray<CREATURE_SOUND> consciousLoops;           // 00
		bool                     stopLoopWhenUnconscious;  // 18
	};
	static_assert(sizeof(CreatureSounds) == 0x20);

	enum class SEX : std::uint32_t
	{
		kNone = static_cast<std::underlying_type_t<SEX>>(-1),
		kMale = 0,
		kFemale = 1,

		kTotal = 2
	};

	class __declspec(novtable) TESNPC :
		public TESActorBase,                     // 000
		public TESRaceForm,                      // 1B0
		public BGSOverridePackCollection,        // 1C0
		public BGSForcedLocRefType,              // 1F8
		public BGSNativeTerminalForm,            // 208
		public BSTEventSink<MenuOpenCloseEvent>  // 218
	{
	public:
		static constexpr auto RTTI{ RTTI::TESActorBase };
		static constexpr auto VTABLE{ VTABLE::TESActorBase };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNPC_ };

		struct HeadRelatedData
		{
		public:
			// members
			BGSColorForm*  hairColor;        // 00
			BGSColorForm*  facialHairColor;  // 08
			BGSTextureSet* faceDetails;      // 10
		};
		static_assert(sizeof(HeadRelatedData) == 0x18);

		void CopyPerkRankArray(const std::vector<PerkRankData>& a_copiedData);

		bool AddPerk(BGSPerk* a_perk, std::int8_t a_rank)
		{
			if (!GetPerkIndex(a_perk)) {
				std::vector<PerkRankData> storage{ &perks[0], &perks[perkCount] };

				auto perk = new PerkRankData(a_perk, a_rank);
				storage.push_back(*perk);

				AllocatePerkRankArray(static_cast<std::uint32_t>(storage.size()));
				std::ranges::copy(storage, perks);

				return true;
			}

			return false;
		}

		bool AddPerks(const std::vector<BGSPerk*>& a_perks, std::int8_t a_rank);

		[[nodiscard]] bool ContainsKeyword(std::string_view a_editorID) const;

		[[nodiscard]] static BSTHashMap<const TESNPC*, BSTArray<BGSHeadPart*>>& GetAlternateHeadPartListMap()
		{
			static REL::Relocation<BSTHashMap<const TESNPC*, BSTArray<BGSHeadPart*>>*> map{ REL::RelocationID(1306546, 2662364), -0x8 };  // VR: checked
			return *map;
		}

		// The NPC the game makes once to stand in for a missing one. The game's function takes no argument: npc is ignored.
		[[nodiscard]] static TESNPC* GetDefaultNPC(TESNPC* npc)
		{
			using func_t = decltype(&TESNPC::GetDefaultNPC);
			static REL::Relocation<func_t> func{ REL::RelocationID(1073775, 2207507) };  // VR: checked
			return func(npc);
		}

		[[nodiscard]] std::span<BGSHeadPart*> GetHeadParts(bool a_alternate = true) const
		{
			if (a_alternate && UsingAlternateHeadPartList()) {
				auto&      map = GetAlternateHeadPartListMap();
				const auto it = map.find(this);
				if (it != map.end()) {
					return { it->second.data(), it->second.size() };
				} else {
					return {};
				}
			} else {
				return { headParts, static_cast<std::size_t>(numHeadParts) };
			}
		}

		[[nodiscard]] std::optional<std::uint32_t> GetPerkIndex(BGSPerk* a_perk) const
		{
			if (perks) {
				for (std::uint32_t i = 0; i < perkCount; i++) {
					if (perks[i].perk == a_perk) {
						return i;
					}
				}
			}

			return std::nullopt;
		}

		[[nodiscard]] TESNPC* GetRootFaceNPC() noexcept
		{
			return const_cast<TESNPC*>(static_cast<const TESNPC*>(this)->GetRootFaceNPC());
		}

		[[nodiscard]] const TESNPC* GetRootFaceNPC() const noexcept
		{
			auto root = this;
			while (root->faceNPC) {
				root = root->faceNPC;
			}
			return root;
		}

		[[nodiscard]] SEX GetSex() noexcept
		{
			using func_t = decltype(&TESNPC::GetSex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1257181, 2207107) };
			return func(this);
		}

		// The short name, or the full one without it.
		[[nodiscard]] const char* GetShortName()
		{
			using func_t = decltype(&TESNPC::GetShortName);
			static REL::Relocation<func_t> func{ REL::RelocationID(1221705, 2207405) };  // VR: tested
			return func(this);
		}

		struct InstanceData;

		// The experience for killing one: its race's and its own offset, or with a_instanceData that one's offset.
		[[nodiscard]] std::int16_t GetXPValue(const InstanceData* a_instanceData) const
		{
			using func_t = decltype(&TESNPC::GetXPValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1134136, 2207384) };  // VR: tested
			return func(this, a_instanceData);
		}

		[[nodiscard]] TESSpellList::SpellData* GetSpellList()
		{
			if (!spellData) {
				spellData = new TESSpellList::SpellData();
			}
			return spellData;
		}

		[[nodiscard]] bool HasApplicableKeywordString(std::string_view a_editorID) const;

		bool RemovePerks(const std::vector<BGSPerk*>& a_perks);

		[[nodiscard]] bool IsInFaction(const TESFaction* a_faction)
		{
			for (const auto& faction : factions) {
				if (faction.faction == a_faction && faction.rank > -1) {
					return true;
				}
			}
			return false;
		}

		[[nodiscard]] bool UsingAlternateHeadPartList() const;

		// The path of the head mesh the Creation Kit made for the NPC, or for the one its face is from. False without a file.
		bool GetFaceGenGeomFileName(char (&a_fileName)[260])
		{
			using func_t = decltype(&TESNPC::GetFaceGenGeomFileName);
			static REL::Relocation<func_t> func{ REL::RelocationID(1135980, 2207453) };  // VR: tested
			return func(this, a_fileName);
		}

		float GetFacialBoneMorphIntensity()
		{
			using func_t = decltype(&TESNPC::GetFacialBoneMorphIntensity);
			static REL::Relocation<func_t> func{ REL::RelocationID(272217, 2207416) };
			return func(this);
		}

		// Sets the hair colour of the NPC's head data, making the head data if the NPC has none.
		void SetHairColor(BGSColorForm* a_color)
		{
			using func_t = decltype(&TESNPC::SetHairColor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1201742, 2207426) };  // VR: verified
			return func(this, a_color);
		}

		/**
		 * Puts a head part on the NPC.
		 */
		void ChangeHeadPart(BGSHeadPart* a_headPart)
		{
			using func_t = decltype(&TESNPC::ChangeHeadPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(466269, 2207463) };  // VR: tested
			return func(this, a_headPart);
		}

		/**
		 * Takes a head part off the NPC, and its extra parts with a_removeExtraParts.
		 */
		void ChangeHeadPartRemovePart(BGSHeadPart* a_headPart, bool a_removeExtraParts)
		{
			using func_t = decltype(&TESNPC::ChangeHeadPartRemovePart);
			static REL::Relocation<func_t> func{ REL::RelocationID(880456, 2207431) };  // VR: tested
			return func(this, a_headPart, a_removeExtraParts);
		}

		/**
		 * Whether the NPC's head parts are an alternate list's: when it has another race than its original one. For the player, whether
		 * the race chosen while the face is made isn't the NPC's and such a list exists. It says nothing about overlays, whatever the name.
		 */
		[[nodiscard]] bool HasOverlays()
		{
			using func_t = decltype(&TESNPC::HasOverlays);
			static REL::Relocation<func_t> func{ REL::RelocationID(451311, 2207500) };  // VR: tested
			return func(this);
		}

		/**
		 * The overlay head parts, GetNumOverlayHeadParts of them; null without any.
		 */
		[[nodiscard]] BGSHeadPart** GetOverlayHeadParts()
		{
			using func_t = decltype(&TESNPC::GetOverlayHeadParts);
			static REL::Relocation<func_t> func{ REL::RelocationID(437572, 2207501) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] std::int32_t GetNumOverlayHeadParts()
		{
			using func_t = decltype(&TESNPC::GetNumOverlayHeadParts);
			static REL::Relocation<func_t> func{ REL::RelocationID(517331, 2207502) };  // VR: checked
			return func(this);
		}

		/**
		 * Rebuilds a_ref's 3D for its new model: TESObjectREFR::ReplaceModel's step for an actor with a biped, on the
		 * reference's base.
		 */
		void ReplaceRefModel(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESNPC::ReplaceRefModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(203719, 2207456) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Constructs an empty NPC_ form in place on sizeof(TESNPC) bytes (no form ID, not in the form map), as the
		 * form factory's Create does. Returns this.
		 */
		TESNPC* Ctor()
		{
			using func_t = decltype(&TESNPC::Ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(459479, 2207351) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds a head part. a_skipRaceDefault refuses one the race has by default, with false; a_withExtraParts adds the part's
		 * extra parts too.
		 */
		bool AddHeadPart(BGSHeadPart* a_part, bool a_ensureUnique, bool a_skipRaceDefault, bool a_withExtraParts)
		{
			using func_t = decltype(&TESNPC::AddHeadPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(735660, 2207430) };  // VR: tested
			return func(this, a_part, a_ensureUnique, a_skipRaceDefault, a_withExtraParts);
		}

		/**
		 * The hair color, the race's default when the NPC has none of its own.
		 */
		[[nodiscard]] BGSColorForm* GetHairColor()
		{
			using func_t = decltype(&TESNPC::GetHairColor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1294745, 2207425) };  // VR: tested
			return func(this);
		}

		/**
		 * The NPC's head part of a type, null without one.
		 */
		[[nodiscard]] BGSHeadPart* GetHeadPart(BGSHeadPart::HeadPartType a_type)
		{
			using func_t = decltype(&TESNPC::GetHeadPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(946253, 2207432) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * Sets one face tint's strength and color. a_tintID is the uniqueID of an entry of the race's tint template.
		 */
		void SetTintingData(std::uint16_t a_tintID, float a_value, std::uint32_t a_color)
		{
			using func_t = decltype(&TESNPC::SetTintingData);
			static REL::Relocation<func_t> func{ REL::RelocationID(452734, 2207493) };  // VR: tested
			return func(this, a_tintID, a_value, a_color);
		}

		/**
		 * Sets a face morph slider in the NPC's record. The head has to be rebuilt to show it.
		 */
		void SetMorphSliderValue(std::uint32_t a_morphID, float a_value)
		{
			using func_t = decltype(&TESNPC::SetMorphSliderValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1432151, 2207410) };  // VR: tested
			return func(this, a_morphID, a_value);
		}

		/**
		 * Sets the transform of a facial bone region in the NPC's record. The head has to be rebuilt to show it.
		 */
		void SetFacialBoneRegionTransform(std::uint32_t a_regionID, const BGSCharacterMorph::Transform& a_transform)
		{
			using func_t = decltype(&TESNPC::SetFacialBoneRegionTransform);
			static REL::Relocation<func_t> func{ REL::RelocationID(1125036, 2207413) };  // VR: tested
			return func(this, a_regionID, a_transform);
		}

		/**
		 * Sets the value of a body morph region in the NPC's record.
		 */
		void SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION a_region, float a_value)
		{
			using func_t = decltype(&TESNPC::SetBodyMorphRegionValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(40147, 2207498) };  // VR: tested
			return func(this, a_region, a_value);
		}

		/**
		 * The texture set of the NPC's body skin; null without one.
		 */
		[[nodiscard]] BGSTextureSet* GetBodyTextureSet()
		{
			using func_t = decltype(&TESNPC::GetBodyTextureSet);
			static REL::Relocation<func_t> func{ REL::RelocationID(891341, 2207436) };  // VR: tested
			return func(this);
		}

		/**
		 * The tints the NPC's race has for its sex, null without a race or tints.
		 */
		[[nodiscard]] BGSCharacterTint::Template::Groups* GetTintingTemplate()
		{
			using func_t = decltype(&TESNPC::GetTintingTemplate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1316627, 2207494) };  // VR: tested
			return func(this);
		}

		/**
		 * Deletes tintingData and its entries, or puts the race's defaults back for an NPC made while the game ran. With a_unk1 it
		 * leaves a chargen preset's alone, and those of NPCs of some files.
		 */
		void FreeTintingData(bool a_unk1)
		{
			using func_t = decltype(&TESNPC::FreeTintingData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1264833, 2207492) };  // VR: checked
			return func(this, a_unk1);
		}

		/**
		 * Sets headRelatedData's faceDetails, making headRelatedData when there is none and a_details isn't null.
		 */
		void SetFaceDetails(BGSTextureSet* a_details)
		{
			using func_t = decltype(&TESNPC::SetFaceDetails);
			static REL::Relocation<func_t> func{ REL::RelocationID(1533486, 2207429) };  // VR: tested
			return func(this, a_details);
		}

		/**
		 * Adds a_count head parts to an array of the engine's heap, which grows; a_parts and a_partCount get the new one.
		 */
		void CopyHeadPartsFrom(BGSHeadPart** a_source, std::uint32_t a_count, BGSHeadPart**& a_parts, std::uint32_t& a_partCount)
		{
			using func_t = decltype(&TESNPC::CopyHeadPartsFrom);
			static REL::Relocation<func_t> func{ REL::RelocationID(760265, 2207459) };  // VR: checked
			return func(this, a_source, a_count, a_parts, a_partCount);
		}

		/**
		 * The path of a model's variant with face bones: "_faceBones.nif" for its ".nif", with "_female" before it for a_female.
		 */
		static void GetChargenModelName(char* a_name, std::uint32_t a_size, const char* a_model, bool a_female)
		{
			using func_t = decltype(&TESNPC::GetChargenModelName);
			static REL::Relocation<func_t> func{ REL::RelocationID(1493791, 2207383) };  // VR: tested
			return func(a_name, a_size, a_model, a_female);
		}

		/**
		 * The scale of each bone below a_root for a body of this weight (thin, muscular, large), the NPC's own when
		 * a_weight is null. a_scales is made when it is null; a bone of scale 1 isn't in it.
		 */
		void FillBoneScaleMap(NiAVObject* a_root, BSTHashMap<BSFixedString, NiPoint3>*& a_scales, const NiPoint3* a_weight)
		{
			using func_t = decltype(&TESNPC::FillBoneScaleMap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1091278, 2207360) };  // VR: checked
			return func(this, a_root, a_scales, a_weight);
		}

		/**
		 * The color of the body's skin, from the skin tone among the face's tints or from a_skinTone, and the NPC
		 * keeps it. An NPC with a baked face returns the one it has unless a_force is set. The last flag isn't read.
		 */
		void CalculateBodyTintColor(NiColorA& a_color, BGSCharacterTint::Entry* a_skinTone, bool a_force, bool a_unk4)
		{
			using func_t = decltype(&TESNPC::CalculateBodyTintColor);
			static REL::Relocation<func_t> func{ REL::RelocationID(134537, 2207435) };  // VR: checked
			return func(this, a_color, a_skinTone, a_force, a_unk4);
		}

		/**
		 * Puts the NPC's skin and what it wears into a biped. One that has parts already is left alone unless a_force
		 * is set.
		 */
		void InitParts(TESObjectREFR* a_ref, BSTSmartPointer<BipedAnim>& a_biped, bool a_force)
		{
			using func_t = decltype(&TESNPC::InitParts);
			static REL::Relocation<func_t> func{ REL::RelocationID(1336090, 2207452) };  // VR: checked
			return func(this, a_ref, a_biped, a_force);
		}

		/**
		 * Puts one worn thing into a biped: an armor, a weapon, a light or ammunition. False for anything else.
		 */
		[[nodiscard]] bool InitWornObject(BSTSmartPointer<BipedAnim>& a_biped, BGSObjectInstance& a_object)
		{
			using func_t = decltype(&TESNPC::InitWornObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1374346, 2207455) };  // VR: checked
			return func(this, a_biped, a_object);
		}

		/**
		 * Sets how strongly the face's bone morphs act: kept in a table beside the NPC, for a value that isn't 1.
		 */
		void SetFacialBoneMorphIntensity(float a_intensity)
		{
			using func_t = decltype(&TESNPC::SetFacialBoneMorphIntensity);
			static REL::Relocation<func_t> func{ REL::VariantID(1256673, 2207415, 0x59F710) };  // VR: checked
			return func(this, a_intensity);
		}

		/**
		 * The one actor of an NPC that is flagged as unique, null when none was made or it isn't unique.
		 */
		[[nodiscard]] static Actor* GetUniqueActor(TESNPC* a_npc)
		{
			using func_t = decltype(&TESNPC::GetUniqueActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1141880, 2207404) };  // VR: tested
			return func(a_npc);
		}

		/**
		 * The height an NPC's reference is scaled to: the NPC's own, between its smallest and largest by the reference's form ID, times the
		 * race's for its sex. Null takes the NPC's race. The engine's name is GetHeight.
		 */
		[[nodiscard]] float GetNPCHeight(const TESObjectREFR* a_ref, TESRace* a_race)
		{
			using func_t = decltype(&TESNPC::GetNPCHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(674794, 2207473) };  // VR: tested
			return func(this, a_ref, a_race);
		}

		/**
		 * Whether one of the NPC's relationships is of an association type.
		 */
		[[nodiscard]] bool HasAssociationType(BGSAssociationType* a_type) const
		{
			using func_t = decltype(&TESNPC::HasAssociationType);
			static REL::Relocation<func_t> func{ REL::RelocationID(679137, 2207396) };  // VR: tested
			return func(this, a_type);
		}

		// members
		BGSAttachParentArray attachParents;    // 220
		NPC_DATA             data;             // 238
		TESClass*            cl;               // 240
		HeadRelatedData*     headRelatedData;  // 248
		BGSListForm*         giftFilter;       // 250
		TESCombatStyle*      combatStyle;      // 258
		std::uint32_t        fileOffset;       // 260
		TESRace*             originalRace;     // 268
		TESNPC*              faceNPC;          // 270
		NiPoint3             morphWeight;      // 278
		float                height;           // 284
		float                heightMax;        // 288
		union
		{
			TESNPC*         soundCreature;
			CreatureSounds* creatureSounds;
		};                                                                                      // 290
		BGSLocalizedString                                       shortName;                     // 298
		TESObjectARMO*                                           farSkin;                       // 2A0
		TESFurniture*                                            powerArmorFurn;                // 2A8
		BGSOutfit*                                               defOutfit;                     // 2B0
		BGSOutfit*                                               sleepOutfit;                   // 2B8
		BGSListForm*                                             defaultPackList;               // 2C0
		TESFaction*                                              crimeFaction;                  // 2C8
		BGSHeadPart**                                            headParts;                     // 2D0
		BSTArray<float>*                                         morphRegionSliderValues;       // 2D8
		BSTHashMap<std::uint32_t, BGSCharacterMorph::Transform>* facialBoneRegionSliderValues;  // 2E0
		std::int8_t                                              numHeadParts;                  // 2E8
		std::int8_t                                              soundLevel;                    // 2E9
		std::int8_t                                              bodyTintColorR;                // 2EA
		std::int8_t                                              bodyTintColorG;                // 2EN
		std::int8_t                                              bodyTintColorB;                // 2EC
		std::int8_t                                              bodyTintColorA;                // 2ED
		BSTArray<BGSRelationship*>*                              relationships;                 // 2F0
		BSTHashMap<std::uint32_t, float>*                        morphSliderValues;             // 2F8
		BGSCharacterTint::Entries*                               tintingData;                   // 300
	};
	static_assert(sizeof(TESNPC) == 0x308);

	class __declspec(novtable) TESLevCharacter :
		public TESBoundAnimObject,   // 00
		public TESLeveledList,       // 68
		public BGSModelMaterialSwap  // 98
	{
	public:
		static constexpr auto RTTI{ RTTI::TESLevCharacter };
		static constexpr auto VTABLE{ VTABLE::TESLevCharacter };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLVLN };
	};
	static_assert(sizeof(TESLevCharacter) == 0xD8);

	class __declspec(novtable) BGSTerminal :
		public TESFurniture  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSTerminal };
		static constexpr auto VTABLE{ VTABLE::BGSTerminal };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kTERM };

		class BodyTextItem
		{
		public:
			// members
			BGSLocalizedString itemText;    // 00
			TESCondition       conditions;  // 08
		};
		static_assert(sizeof(BodyTextItem) == 0x10);

		class MenuItem
		{
		public:
			// The bits of flags: what selecting the item does
			enum class Flag : std::uint8_t
			{
				kBackToTop = 1 << 0,
				kRedraw = 1 << 1,
				kSubmenu = 1 << 2,
				kText = 1 << 3,
				kImage = 1 << 4,
				kHolotape = 1 << 5
			};

			union USelectionResult
			{
				BGSTerminal*        subMenu;
				BGSLocalizedString* displayText;
				TESTexture*         displayImage;
				BGSNote*            holotape;
			};
			static_assert(sizeof(USelectionResult) == 0x8);

			// members
			BGSLocalizedString itemText;         // 00
			BGSLocalizedString responseText;     // 08
			USelectionResult   selectionResult;  // 10
			TESCondition       conditions;       // 18
			std::uint16_t      id;               // 20
			std::int8_t        flags;            // 22
		};
		static_assert(sizeof(MenuItem) == 0x28);

		LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR* a_refr)
		{
			using func_t = decltype(&BGSTerminal::GetHackDifficultyLockLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(537273, 2197777) };
			return func(this, a_refr);
		}

		static bool IsTerminalRefInUse(TESObjectREFR* a_refr)
		{
			using func_t = decltype(&BGSTerminal::IsTerminalRefInUse);
			static REL::Relocation<func_t> func{ REL::VariantID(1093565, 2197779, 0x2EE3C0) };
			return func(a_refr);
		}

		/**
		 * Opens this terminal's menu for a_refr, the terminal's reference, or for none (nullptr), as PipboyManager does.
		 *
		 * CHANGED: was static, Show(a_refr), which passed the reference as the terminal. Call it on the reference's base
		 * form: terminal->Show(ref).
		 */
		void Show(TESObjectREFR* a_refr)
		{
			using func_t = decltype(&BGSTerminal::Show);
			static REL::Relocation<func_t> func{ REL::RelocationID(1069012, 2197776) };  // VR: checked
			return func(this, a_refr);
		}

		// members
		BSTArray<BodyTextItem> bodyTextItems;       // 1A0
		BSTArray<MenuItem>     menuItems;           // 1B8
		BGSLocalizedString     headerTextOverride;  // 1D0
		BGSLocalizedString     welcomeText;         // 1D8
	};
	static_assert(sizeof(BGSTerminal) == 0x1E0);
}

template <>
struct std::formatter<RE::SEX>
{
	template <class ParseContext>
	constexpr auto parse(ParseContext& a_ctx)
	{
		return a_ctx.begin();
	}

	template <class FormatContext>
	constexpr auto format(const RE::SEX& a_sex, FormatContext& a_ctx) const
	{
		switch (a_sex) {
		case RE::SEX::kNone:
			return format_to(a_ctx.out(), "None");
		case RE::SEX::kMale:
			return format_to(a_ctx.out(), "Male");
		case RE::SEX::kFemale:
			return format_to(a_ctx.out(), "Female");
		}

		return format_to(a_ctx.out(), "Unknown");
	}
};

#ifdef FMT_VERSION
template <>
struct fmt::formatter<RE::SEX>
{
	template <class ParseContext>
	constexpr auto parse(ParseContext& a_ctx)
	{
		return a_ctx.begin();
	}

	template <class FormatContext>
	constexpr auto format(const RE::SEX& a_sex, FormatContext& a_ctx) const
	{
		switch (a_sex) {
		case RE::SEX::kNone:
			return fmt::format_to(a_ctx.out(), "None");
		case RE::SEX::kMale:
			return fmt::format_to(a_ctx.out(), "Male");
		case RE::SEX::kFemale:
			return fmt::format_to(a_ctx.out(), "Female");
		}

		return fmt::format_to(a_ctx.out(), "Unknown");
	}
};
#endif
