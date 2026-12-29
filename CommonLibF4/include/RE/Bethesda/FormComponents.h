#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSSoundCategory;
	class BGSSoundOutput;

	class TESCondition;

	class BSISoundCategory;

	enum class REGION_DATA_ID : std::uint32_t;
	class TESWorldSpace;

	class TESObject;
	class BaseFormComponent;
	class TESTexture;
	class TESIcon;
	class BGSAttachParentArray;
	class BGSAttackDataForm;
	class BGSBipedObjectForm;
	class BGSBlockBashData;
	class BGSCraftingUseSound;
	class BGSDestructibleObjectForm;
	class BGSEquipType;
	class BGSFeaturedItemMessage;
	class BGSForcedLocRefType;
	class BGSIdleCollection;
	class BGSInstanceNamingRulesForm;
	class BGSKeywordForm;
	class BGSMenuDisplayObject;
	class BGSMessageIcon;
	class BGSNativeTerminalForm;
	class BGSOverridePackCollection;
	class BGSPerkRankArray;
	class BGSPickupPutdownSounds;
	class BGSPreloadable;
	class BGSPreviewTransform;
	class BGSPropertySheet;
	class BGSSkinForm;
	class BGSSoundTagComponent;
	class TESContainer;
	class TESDescription;
	class TESEnchantableForm;
	class TESFullName;
	class TESModel;
	class BGSBehaviorGraphModel;
	class BGSModelMaterialSwap;
	class BGSTextureModel;
	class TESModelRDT;
	class TESActorBaseData;
	class TESAIForm;
	class TESBipedModelForm;
	class TESImageSpaceModifiableForm;
	class TESLeveledList;
	class TESModelTri;
	class TESProduceForm;
	class TESRaceForm;
	class TESReactionForm;
	class TESSpellList;
	class TESTexture1024;
	class TESValueForm;
	class TESWeightForm;

	namespace BGSMod::Template
	{
		class Item;
		class Items;
	}

	enum class ENUM_FORM_ID;
	enum class IO_TASK_PRIORITY;

	class ActorValueInfo;
	class ActorValueOwner;
	class BGSDebris;
	class BGSObjectInstance;
	class BGSEquipSlot;
	class BGSExplosion;
	class BGSImpactDataSet;
	class BGSInstanceNamingRules;
	class BGSKeyword;
	class BGSListForm;
	class BGSLoadFormBuffer;
	class BGSLocationRefType;
	class BGSMaterialSwap;
	class BGSMaterialType;
	class BGSMessage;
	class BGSPerk;
	class BGSSaveFormBuffer;
	class BGSSoundDescriptorForm;
	class BGSTerminal;
	class BGSTransform;
	class BGSVoiceType;
	class BSIAudioEffectVisitorBase;
	class EnchantmentItem;
	class ExtraDataList;
	class NavMesh;
	class NiAVObject;
	class NiProperty;
	class QueuedFile;
	class SpellItem;
	class TBO_InstanceData;
	class TESActorBase;
	class TESBoundObject;
	class TESFaction;
	class TESFile;

	enum class SEX : std::uint32_t;
	class TESForm;
	class TESGlobal;
	class TESIdleForm;
	class TESImageSpaceModifier;
	class TESLevItem;
	class TESLevSpell;
	class TESObjectARMO;
	class TESObjectCELL;
	class TESObjectREFR;
	class TESPackage;
	class TESRace;
	class TESRegion;
	class TESShout;

	namespace BSISoundCategoryUtils
	{
		enum class FadeType;

		/**
		 * Pauses the sounds of a category or lets them go on, with a fade of a_milliseconds. Nothing without a
		 * category. 1.10.984 and later have it inlined.
		 */
		inline void PauseUnpauseCategory(bool a_pause, BSISoundCategory* a_category, bool a_fade, std::uint16_t a_milliseconds)
		{
			using func_t = decltype(&PauseUnpauseCategory);
			static REL::Relocation<func_t> func{ REL::RelocationID(50600, 0) };  // VR: checked
			return func(a_pause, a_category, a_fade, a_milliseconds);
		}
	}

	namespace BSResource
	{
		struct ID;
	}

	namespace MagicSystem
	{
		enum class CastingType
		{
			kConstantEffect = 0,
			kFireAndForget = 1,
			kConcentration = 2
		};

		enum class Delivery
		{
			kSelf = 0,
			kTouch = 1,
			kAimed = 2,
			kTargetActor = 3,
			kTargetLocation = 4
		};

		enum class SpellType
		{
			kSpell = 0,
			kDisease = 1,
			kPower = 2,
			kLesserPower = 3,
			kAbility = 4,
			kPoison = 5,
			kEnchantment = 6,
			kPotion = 7,
			kIngredient = 8,
			kLeveledSpell = 9,
			kAddiction = 10,
			kVoicePower = 11,
			kStaffEnchantment = 12,
			kScroll = 13
		};
	}

	namespace BGSTypedFormValuePair
	{
		union SharedVal
		{
			std::uint32_t i;
			float         f;
		};
		static_assert(sizeof(SharedVal) == 0x4);

		/**
		 * Deletes the list and clears the pointer to it.
		 */
		inline void Clear(BSTArray<BSTTuple<TESForm*, SharedVal>>*& a_values)
		{
			using func_t = decltype(&Clear);
			static REL::Relocation<func_t> func{ REL::RelocationID(1364343, 2193169) };  // VR: tested
			return func(a_values);
		}

		/**
		 * Where a_form is in the list, -1 when it isn't or there is no list.
		 */
		[[nodiscard]] inline std::int32_t FindIndexForForm(const TESForm* a_form, const BSTArray<BSTTuple<TESForm*, SharedVal>>* a_values)
		{
			using func_t = decltype(&FindIndexForForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(300539, 2193171) };  // VR: tested
			return func(a_form, a_values);
		}

		/**
		 * a_form's value: read i or f, whichever the list keeps; 0 when a_form isn't in it or there is no list.
		 */
		[[nodiscard]] inline SharedVal GetFormValue(const BSTArray<BSTTuple<TESForm*, SharedVal>>* a_values, const TESForm* a_form)
		{
			using func_t = decltype(&GetFormValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1513241, 2193164) };  // VR: tested
			return func(a_values, a_form);
		}

		/**
		 * Sets a_form's value, adding it when it isn't in the list and making the list (on the game's heap) when there is none.
		 */
		inline void SetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>>*& a_values, TESForm* a_form, std::uint32_t a_value)
		{
			using func_t = decltype(&SetFormValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1153614, 2193165) };  // VR: tested
			return func(a_values, a_form, a_value);
		}

		/**
		 * SetFormValue for a list of floats, such as an armor's resistances or a weapon's damage types.
		 */
		inline void SetFormValueFloat(BSTArray<BSTTuple<TESForm*, SharedVal>>*& a_values, TESForm* a_form, float a_value)
		{
			using func_t = decltype(&SetFormValueFloat);
			static REL::Relocation<func_t> func{ REL::RelocationID(434898, 2193166) };  // VR: tested
			return func(a_values, a_form, a_value);
		}

		/**
		 * Takes a_form out of the list; the last one out deletes the list and clears the pointer.
		 */
		inline void RemoveForm(BSTArray<BSTTuple<TESForm*, SharedVal>>*& a_values, const TESForm* a_form)
		{
			using func_t = decltype(&RemoveForm);
			static REL::Relocation<func_t> func{ REL::VariantID(1298877, 2193167, 0x15BEB0) };  // VR: tested
			return func(a_values, a_form);
		}
	}

	enum class ACTOR_VALUE_MODIFIER
	{
		kPermanent,
		kTemporary,
		kDamage
	};

	class __declspec(novtable) ActorValueOwner
	{
	public:
		static constexpr auto RTTI{ RTTI::ActorValueOwner };
		static constexpr auto VTABLE{ VTABLE::ActorValueOwner };

		virtual ~ActorValueOwner() = default;  // 00

		// add
		virtual float GetActorValue([[maybe_unused]] const ActorValueInfo& a_info) const { return 0.0F; }                                                                         // 01
		virtual float GetPermanentActorValue([[maybe_unused]] const ActorValueInfo& a_info) const { return 0.0F; }                                                                // 02
		virtual float GetBaseActorValue([[maybe_unused]] const ActorValueInfo& a_info) const { return 0.0F; }                                                                     // 03
		virtual void  SetBaseActorValue([[maybe_unused]] const ActorValueInfo& a_info, [[maybe_unused]] float a_value) { return; }                                                // 04
		virtual void  ModBaseActorValue([[maybe_unused]] const ActorValueInfo& a_info, [[maybe_unused]] float a_delta) { return; }                                                // 05
		virtual void  ModActorValue([[maybe_unused]] ACTOR_VALUE_MODIFIER a_modifier, [[maybe_unused]] const ActorValueInfo& a_info, [[maybe_unused]] float a_delta) { return; }  // 06
		virtual float GetModifier([[maybe_unused]] ACTOR_VALUE_MODIFIER a_modifier, [[maybe_unused]] const ActorValueInfo& a_info) const { return 0.0F; }                         // 07
		virtual void  RestoreActorValue([[maybe_unused]] const ActorValueInfo& a_info, [[maybe_unused]] float a_amount) { return; }                                               // 08
		virtual void  SetActorValue(const ActorValueInfo& a_info, float a_value) { SetBaseActorValue(a_info, a_value); }                                                          // 09
		virtual bool  GetIsPlayerOwner() const { return false; }                                                                                                                  // 0A
	};
	static_assert(sizeof(ActorValueOwner) == 0x8);

	class BGSDirectionalAmbientLightingColors
	{
	public:
		// The places in colorValues
		enum class ColorIndex : std::uint32_t
		{
			kXPos = 0x0,
			kXNeg = 0x1,
			kYPos = 0x2,
			kYNeg = 0x3,
			kZPos = 0x4,
			kZNeg = 0x5,
			kAxisCount = 0x6,
			kSpecularTint = 0x6,
			kColorCount = 0x7
		};

		// members
		std::uint32_t colorValues[7];  // 00
		float         fresnelPower;    // 1C
	};
	static_assert(sizeof(BGSDirectionalAmbientLightingColors) == 0x20);

	class BGSNavmeshableObject
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSNavmeshableObject };

		// members
		BSTSmartPointer<NavMesh> embeddedNavmesh;  // 0
	};
	static_assert(sizeof(BGSNavmeshableObject) == 0x8);

	class __declspec(novtable) BGSOpenCloseForm
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSOpenCloseForm };
		static constexpr auto VTABLE{ VTABLE::BGSOpenCloseForm };

		enum class OPEN_STATE : std::int32_t
		{
			kNone = 0,
			kOpen = 1,
			kOpening = 2,
			kClosed = 3,
			kClosing = 4
		};

		virtual ~BGSOpenCloseForm() = default;  // 00

		// add
		virtual void HandleOpenStart(TESObjectREFR*, TESObjectREFR*, bool) { return; }   // 01
		virtual void HandleCloseStart(TESObjectREFR*, TESObjectREFR*, bool) { return; }  // 02
		virtual void HandleOpenFinish(TESObjectREFR*, TESObjectREFR*) { return; }        // 03
		virtual void HandleCloseFinish(TESObjectREFR*, TESObjectREFR*) { return; }       // 04

		// Has the reference close by itself after a while, as a door the player left open. It needs its 3D.
		static void AutoCloseRef(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&BGSOpenCloseForm::AutoCloseRef);
			static REL::Relocation<func_t> func{ REL::VariantID(1175698, 2192797, 0x14A200) };  // VR: tested
			return func(a_ref);
		}

		// kNone for what doesn't open.
		[[nodiscard]] static OPEN_STATE GetOpenState(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&BGSOpenCloseForm::GetOpenState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1480253, 2192799) };  // VR: verified
			return func(a_ref);
		}

		// Whether all the animations of its 3D are for opening and closing.
		[[nodiscard]] static bool HasOnlyOpenCloseAnims(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&BGSOpenCloseForm::HasOnlyOpenCloseAnims);
			static REL::Relocation<func_t> func{ REL::VariantID(45754, 2192796, 0x14A0F0) };  // VR: checked
			return func(a_ref);
		}

		// Whether it opens or closes right now.
		[[nodiscard]] static bool IsAnimating(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&BGSOpenCloseForm::IsAnimating);
			static REL::Relocation<func_t> func{ REL::RelocationID(495235, 2192801) };  // VR: tested
			return func(a_ref);
		}

		// Whether an animation event is one of opening or closing; a_open then gets which, and is left alone otherwise.
		static bool IsOpenCloseEvent(const BSFixedString& a_event, bool& a_open)
		{
			using func_t = decltype(&BGSOpenCloseForm::IsOpenCloseEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1016560, 2192795) };  // VR: tested
			return func(a_event, a_open);
		}

		// Whether the base form opens and closes: an activator, a container, a door and the like.
		[[nodiscard]] static bool IsOpenCloseForm(TESForm* a_form)
		{
			using func_t = decltype(&BGSOpenCloseForm::IsOpenCloseForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(860629, 2192790) };  // VR: tested
			return func(a_form);
		}

		// Opens or closes the reference, as Papyrus SetOpen; a_snap skips the animation. Whether it has an animation for it.
		static bool SetOpenState(TESObjectREFR* a_ref, bool a_open, bool a_snap)
		{
			using func_t = decltype(&BGSOpenCloseForm::SetOpenState);
			static REL::Relocation<func_t> func{ REL::RelocationID(895942, 2192798) };  // VR: tested
			return func(a_ref, a_open, a_snap);
		}

		/**
		 * Opens a_ref when it is closed and closes it when it is open, with its animation and the open or close event; what
		 * activating a door or container that opens does. a_activator is who did it, null for nobody.
		 */
		static void HandleActivate(TESObjectREFR* a_ref, TESObjectREFR* a_activator)
		{
			using func_t = decltype(&BGSOpenCloseForm::HandleActivate);
			static REL::Relocation<func_t> func{ REL::RelocationID(767629, 2192791) };  // VR: tested
			return func(a_ref, a_activator);
		}
	};
	static_assert(sizeof(BGSOpenCloseForm) == 0x8);

	class __declspec(novtable) BSIAudioEffectChain
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIAudioEffectChain };
		static constexpr auto VTABLE{ VTABLE::BSIAudioEffectChain };

		virtual ~BSIAudioEffectChain() = default;  // 00

		// add
		virtual std::uint32_t QEffectCount() const = 0;                                                 // 01
		virtual char const*   GetDebugID() const = 0;                                                   // 02
		virtual void          ForEachEffectImpl(const BSIAudioEffectVisitorBase& a_visitor) const = 0;  // 03
	};
	static_assert(sizeof(BSIAudioEffectChain) == 0x8);

	class __declspec(novtable) BSIMusicTrack
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIMusicTrack };
		static constexpr auto VTABLE{ VTABLE::BSIMusicTrack };

		enum class MUSIC_STATUS
		{
			kInactive = 0,
			kPlaying = 1,
			kPaused = 2,
			kFinishing = 3,
			kFinished = 4
		};

		virtual ~BSIMusicTrack() = default;  // 00

		// add
		virtual void          DoUpdate() = 0;                                                                // 01
		virtual void          DoPlay() = 0;                                                                  // 02
		virtual void          DoPause() = 0;                                                                 // 03
		virtual void          DoFinish(bool a_immediate, float a_fadeTime) = 0;                              // 04
		virtual float         GetDurationImpl() const = 0;                                                   // 05
		virtual std::uint32_t GetType() const = 0;                                                           // 06
		virtual bool          TestCanPlay() const { return true; }                                           // 07
		virtual MUSIC_STATUS  GetMusicStatus() const { return *trackStatus; }                                // 08
		virtual void          DoSetDuckingAttenuation([[maybe_unused]] std::uint16_t a_ducking) { return; }  // 09
		virtual void          DoClearDucking() { return; }                                                   // 0A

		// members
		REX::EnumSet<MUSIC_STATUS, std::int32_t> trackStatus;  // 08
	};
	static_assert(sizeof(BSIMusicTrack) == 0x10);

	class __declspec(novtable) BSIMusicType
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIMusicType };
		static constexpr auto VTABLE{ VTABLE::BSIMusicType };

		// add
		virtual void DoUpdate() = 0;                                                                  // 00
		virtual void DoPlay() = 0;                                                                    // 01
		virtual void DoPause() = 0;                                                                   // 02
		virtual void DoFinish(bool a_immediate) = 0;                                                  // 03
		virtual void DoApplyDuckingAttenuation([[maybe_unused]] std::uint16_t a_ducking) { return; }  // 04
		virtual void DoClearDucking() { return; }                                                     // 05
		virtual void DoPrepare() { return; }                                                          // 06

		virtual ~BSIMusicType();  // 07

		// members
		std::uint32_t                                           flags;              // 08
		std::int8_t                                             priority;           // 0C
		std::int8_t                                             padding;            // 0D
		std::uint16_t                                           ducksOtherMusicBy;  // 0E
		float                                                   fadeTime;           // 10
		std::uint32_t                                           currentTrackIndex;  // 14
		BSTArray<std::uint32_t>                                 trackHistory;       // 18
		BSTArray<BSIMusicTrack*>                                tracks;             // 30
		REX::EnumSet<BSIMusicTrack::MUSIC_STATUS, std::int32_t> typeStatus;         // 48
	};
	static_assert(sizeof(BSIMusicType) == 0x50);

	class __declspec(novtable) BSIReverbType
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIReverbType };
		static constexpr auto VTABLE{ VTABLE::BSIReverbType };

		// add
		virtual std::int32_t DoGetRoomLevel() const = 0;        // 00
		virtual std::int32_t DoGetRoomHFLevel() const = 0;      // 01
		virtual float        DoGetDecayTime() const = 0;        // 02
		virtual float        DoGetDecayHFRatio() const = 0;     // 03
		virtual std::int32_t DoGetReflectionLevel() const = 0;  // 04
		virtual float        DoGetReflectionDelay() const = 0;  // 05
		virtual std::int32_t DoGetReverbLevel() const = 0;      // 06
		virtual float        DoGetReverbDelay() const = 0;      // 07
		virtual float        DoGetDiffusion() const = 0;        // 08
		virtual float        DoGetDensity() const = 0;          // 09
		virtual float        DoGetHFReference() const = 0;      // 0A
	};
	static_assert(sizeof(BSIReverbType) == 0x8);

	class __declspec(novtable) BSISoundCategory
	{
	public:
		static constexpr auto RTTI{ RTTI::BSISoundCategory };
		static constexpr auto VTABLE{ VTABLE::BSISoundCategory };

		virtual ~BSISoundCategory() = default;  // 00

		// add
		virtual bool          Matches(BSISoundCategory* a_toCheck, bool a_exclusive) const = 0;                                 // 01
		virtual float         GetCategoryVolume() const = 0;                                                                    // 02
		virtual void          SetCategoryVolume(float a_newVolume) = 0;                                                         // 03
		virtual float         GetCategoryFrequency() const = 0;                                                                 // 04
		virtual void          SetCategoryFrequency(float a_newFreq) = 0;                                                        // 05
		virtual std::uint16_t GetCategoryAttenuation(BSISoundCategoryUtils::FadeType a_type) const = 0;                         // 06
		virtual void          SetCategoryAttenuation(BSISoundCategoryUtils::FadeType a_type, std::uint16_t a_attenuation) = 0;  // 07
		virtual bool          CategoryPaused() const = 0;                                                                       // 08
		virtual void          SetCategoryPaused(bool a_paused, bool a_exclusive) = 0;                                           // 09
		virtual bool          CategoryMute() const = 0;                                                                         // 0A
		virtual void          SetCategoryMute(bool a_mute, bool a_exclusive) = 0;                                               // 0B
		virtual float         GetMinFrequencyMult() const = 0;                                                                  // 0C
		virtual bool          GetBlockSpeedChange() const = 0;                                                                  // 0D
		virtual bool          GetSkipOPMOverrides() const = 0;                                                                  // 0E
		virtual const char*   GetDebugID() const = 0;                                                                           // 0F
	};
	static_assert(sizeof(BSISoundCategory) == 0x8);

	class __declspec(novtable) BSISoundDescriptor
	{
	public:
		static constexpr auto RTTI{ RTTI::BSISoundDescriptor };
		static constexpr auto VTABLE{ VTABLE::BSISoundDescriptor };
		struct BSIPlaybackCharacteristics;

		struct ExtraResolutionData;
		struct Resolution;

		virtual ~BSISoundDescriptor() = default;  // 00

		// add
		virtual bool DoResolve(Resolution& a_resolution, float a_distance, ExtraResolutionData* a_data) const = 0;   // 01
		virtual bool DoMultiResolve(BSScrapArray<Resolution>& a_resolution, ExtraResolutionData* a_data) const = 0;  // 02
		virtual bool DoAudibilityTest(float a_distance) const = 0;                                                   // 03
		virtual bool DoGetMultiResolves() const = 0;                                                                 // 04
	};
	static_assert(sizeof(BSISoundDescriptor) == 0x8);

	class __declspec(novtable) BSISoundOutputModel
	{
	public:
		static constexpr auto RTTI{ RTTI::BSISoundOutputModel };
		static constexpr auto VTABLE{ VTABLE::BSISoundOutputModel };
		struct BSIAttenuationCharacteristics;

		struct BSIAttenuationCharacteristics;

		virtual ~BSISoundOutputModel() = default;  // 00

		// add
		virtual bool                                 DoGetUsesHRTF() const = 0;                                                                               // 01
		virtual bool                                 DoGetHasSpeakerBias() const = 0;                                                                         // 02
		virtual bool                                 DoGetSpeakerBias(std::uint32_t a_srcChannels, std::uint32_t a_channel, float (&a_levels)[8]) const = 0;  // 03
		virtual bool                                 DoGetAttenuatesWithDistance() const = 0;                                                                 // 04
		virtual bool                                 DoGetUseDoppler() const = 0;                                                                             // 05
		virtual bool                                 DoGetUseSoSDelay() const = 0;                                                                            // 06
		virtual bool                                 DoGetAudibility(float a_distance) const = 0;                                                             // 07
		virtual std::uint32_t                        DoGetSupportedInputChannels() const = 0;                                                                 // 08
		virtual const BSIAttenuationCharacteristics* DoGetAttenuation() const = 0;                                                                            // 09
		virtual float                                DoGetReverbSendLevel() const = 0;                                                                        // 0A
		virtual bool                                 DoGetSupportsMonitor(std::uint32_t a_monitorID) const = 0;                                               // 0B
		virtual std::uint16_t                        DoGetStaticAttenuation() const = 0;                                                                      // 0C
		virtual const BSIAudioEffectChain*           DoGetEffectChain() const = 0;                                                                            // 0D
		virtual const char*                          DoGetDebugID() const = 0;                                                                                // 0E
		virtual bool                                 DoGetTryPlayThroughController() const = 0;                                                               // 0F
	};
	static_assert(sizeof(BSISoundOutputModel) == 0x8);

	class __declspec(novtable) BSMaterialObject
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMaterialObject };
		static constexpr auto VTABLE{ VTABLE::BSMaterialObject };

		struct DIRECTIONAL_DATA
		{
		public:
			// members
			float        falloffScale;     // 00
			float        falloffBias;      // 04
			float        noiseUVScale;     // 08
			float        materialUVScale;  // 0C
			NiPoint3     projectionDir;    // 10
			float        normalDampener;   // 1C
			float        red;              // 20
			float        green;            // 24
			float        blue;             // 28
			std::int32_t singlePass;       // 2C
		};
		static_assert(sizeof(DIRECTIONAL_DATA) == 0x30);

		virtual ~BSMaterialObject();  // 00

		// add
		virtual void EnsureLoaded() { return; }  // 01

		// members
		DIRECTIONAL_DATA                directionalData;  // 08
		BSTArray<NiPointer<NiProperty>> property;         // 38
	};
	static_assert(sizeof(BSMaterialObject) == 0x50);

	struct INTERIOR_DATA
	{
	public:
		// members
		std::uint32_t                       ambient;                           // 00
		std::uint32_t                       directional;                       // 04
		std::uint32_t                       fogColorNear;                      // 08
		float                               fogNear;                           // 0C
		float                               fogFar;                            // 10
		std::uint32_t                       directionalXY;                     // 14
		std::uint32_t                       directionalZ;                      // 18
		float                               directionalFade;                   // 1C
		float                               clipDist;                          // 20
		float                               fogPower;                          // 24
		BGSDirectionalAmbientLightingColors directionalAmbientLightingColors;  // 28
		std::uint32_t                       fogColorFar;                       // 48
		float                               fogClamp;                          // 4C
		float                               lightFadeStart;                    // 50
		float                               lightFadeEnd;                      // 54
		std::uint32_t                       lightingTemplateInheritanceFlags;  // 58
		float                               fogHeightMid;                      // 5C
		float                               fogHeightRange;                    // 60
		std::uint32_t                       fogColorHighNear;                  // 64
		std::uint32_t                       fogColorHighFar;                   // 68
		float                               fogHighDensityScale;               // 6C
		float                               fogNearColorScale;                 // 70
		float                               fogFarColorScale;                  // 74
		float                               fogHighNearColorScale;             // 78
		float                               fogHighFarColorScale;              // 7C
		float                               fogFarHeightMid;                   // 80
		float                               fogFarHeightRange;                 // 84
		std::uint32_t                       interiorOffset;                    // 88
	};
	static_assert(sizeof(INTERIOR_DATA) == 0x8C);

	struct __declspec(novtable) TESChildCell
	{
	public:
		static constexpr auto RTTI{ RTTI::TESChildCell };
		static constexpr auto VTABLE{ VTABLE::TESChildCell };

		virtual ~TESChildCell() = default;  // 00

		// add
		virtual TESObjectCELL* GetSaveParentCell() const = 0;  // 01
	};
	static_assert(sizeof(TESChildCell) == 0x8);

	class TESMagicCasterForm
	{
	public:
		static constexpr auto RTTI{ RTTI::TESMagicCasterForm };
	};
	static_assert(std::is_empty_v<TESMagicCasterForm>);

	class TESMagicTargetForm
	{
	public:
		static constexpr auto RTTI{ RTTI::TESMagicTargetForm };
	};
	static_assert(std::is_empty_v<TESMagicTargetForm>);

	class __declspec(novtable) TBO_InstanceData :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::TBO_InstanceData };
		static constexpr auto VTABLE{ VTABLE::TBO_InstanceData };

		virtual ~TBO_InstanceData() = default;  // 00

		// add
		virtual BGSKeywordForm*             GetKeywordData() const { return nullptr; }                                    // 01
		virtual void                        DeleteKeywordData() { return; }                                               // 02
		virtual void                        CreateKeywordData() { return; }                                               // 03
		virtual BGSBlockBashData*           GetBlockBashData() const { return nullptr; }                                  // 04
		virtual void                        DeleteBlockBashData() { return; }                                             // 05
		virtual void                        CreateBlockBashData() { return; }                                             // 06
		virtual BSTArray<EnchantmentItem*>* GetEnchantmentArray() const { return nullptr; }                               // 07
		virtual void                        DeleteEnchantmentArray() { return; }                                          // 08
		virtual void                        CreateEnchantmentArray() { return; }                                          // 09
		virtual BSTArray<BGSMaterialSwap*>* GetMaterialSwapArray() const { return nullptr; }                              // 0A
		virtual void                        DeleteMaterialSwapArray() { return; }                                         // 0B
		virtual void                        CreateMaterialSwapArray() { return; }                                         // 0C
		virtual float                       GetWeight() const { return -1.0F; }                                           // 0D
		virtual std::int32_t                GetValue() const { return -1; }                                               // 0E
		virtual std::uint32_t               GetHealth() const { return 0; }                                               // 0F
		virtual float                       GetColorRemappingIndex() const { return std::numeric_limits<float>::max(); }  // 10
		virtual void                        PostAttach3D(NiAVObject* a_obj3D, TESObjectREFR* a_ref) const;                // 11
		virtual void                        PostApplyMods(const TESBoundObject*) { return; }                              // 12
	};
	static_assert(sizeof(TBO_InstanceData) == 0x10);

	class __declspec(novtable) BaseFormComponent
	{
	public:
		static constexpr auto RTTI{ RTTI::BaseFormComponent };
		static constexpr auto VTABLE{ VTABLE::BaseFormComponent };

		virtual ~BaseFormComponent() = default;  // 00

		F4_HEAP_REDEFINE_NEW(BaseFormComponent);

		// add
		virtual std::uint32_t GetFormComponentType() const { return 0; }  // 01
		virtual void          InitializeDataComponent() = 0;              // 02
		virtual void          ClearDataComponent() = 0;                   // 03
		/**
		 * Slot 04, called once the owning form is loaded: an override turns the form IDs the component loaded into
		 * forms through a_owner's file (the form that holds the component), and leaves them alone for a null owner.
		 */
		virtual void InitComponent([[maybe_unused]] TESForm* a_owner) { return; }                                              // 04
		virtual void CopyComponent([[maybe_unused]] BaseFormComponent* a_copy) { return; }                                     // 06
		virtual void CopyComponent([[maybe_unused]] BaseFormComponent* a_copy, [[maybe_unused]] TESForm* a_owner) { return; }  // 05
	};
	static_assert(sizeof(BaseFormComponent) == 0x8);

	class __declspec(novtable) TESTexture :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESTexture };
		static constexpr auto VTABLE{ VTABLE::TESTexture };

		// override (BaseFormComponent)
		void InitializeDataComponent() override;          // 02
		void ClearDataComponent() override { return; }    // 03
		void CopyComponent(BaseFormComponent*) override;  // 06

		// add
		virtual std::uint32_t GetMaxAllowedSize() { return 0; }                       // 07
		virtual const char*   GetAsNormalFile(BSStringT<char>& a_outFilename) const;  // 08
		virtual const char*   GetDefaultPath() const { return "Textures\\"; }         // 09

		/**
		 * Sets textureName to a_name.
		 */
		void SetTextureName(const char* a_name)
		{
			using func_t = decltype(&TESTexture::SetTextureName);
			static REL::Relocation<func_t> func{ REL::RelocationID(512042, 2193429) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * Copies a_path into a_out (MAX_PATH characters) with "_sk.dds" from its last '.' on; a path without a '.' is
		 * copied as it is.
		 */
		static void GetAsSkinFile(const char* a_path, char* a_out)
		{
			using func_t = decltype(&TESTexture::GetAsSkinFile);
			static REL::Relocation<func_t> func{ REL::VariantID(1047813, 2193422, 0x170150) };  // VR: tested
			return func(a_path, a_out);
		}

		// Reads the texture's name from the record's current chunk, as its form loads: a hook target. It runs while
		// the game loads its data files: called later, it breaks the loaded data.
		static constexpr REL::RelocationID LoadTextureChunkID{ 954557, 2193423 };  // VR: checked

		/**
		 * True when a_other isn't a TESTexture or names another texture, false for the same name.
		 */
		[[nodiscard]] bool CompareComponent(BaseFormComponent* a_other) const
		{
			using func_t = decltype(&TESTexture::CompareComponent);
			static REL::Relocation<func_t> func{ REL::VariantID(290883, 2193417, 0x16FE80) };  // VR: tested
			return func(this, a_other);
		}

		/**
		 * a_form's texture name when it is a TESTexture, else the name another getter finds for it (a_ref may help
		 * there); "" when neither has one.
		 */
		[[nodiscard]] static const char* GetTextureName(TESForm* a_form, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESTexture::GetTextureName);
			static REL::Relocation<func_t> func{ REL::VariantID(63246, 2193425, 0x1702C0) };  // VR: tested
			return func(a_form, a_ref);
		}

		/**
		 * The same for a_form's message icon (BGSMessageIcon).
		 */
		[[nodiscard]] static const char* GetMessageIconName(TESForm* a_form, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESTexture::GetMessageIconName);
			static REL::Relocation<func_t> func{ REL::VariantID(408656, 2193426, 0x170340) };  // VR: tested
			return func(a_form, a_ref);
		}

		/**
		 * The length of a_form's texture name when it is a TESTexture, else 0.
		 */
		[[nodiscard]] static std::uint32_t GetTextureNameLength(TESForm* a_form)
		{
			using func_t = decltype(&TESTexture::GetTextureNameLength);
			static REL::Relocation<func_t> func{ REL::VariantID(1473045, 2193424, 0x170280) };  // VR: tested
			return func(a_form);
		}

		// members
		BSFixedString textureName;  // 08
	};
	static_assert(sizeof(TESTexture) == 0x10);

	class __declspec(novtable) TESIcon :
		public TESTexture  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESIcon };
		static constexpr auto VTABLE{ VTABLE::TESIcon };
	};
	static_assert(sizeof(TESIcon) == 0x10);

	enum class KeywordType
	{
		kNone,
		kComponentTechLevel,
		kAttachPoint,
		kComponentProperty,
		kInstantiationFilter,
		kModAssociation,
		kSound,
		kAnimArchetype,
		kFunctionCall,
		kRecipeFilter,
		kAttractionType,
		kDialogueSubtype,
		kQuestTarget,
		kAnimFlavor,
		kAnimGender,
		kAnimFaceArchetype,
		kQuestGroup,
		kAnimInjured,
		kDispelEffect,

		kTotal
	};

	template <KeywordType TYPE>
	class BGSTypedKeywordValue
	{
	public:
		// members
		std::uint16_t keywordIndex;  // 0
	};

	namespace detail
	{
		[[nodiscard]] BGSKeyword*   BGSKeywordGetTypedKeywordByIndex(KeywordType a_type, std::uint16_t a_index);
		[[nodiscard]] std::uint16_t BGSKeywordGetIndexForTypedKeyword(BGSKeyword* a_keyword, KeywordType a_type);
	}

	template <KeywordType TYPE>
	class BGSTypedKeywordValueArray
	{
	public:
		void AddKeyword(BGSKeyword* a_keyword)
		{
			if (a_keyword && !HasKeyword(a_keyword)) {
				MemoryManager&              mm = MemoryManager::GetSingleton();
				BGSTypedKeywordValue<TYPE>* newArray = (BGSTypedKeywordValue<TYPE>*)mm.Allocate(2 * (size + 1), 0, false);
				for (int i = 0; i < size; ++i) {
					newArray[i] = array[i];
				}
				BGSTypedKeywordValue<TYPE> newValue;
				newValue.keywordIndex = detail::BGSKeywordGetIndexForTypedKeyword(a_keyword, TYPE);
				newArray[size] = newValue;
				mm.Deallocate(array, false);
				array = newArray;
				++size;
			}
		}

		[[nodiscard]] bool HasKeyword(BGSKeyword* a_keyword)
		{
			for (std::uint32_t i = 0; i < size; ++i) {
				const auto kywd = detail::BGSKeywordGetTypedKeywordByIndex(TYPE, array[i].keywordIndex);
				if (kywd == a_keyword) {
					return true;
				}
			}
			return false;
		}

		// members
		BGSTypedKeywordValue<TYPE>* array;  // 00
		std::uint32_t               size;   // 08
	};

	class __declspec(novtable) BGSAttachParentArray :
		public BaseFormComponent,                                    // 00
		public BGSTypedKeywordValueArray<KeywordType::kAttachPoint>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAttachParentArray };
		static constexpr auto VTABLE{ VTABLE::BGSAttachParentArray };

		// override (BaseFormComponent)
		std::uint32_t GetFormComponentType() const override { return 'APPA'; }  // 01
		void          InitializeDataComponent() override { return; }            // 02
		void          ClearDataComponent() override;                            // 03
		void          CopyComponent(BaseFormComponent*) override { return; }    // 06
		void          CopyComponent(BaseFormComponent*, TESForm*) override;     // 05

		void SetParentGroupNumber(BGSKeyword* a_parent, std::uint32_t a_groupID)
		{
			using func_t = decltype(&BGSAttachParentArray::SetParentGroupNumber);
			static REL::Relocation<func_t> func{ REL::RelocationID(1412266, 2189125) };
			return func(this, a_parent, a_groupID);
		}

		/**
		 * Forgets the group numbers of all of this array's parents (SetParentGroupNumber).
		 */
		void ClearAllParentGroups()
		{
			using func_t = decltype(&BGSAttachParentArray::ClearAllParentGroups);
			static REL::Relocation<func_t> func{ REL::RelocationID(214135, 2189127) };  // VR: tested
			return func(this);
		}

		/**
		 * The group a_parent is in, 0 without one. The groups are in a map of the game's by the array's address.
		 */
		[[nodiscard]] std::uint32_t GetParentGroupNumber(BGSKeyword* a_parent) const
		{
			using func_t = decltype(&BGSAttachParentArray::GetParentGroupNumber);
			static REL::Relocation<func_t> func{ REL::RelocationID(1332771, 2189124) };  // VR: tested
			return func(this, a_parent);
		}
	};
	static_assert(sizeof(BGSAttachParentArray) == 0x18);

	struct AttackData
	{
	public:
		// members
		float         damageMult;        // 00
		float         attackChance;      // 04
		SpellItem*    attackSpell;       // 08
		std::uint32_t flags;             // 10
		float         attackAngle;       // 14
		float         strikeAngle;       // 18
		std::int32_t  staggerOffset;     // 1C
		BGSKeyword*   attackType;        // 20
		float         knockdown;         // 28
		float         recoveryTime;      // 2C
		float         actionPointsMult;  // 30
	};
	static_assert(sizeof(AttackData) == 0x38);

	namespace BGSAttackDataUtils
	{
		/**
		 * Whether an animation event belongs to a melee attack: its name begins with "melee" or "syncAttack".
		 */
		[[nodiscard]] inline bool IsCombatEvent(const char* a_event)
		{
			using func_t = decltype(&IsCombatEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(980685, 2209779) };  // VR: tested
			return func(a_event);
		}
	}

	class __declspec(novtable) BGSAttackData :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAttackData };
		static constexpr auto VTABLE{ VTABLE::BGSAttackData };

		// members
		BSFixedString event;              // 10
		AttackData    data;               // 18
		BGSEquipSlot* weaponEquipSlot;    // 50
		BGSEquipSlot* requiredEquipSlot;  // 58
	};
	static_assert(sizeof(BGSAttackData) == 0x60);

	class __declspec(novtable) BGSAttackDataMap :
		public NiRefObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAttackDataMap };
		static constexpr auto VTABLE{ VTABLE::BGSAttackDataMap };

		// members
		BSTHashMap<BSFixedString, NiPointer<BGSAttackData>> attackDataMap;    // 10
		TESRace*                                            defaultDataRace;  // 40
	};
	static_assert(sizeof(BGSAttackDataMap) == 0x48);

	class __declspec(novtable) BGSAttackDataForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAttackDataForm };
		static constexpr auto VTABLE{ VTABLE::BGSAttackDataForm };

		// members
		NiPointer<BGSAttackDataMap> attackDataMap;  // 08
	};
	static_assert(sizeof(BGSAttackDataForm) == 0x10);

	struct __declspec(novtable) BIPED_MODEL
	{
	public:
		// f4sevr-port: weightClass exists in the source SDK (kept named instead of pad).
		// Init value at construction is 2 (= kWeightNone).
		enum WeightClass : std::uint32_t
		{
			kWeightLight = 0,
			kWeightHeavy = 1,
			kWeightNone = 2,
		};

		// members
		std::uint32_t bipedObjectSlots;  // 0
		std::uint32_t weightClass;       // 4 (f4sevr-port: was undeclared/padding)
	};
	static_assert(sizeof(BIPED_MODEL) == 0x8);

	class __declspec(novtable) BGSBipedObjectForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSBipedObjectForm };
		static constexpr auto VTABLE{ VTABLE::BGSBipedObjectForm };

		/**
		 * The biped object component of an armor or an armor addon, null for any other form.
		 */
		[[nodiscard]] static BGSBipedObjectForm* GetFormAsBipedObject(TESForm* a_form)
		{
			using func_t = decltype(&BGSBipedObjectForm::GetFormAsBipedObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(979255, 2192639) };  // VR: tested
			return func(a_form);
		}

		[[nodiscard]] std::uint32_t GetFilledSlots() const noexcept { return bipedModelData.bipedObjectSlots; }

		// f4sevr-port: slot-mask mutators (f4sevr Forms.h: GetSlotMask/SetSlotMask/AddSlotToMask/RemoveSlotFromMask).
		// Same semantics as GetFilledSlots above for the read path.
		[[nodiscard]] std::uint32_t GetSlotMask() const noexcept { return bipedModelData.bipedObjectSlots; }
		void                        SetSlotMask(std::uint32_t a_mask) noexcept { bipedModelData.bipedObjectSlots = a_mask; }
		std::uint32_t               AddSlotToMask(std::uint32_t a_slot) noexcept
		{
			bipedModelData.bipedObjectSlots |= a_slot;
			return bipedModelData.bipedObjectSlots;
		}
		std::uint32_t RemoveSlotFromMask(std::uint32_t a_slot) noexcept
		{
			bipedModelData.bipedObjectSlots &= ~a_slot;
			return bipedModelData.bipedObjectSlots;
		}

		// members
		BIPED_MODEL bipedModelData;  // 08 (now 8 bytes incl. weightClass)
	};
	static_assert(sizeof(BGSBipedObjectForm) == 0x10);

	class __declspec(novtable) BGSBlockBashData :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSBlockBashData };
		static constexpr auto VTABLE{ VTABLE::BGSBlockBashData };

		// members
		BGSImpactDataSet* blockBashImpactDataSet;  // 08
		BGSMaterialType*  altBlockMaterialType;    // 10
	};
	static_assert(sizeof(BGSBlockBashData) == 0x18);

	class __declspec(novtable) BGSCraftingUseSound :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSCraftingUseSound };
		static constexpr auto VTABLE{ VTABLE::BGSCraftingUseSound };

		/**
		 * A form's craftingUseSound; null for a form without the component.
		 */
		[[nodiscard]] static BGSSoundDescriptorForm* GetCraftingUseSound(const TESForm* a_form)
		{
			using func_t = decltype(&BGSCraftingUseSound::GetCraftingUseSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(278311, 2189157) };  // VR: tested
			return func(a_form);
		}

		// members
		BGSSoundDescriptorForm* craftingUseSound;  // 08
	};
	static_assert(sizeof(BGSCraftingUseSound) == 0x10);

	class DestructibleObjectStage
	{
	public:
		// members
		std::int8_t           modelDamageStage;     // 00
		std::int8_t           healthPercentage;     // 01
		std::int8_t           flags;                // 02
		std::uint32_t         selfDamagePerSecond;  // 04
		BGSExplosion*         explosion;            // 08
		BGSDebris*            debris;               // 10
		std::uint32_t         debrisCount;          // 18
		BGSModelMaterialSwap* replacementModel;     // 20
		BSFixedString         sequenceName;         // 28
	};
	static_assert(sizeof(DestructibleObjectStage) == 0x30);

	struct DestructibleObjectData
	{
	public:
		// members
		std::uint32_t                                                   health;                      // 00
		std::int8_t                                                     numStages;                   // 04
		std::int8_t                                                     flags;                       // 05
		DestructibleObjectStage**                                       stagesArray;                 // 08
		BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* damageTypes;                 // 10
		volatile std::int32_t                                           replacementModelRefCount;    // 18
		NiPointer<QueuedFile>                                           preloadedReplacementModels;  // 20
	};
	static_assert(sizeof(DestructibleObjectData) == 0x28);

	class __declspec(novtable) BGSDestructibleObjectForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSDestructibleObjectForm };
		static constexpr auto VTABLE{ VTABLE::BGSDestructibleObjectForm };

		/**
		 * Makes a_ref whole again: its destruction stage, health and destroyed flag taken off and its 3D put back to the
		 * undamaged model, with the destruction event sent. Nothing for an object that can't be destroyed. It also enables a
		 * reference that is disabled and has no enable parent.
		 */
		static void ClearDestruction(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&BGSDestructibleObjectForm::ClearDestruction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1163157, 2192700) };  // VR: verified
			return func(a_ref);
		}

		/**
		 * The destructible component of a base form, null for a type that has none.
		 */
		[[nodiscard]] static BGSDestructibleObjectForm* GetDestructionForm(TESForm* a_form)
		{
			using func_t = decltype(&BGSDestructibleObjectForm::GetDestructionForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(65291, 2192671, 65291, 2192671) };  // VR: tested
			return func(a_form);
		}

		/**
		 * Damages a_ref by a_damage less what it resists of a_damageType, and moves it on to the stage it then is in. Null for
		 * plain damage.
		 */
		void DamageObject(TESObjectREFR* a_ref, ActorValueInfo* a_damageType, float a_damage, bool a_selfDamage)
		{
			using func_t = void (*)(BGSDestructibleObjectForm*, TESObjectREFR*, ActorValueInfo*, float, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(774939, 2192676) };  // VR: tested
			return func(this, a_ref, a_damageType, a_damage, a_selfDamage);
		}

		/**
		 * Sets a_ref's 3D to the damage stage its health is in, whether it is in one; a_always sets the undamaged one too.
		 */
		bool UpdateCurrentDamageStage(TESObjectREFR* a_ref, bool a_always)
		{
			using func_t = decltype(&BGSDestructibleObjectForm::UpdateCurrentDamageStage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1382943, 2192683) };  // VR: tested
			return func(this, a_ref, a_always);
		}

		/**
		 * Damages a_ref by a_damage as it is, and moves it on to the stage it then is in. The overload with a damage type ends here.
		 * Without a_selfDamage it stops before a stage whose flag 8 is set.
		 */
		void DamageObject(TESObjectREFR* a_ref, float a_damage, bool a_selfDamage)
		{
			using func_t = void (*)(BGSDestructibleObjectForm*, TESObjectREFR*, float, bool);
			static REL::Relocation<func_t> func{ REL::VariantID(210663, 2192675, 0x141210) };  // VR: tested
			return func(this, a_ref, a_damage, a_selfDamage);
		}

		// members
		DestructibleObjectData* data;  // 08
	};
	static_assert(sizeof(BGSDestructibleObjectForm) == 0x10);

	class __declspec(novtable) BGSEquipType :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSEquipType };
		static constexpr auto VTABLE{ VTABLE::BGSEquipType };

		// GetEquipSlot of any form, null for one that can't be equipped.
		[[nodiscard]] static BGSEquipSlot* GetEquipSlotForForm(const TESForm* a_form, const TBO_InstanceData* a_data)
		{
			using func_t = decltype(&BGSEquipType::GetEquipSlotForForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(723322, 2192731) };  // VR: tested
			return func(a_form, a_data);
		}

		// The a_index-th base slot (one with no parents) under the item's equip slot, depth first: the slot bit a_index
		// of BGSInventoryItem::Stack::Flag::kSlotMask stands for.
		[[nodiscard]] static BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& a_item, std::uint32_t a_index)
		{
			using func_t = BGSEquipSlot* (*)(const BGSObjectInstance&, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1068313, 2192733) };  // VR: tested
			return func(a_item, a_index);
		}

		// The bit of kSlotMask for a slot of the item: the other way round.
		[[nodiscard]] static std::uint32_t GetEquipSlotIndex(const BGSObjectInstance& a_item, const BGSEquipSlot* a_slot)
		{
			using func_t = decltype(&BGSEquipType::GetEquipSlotIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(536618, 2192734) };  // VR: tested
			return func(a_item, a_slot);
		}

		// add
		[[nodiscard]] virtual BGSEquipSlot* GetEquipSlot([[maybe_unused]] const TBO_InstanceData* a_data) const { return equipSlot; }  // 07
		virtual void                        SetEquipSlot(BGSEquipSlot* a_slot) { equipSlot = a_slot; }                                 // 08

		// members
		BGSEquipSlot* equipSlot;  // 08
	};
	static_assert(sizeof(BGSEquipType) == 0x10);

	class __declspec(novtable) BGSFeaturedItemMessage :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSFeaturedItemMessage };
		static constexpr auto VTABLE{ VTABLE::BGSFeaturedItemMessage };

		// members
		BGSMessage* featuredItemMessage;  // 08
	};
	static_assert(sizeof(BGSFeaturedItemMessage) == 0x10);

	class __declspec(novtable) BGSForcedLocRefType :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSForcedLocRefType };
		static constexpr auto VTABLE{ VTABLE::BGSForcedLocRefType };

		// members
		BGSLocationRefType* forcedType;  // 08
	};
	static_assert(sizeof(BGSForcedLocRefType) == 0x10);

	class __declspec(novtable) BGSIdleCollection :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSIdleCollection };
		static constexpr auto VTABLE{ VTABLE::BGSIdleCollection };

		// members
		std::int8_t   idleFlags;          // 08
		std::int8_t   idleCount;          // 09
		TESIdleForm** idleArray;          // 10
		float         timerCheckForIdle;  // 18
	};
	static_assert(sizeof(BGSIdleCollection) == 0x20);

	class __declspec(novtable) BGSInstanceNamingRulesForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSInstanceNamingRulesForm };
		static constexpr auto VTABLE{ VTABLE::BGSInstanceNamingRulesForm };

		// members
		BGSInstanceNamingRules* instanceNamingRules;  // 08
	};
	static_assert(sizeof(BGSInstanceNamingRulesForm) == 0x10);

	class __declspec(novtable) IKeywordFormBase
	{
	public:
		static constexpr auto RTTI{ RTTI::IKeywordFormBase };
		static constexpr auto VTABLE{ VTABLE::IKeywordFormBase };

		virtual ~IKeywordFormBase() = default;  // 00

		// add
		virtual bool HasKeyword(const BGSKeyword* a_keyword, const TBO_InstanceData* a_data = nullptr) const = 0;                   // 01
		virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>& a_outKeywords, const TBO_InstanceData* a_data) const = 0;  // 02
	};
	static_assert(sizeof(IKeywordFormBase) == 0x8);

	class __declspec(novtable) BGSKeywordForm :
		public BaseFormComponent,  // 00
		public IKeywordFormBase    // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSKeywordForm };
		static constexpr auto VTABLE{ VTABLE::BGSKeywordForm };

		// override (BaseFormComponent)
		void InitializeDataComponent() override { return; }                         // 02
		void ClearDataComponent() override;                                         // 03
		void InitComponent([[maybe_unused]] TESForm* a_owner) override { return; }  // 04
		void CopyComponent(BaseFormComponent*) override;                            // 06

		// override (IKeywordFormBase)
		bool HasKeyword(const BGSKeyword* a_keyword, const TBO_InstanceData* a_data = nullptr) const override;  // 01
		void CollectAllKeywords(BSScrapArray<const BGSKeyword*>&, const TBO_InstanceData*) const override;      // 02

		// add
		virtual BGSKeyword* GetDefaultKeyword() const { return nullptr; }  // 07

		void CopyKeywords(const std::vector<RE::BGSKeyword*>& a_copiedData);

		void AddKeyword(BGSKeyword* a_keyword)
		{
			using func_t = decltype(&BGSKeywordForm::AddKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(762999, 2192766) };  // VR: tested
			return func(this, a_keyword);
		}

		bool AddKeywords(const std::vector<BGSKeyword*>& a_keywords);

		void ClearAllKeywords()
		{
			using func_t = decltype(&BGSKeywordForm::ClearAllKeywords);
			static REL::Relocation<func_t> func{ REL::RelocationID(1121947, 2192765) };  // VR: checked
			return func(this);
		}

		/**
		* Reads the keyword list from a_file's current chunk, keeping only the forms that are keywords.
		*/
		void Load(TESFile* a_file)
		{
			using func_t = decltype(&BGSKeywordForm::Load);
			static REL::Relocation<func_t> func{ REL::RelocationID(924700, 2192758) };  // VR: tested
			return func(this, a_file);
		}

		[[nodiscard]] bool ContainsKeywordString(std::string_view a_editorID) const;
		[[nodiscard]] bool HasKeywordID(TESFormID a_formID) const;
		[[nodiscard]] bool HasKeywordString(std::string_view a_editorID) const;

		void ForEachKeyword(std::function<BSContainer::ForEachResult(BGSKeyword*)> a_callback) const
		{
			if (keywords) {
				for (std::uint32_t idx = 0; idx < numKeywords; ++idx) {
					if (keywords[idx] && a_callback(keywords[idx]) == BSContainer::ForEachResult::kStop) {
						return;
					}
				}
			}
		}

		[[nodiscard]] std::optional<BGSKeyword*> GetKeywordAt(std::uint32_t a_idx) const
		{
			if (a_idx < numKeywords) {
				return std::make_optional(keywords[a_idx]);
			} else {
				return std::nullopt;
			}
		}

		[[nodiscard]] std::optional<std::uint32_t> GetKeywordIndex(BGSKeyword* a_keyword) const
		{
			if (keywords) {
				for (std::uint32_t i = 0; i < numKeywords; ++i) {
					if (keywords[i] == a_keyword) {
						return i;
					}
				}
			}
			return std::nullopt;
		}

		[[nodiscard]] std::uint32_t GetNumKeywords() const { return numKeywords; };

		void RemoveKeyword(BGSKeyword* a_keyword)
		{
			using func_t = decltype(&BGSKeywordForm::RemoveKeyword);
			static REL::Relocation<func_t> func{ REL::RelocationID(921694, 2192767) };
			return func(this, a_keyword);
		}

		bool RemoveKeywords(const std::vector<BGSKeyword*>& a_keywords);

		// members
		BGSKeyword**  keywords;     // 10
		std::uint32_t numKeywords;  // 18
	};
	static_assert(sizeof(BGSKeywordForm) == 0x20);

	class __declspec(novtable) BGSMenuDisplayObject :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMenuDisplayObject };
		static constexpr auto VTABLE{ VTABLE::BGSMenuDisplayObject };

		// members
		TESBoundObject* menuDispObject;  // 08
	};
	static_assert(sizeof(BGSMenuDisplayObject) == 0x10);

	class __declspec(novtable) BGSMessageIcon :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMessageIcon };
		static constexpr auto VTABLE{ VTABLE::BGSMessageIcon };

		// override (BaseFormComponent)
		void InitializeDataComponent() override;          // 02
		void ClearDataComponent() override;               // 03
		void CopyComponent(BaseFormComponent*) override;  // 06

		[[nodiscard]] const BSFixedString& GetMessageIconTextureName() const noexcept { return icon.textureName; }
		void                               SetMessageIconTextureName(BSFixedString a_texture) { icon.textureName = std::move(a_texture); }

		// Address Library ID of LoadMessageIcon, to hook: it runs only while a record loads.
		static constexpr REL::RelocationID LoadMessageIconID{ 1367951, 2192785 };

		/**
		 * Reads a_icon's texture from the record a_file is on. Runs only at load: call it from a hook of a form's
		 * Load, never after.
		 */
		static void LoadMessageIcon(BGSMessageIcon* a_icon, TESFile* a_file)
		{
			using func_t = decltype(&BGSMessageIcon::LoadMessageIcon);
			static REL::Relocation<func_t> func{ REL::RelocationID(1367951, 2192785) };  // VR: tested
			return func(a_icon, a_file);
		}

		// members
		TESIcon icon;  // 08
	};
	static_assert(sizeof(BGSMessageIcon) == 0x18);

	class __declspec(novtable) BGSNativeTerminalForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSNativeTerminalForm };
		static constexpr auto VTABLE{ VTABLE::BGSNativeTerminalForm };

		// members
		BGSTerminal* terminal;  // 08
	};
	static_assert(sizeof(BGSNativeTerminalForm) == 0x10);

	class __declspec(novtable) BGSOverridePackCollection :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSOverridePackCollection };
		static constexpr auto VTABLE{ VTABLE::BGSOverridePackCollection };

		// members
		BGSListForm* spectatorOverRidePackList;      // 08
		BGSListForm* observeCorpseOverRidePackList;  // 10
		BGSListForm* guardWarnOverRidePackList;      // 18
		BGSListForm* enterCombatOverRidePackList;    // 20
		BGSListForm* followerCommandPackList;        // 28
		BGSListForm* elevatorOverRidePackList;       // 30
	};
	static_assert(sizeof(BGSOverridePackCollection) == 0x38);

	struct PerkRankData
	{
	public:
		PerkRankData(BGSPerk* a_perk, std::int8_t a_rank) :
			perk(a_perk), currentRank(a_rank)
		{}

		F4_HEAP_REDEFINE_NEW(PerkRankData);

		// members
		BGSPerk*    perk;         // 00
		std::int8_t currentRank;  // 08
	};
	static_assert(sizeof(PerkRankData) == 0x10);

	class __declspec(novtable) BGSPerkRankArray :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPerkRankArray };
		static constexpr auto VTABLE{ VTABLE::BGSPerkRankArray };

		virtual ~BGSPerkRankArray()  // 00
		{
			ClearPerks(false);
		}

		// override
		virtual void InitializeDataComponent() override;                 // 02
		virtual void ClearDataComponent() override;                      // 03
		virtual void InitComponent(TESForm* a_owner) override;           // 04
		virtual void CopyComponent(BaseFormComponent* a_copy) override;  // 06

		void AllocatePerkRankArray(std::uint32_t a_count)
		{
			using func_t = decltype(&BGSPerkRankArray::AllocatePerkRankArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(888419, 2192837) };
			return func(this, a_count);
		}

		void ClearPerks(bool a_removeFormUser)
		{
			using func_t = decltype(&BGSPerkRankArray::ClearPerks);
			static REL::Relocation<func_t> func{ REL::RelocationID(1247917, 2192836) };
			return func(this, a_removeFormUser);
		}

		// members
		PerkRankData* perks;      // 08
		std::uint32_t perkCount;  // 10
	};
	static_assert(sizeof(BGSPerkRankArray) == 0x18);

	class __declspec(novtable) BGSPickupPutdownSounds :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPickupPutdownSounds };
		static constexpr auto VTABLE{ VTABLE::BGSPickupPutdownSounds };

		/**
		 * The pickup sound of a form's BGSPickupPutdownSounds; with a_useDefault, when it has none, the default object of
		 * its form type (a generic one for the rest). Null when neither.
		 */
		[[nodiscard]] static BGSSoundDescriptorForm* GetPickupSound(TESForm* a_form, bool a_useDefault)
		{
			using func_t = decltype(&BGSPickupPutdownSounds::GetPickupSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(912916, 2192847) };  // VR: tested
			return func(a_form, a_useDefault);
		}

		/**
		 * The putdown sound, as GetPickupSound.
		 */
		[[nodiscard]] static BGSSoundDescriptorForm* GetPutdownSound(TESForm* a_form, bool a_useDefault)
		{
			using func_t = decltype(&BGSPickupPutdownSounds::GetPutdownSound);
			static REL::Relocation<func_t> func{ REL::RelocationID(460044, 2192848) };  // VR: tested
			return func(a_form, a_useDefault);
		}

		// members
		BGSSoundDescriptorForm* pickupSound;   // 08
		BGSSoundDescriptorForm* putdownSound;  // 10
	};
	static_assert(sizeof(BGSPickupPutdownSounds) == 0x18);

	class __declspec(novtable) BGSPreloadable :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPreloadable };
		static constexpr auto VTABLE{ VTABLE::BGSPreloadable };

		// add
		virtual void QueueModelsImpl(void* a_queued, IO_TASK_PRIORITY, QueuedFile*, const TBO_InstanceData*) = 0;  // 07 - todo
	};
	static_assert(sizeof(BGSPreloadable) == 0x8);

	class __declspec(novtable) BGSPreviewTransform :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPreviewTransform };
		static constexpr auto VTABLE{ VTABLE::BGSPreviewTransform };

		// override (BaseFormComponent)
		std::uint32_t GetFormComponentType() const override { return 'NRTP'; }     // 01
		void          InitializeDataComponent() override { transform = nullptr; }  // 02
		void          ClearDataComponent() override { return; }                    // 03
		void          InitComponent(TESForm* a_owner) override;                    // 04
		void          CopyComponent(BaseFormComponent*) override { return; }       // 06
		void          CopyComponent(BaseFormComponent*, TESForm*) override;        // 05

		// members
		BGSTransform* transform;  // 08
	};
	static_assert(sizeof(BGSPreviewTransform) == 0x10);

	class __declspec(novtable) BGSPropertySheet :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPropertySheet };
		static constexpr auto VTABLE{ VTABLE::BGSPropertySheet };

		/**
		 * The sheet's number for an actor value, 0 when it lists none.
		 */
		[[nodiscard]] float GetPropertyValue(ActorValueInfo& a_info)
		{
			using func_t = decltype(&BGSPropertySheet::GetPropertyValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(896561, 2189303) };  // VR: verified
			return func(this, a_info);
		}

		// members
		BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* properties;  // 08
	};
	static_assert(sizeof(BGSPropertySheet) == 0x10);

	class __declspec(novtable) BGSSkinForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSkinForm };
		static constexpr auto VTABLE{ VTABLE::BGSSkinForm };

		/**
		 * The skin of a_form's BGSSkinForm (formSkin); null when a_form has none.
		 */
		[[nodiscard]] static TESObjectARMO* QFormSkin(TESForm* a_form)
		{
			using func_t = decltype(&BGSSkinForm::QFormSkin);
			static REL::Relocation<func_t> func{ REL::VariantID(1217417, 2192856, 0x14DF50) };  // VR: tested
			return func(a_form);
		}

		/**
		 * The editor ID of a_form's skin (QFormSkin), "" without one.
		 */
		[[nodiscard]] static const char* GetFormSkinEditorID(TESForm* a_form)
		{
			using func_t = decltype(&BGSSkinForm::GetFormSkinEditorID);
			static REL::Relocation<func_t> func{ REL::VariantID(1389646, 2192857, 0x14DF90) };  // VR: tested
			return func(a_form);
		}

		// members
		TESObjectARMO* formSkin;  // 08
	};
	static_assert(sizeof(BGSSkinForm) == 0x10);

	class __declspec(novtable) BGSSoundTagComponent :
		public BaseFormComponent  // 0
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSoundTagComponent };
		static constexpr auto VTABLE{ VTABLE::BGSSoundTagComponent };

		// override (BaseFormComponent)
		std::uint32_t GetFormComponentType() const override { return 'CTAC'; }  // 01
		void          InitializeDataComponent() override { return; }            // 02
		void          ClearDataComponent() override;                            // 03
		void          InitComponent(TESForm* a_owner) override;                 // 04
		void          CopyComponent(BaseFormComponent*) override { return; }    // 06
		void          CopyComponent(BaseFormComponent*, TESForm*) override;     // 05
	};
	static_assert(sizeof(BGSSoundTagComponent) == 0x8);

	class ContainerItemExtra
	{
	public:
		union Conditional
		{
			Conditional() :
				ownerGlobal(nullptr)
			{}
			~Conditional() = default;

			F4_HEAP_REDEFINE_NEW(Conditional);

			TESGlobal*   ownerGlobal;
			std::int32_t ownerRank;
			void*        u;
		};
		static_assert(sizeof(Conditional) == 0x8);

		// CHANGED: healthMult starts at 1.0, the engine's default (full health), not 100.
		ContainerItemExtra() :
			ownerForm(nullptr),
			conditional(),
			healthMult(1.0f)
		{}
		ContainerItemExtra(TESForm* a_owner) :
			ownerForm(a_owner),
			conditional(),
			healthMult(1.0f)
		{}

		F4_HEAP_REDEFINE_NEW(ContainerItemExtra);

		/**
		* Sets healthMult to a_health kept in [0, 2], as the engine's ContainerItemExtra::AdjustHealthPercent does
		* (1.10.984+ 2190032: minss 2.0, maxss 0; og and VR inline it).
		*/
		void AdjustHealthPercent(float a_health) noexcept
		{
			healthMult = std::max(std::min(a_health, 2.0f), 0.0f);
		}

		// members
		TESForm*    ownerForm;    // 00
		Conditional conditional;  // 08
		float       healthMult;   // 10 - the item's health, 1.0 for full (no ExtraHealth); AdjustHealthPercent keeps it in [0, 2]
	};
	static_assert(sizeof(ContainerItemExtra) == 0x18);

	class ContainerObject
	{
	public:
		ContainerObject(TESBoundObject* a_obj, std::int32_t a_count) :
			count(a_count),
			obj(a_obj),
			itemExtra()
		{}
		ContainerObject(TESBoundObject* a_obj, std::int32_t a_count, TESForm* a_ownerForm) :
			count(a_count),
			obj(a_obj),
			itemExtra(new ContainerItemExtra(a_ownerForm))
		{}
		~ContainerObject() = default;

		F4_HEAP_REDEFINE_NEW(ContainerObject);

		// members
		std::int32_t        count;      // 00
		TESBoundObject*     obj;        // 08
		ContainerItemExtra* itemExtra;  // 10
	};
	static_assert(sizeof(ContainerObject) == 0x18);

	class __declspec(novtable) TESContainer :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESContainer };
		static constexpr auto VTABLE{ VTABLE::TESContainer };

		void CopyObjectList(const std::vector<ContainerObject*>& a_copiedData)
		{
			const auto oldData = containerObjects;

			const auto newSize = a_copiedData.size();
			const auto newData = calloc<ContainerObject*>(newSize);
			std::ranges::copy(a_copiedData, newData);

			numContainerObjects = static_cast<std::uint32_t>(newSize);
			containerObjects = newData;

			free(oldData);
		}

		void ForEachContainerObject(std::function<bool(ContainerObject&)> a_fn) const
		{
			for (std::uint32_t i = 0; i < numContainerObjects; ++i) {
				auto entry = containerObjects[i];
				if (entry) {
					if (!a_fn(*entry)) {
						break;
					}
				}
			}
		}

		bool AddObject(TESBoundObject* a_object, std::int32_t a_count, TESForm* a_owner)
		{
			bool added = false;
			for (std::uint32_t i = 0; i < numContainerObjects; ++i) {
				if (const auto entry = containerObjects[i]; entry && entry->obj == a_object) {
					entry->count += a_count;
					added = true;
					break;
				}
			}
			if (!added) {
				std::vector<ContainerObject*> copiedData{ containerObjects, containerObjects + numContainerObjects };
				const auto                    newObj = new ContainerObject(a_object, a_count, a_owner);
				copiedData.push_back(newObj);
				CopyObjectList(copiedData);
				return true;
			}
			return added;
		}

		bool AddObjectsToContainer(std::map<TESBoundObject*, std::int32_t>& a_objects, TESForm* a_owner)
		{
			for (std::uint32_t i = 0; i < numContainerObjects; ++i) {
				if (const auto entry = containerObjects[i]; entry && entry->obj) {
					if (auto it = a_objects.find(entry->obj); it != a_objects.end()) {
						entry->count += it->second;
						a_objects.erase(it);
					}
				}
			}
			if (!a_objects.empty()) {
				std::vector<ContainerObject*> copiedData{ containerObjects, containerObjects + numContainerObjects };
				for (auto& [object, count] : a_objects) {
					const auto newObj = new ContainerObject(object, count, a_owner);
					copiedData.push_back(newObj);
				}
				CopyObjectList(copiedData);
			}
			return true;
		}

		/**
		 * Whether a form can be an entry of a container; a form list is checked through its forms.
		 */
		[[nodiscard]] static bool ContainerCanHoldForm(const TESForm* a_form)
		{
			using func_t = decltype(&TESContainer::ContainerCanHoldForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(713551, 2193008) };  // VR: tested
			return func(a_form);
		}

		/**
		 * Whether forms of a type can be entries of a container; true for a form list as well.
		 */
		[[nodiscard]] static bool ContainerCanHoldType(ENUM_FORM_ID a_type)
		{
			using func_t = decltype(&TESContainer::ContainerCanHoldType);
			static REL::Relocation<func_t> func{ REL::RelocationID(633812, 2193007) };  // VR: tested
			return func(a_type);
		}

		/**
		 * How many of a_object the list has, over all its entries. A leveled list counts as itself, not its content.
		 */
		[[nodiscard]] std::int32_t GetObjectCount(const TESObject* a_object) const
		{
			using func_t = decltype(&TESContainer::GetObjectCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(820166, 2193006) };  // VR: verified
			return func(this, a_object);
		}

		/**
		 * Whether an entry has a_object's form ID.
		 */
		[[nodiscard]] bool HasObject(const TESObject* a_object) const
		{
			using func_t = decltype(&TESContainer::HasObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(833879, 2193003) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * The engine's AddObject: adds a_count to the entry with an equal extra (owner, rank, health), else makes one with
		 * a copy of a_extra, which can be null. The record changes, not the references made from it.
		 */
		ContainerObject* AddObjectWithExtra(TESBoundObject* a_object, std::int32_t a_count, const ContainerItemExtra* a_extra)
		{
			using func_t = decltype(&TESContainer::AddObjectWithExtra);
			static REL::Relocation<func_t> func{ REL::VariantID(557305, 2192999, 0x155600) };  // VR: tested
			return func(this, a_object, a_count, a_extra);
		}

		/**
		 * Takes an entry of the list out and frees it.
		 */
		void RemoveContainerObject(ContainerObject* a_entry)
		{
			using func_t = decltype(&TESContainer::RemoveContainerObject);
			static REL::Relocation<func_t> func{ REL::VariantID(1379368, 2193002, 0x155AA0) };  // VR: tested
			return func(this, a_entry);
		}

		/**
		 * Frees every entry of the list.
		 */
		void FreeObjectList()
		{
			using func_t = decltype(&TESContainer::FreeObjectList);
			static REL::Relocation<func_t> func{ REL::VariantID(1275674, 2192998, 0x1554C0) };  // VR: tested
			return func(this);
		}

		// members
		ContainerObject** containerObjects;     // 08
		std::uint32_t     numContainerObjects;  // 10
	};
	static_assert(sizeof(TESContainer) == 0x18);

	struct BGSLocalizedStringDL
	{
	public:
		/**
		 * Reads the current chunk of a_file (positioned by ReadChunkHeader) into id: the chunk's 4-byte string ID
		 * when the file's strings are in string tables (TESFile::IsDelocalized); id stays as it is otherwise.
		 */
		void LoadChunk(TESFile& a_file)
		{
			using func_t = decltype(&BGSLocalizedStringDL::LoadChunk);
			static REL::Relocation<func_t> func{ REL::RelocationID(126979, 2194237) };  // VR: tested
			return func(this, a_file);
		}

		[[nodiscard]] BGSLocalizedStrings::ScrapStringBuffer GetText(TESFile& a_file) const
		{
			using func_t = decltype(&BGSLocalizedStringDL::GetText);
			static REL::Relocation<func_t> func{ REL::RelocationID(472297, 2194238) };  // VR: checked (R15/relresult-scrap-string)
			return func(this, a_file);
		}

		/**
		 * The text of id in a_file's string tables, in a scrap buffer; empty for id 0. GetText calls it.
		 */
		[[nodiscard]] BGSLocalizedStrings::ScrapStringBuffer ResolveID(TESFile& a_file) const
		{
			using func_t = decltype(&BGSLocalizedStringDL::ResolveID);
			static REL::Relocation<func_t> func{ REL::RelocationID(458400, 2194239) };  // VR: tested
			return func(this, a_file);
		}

		// members
		std::uint32_t id{ 0 };  // 0
	};
	static_assert(sizeof(BGSLocalizedStringDL) == 0x4);

	class __declspec(novtable) TESDescription :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESDescription };
		static constexpr auto VTABLE{ VTABLE::TESDescription };

		// override (BaseFormComponent)
		void InitializeDataComponent() override  // 02
		{
			fileOffset = 0;
			chunkOffset = 0;
		}

		void ClearDataComponent() override { return; }    // 03
		void CopyComponent(BaseFormComponent*) override;  // 06

		void GetDescription(BSStringT<char>& a_outString, const TESForm* a_form = nullptr)
		{
			using func_t = decltype(&TESDescription::GetDescription);
			static REL::Relocation<func_t> func{ REL::RelocationID(523613, 2193019) };  // VR: tested
			return func(this, a_outString, a_form);
		}

		/**
		 * Reads the description's text, unformatted, from the file of a_owner (the form this description is part of)
		 * into a_out; a_out stays empty without an owner or its file.
		 */
		void LoadDescriptionFromFile(BSStringT<char>& a_out, TESForm* a_owner)
		{
			using func_t = decltype(&TESDescription::LoadDescriptionFromFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(150665, 2193022) };  // VR: tested
			return func(this, a_out, a_owner);
		}

		/**
		* Notes where a_file's current chunk is (fileOffset, chunkOffset) so the description's text can be read
		* later; nothing when either pointer is null.
		*/
		static void LoadDescriptionData(TESDescription* a_description, TESFile* a_file)
		{
			using func_t = decltype(&TESDescription::LoadDescriptionData);
			static REL::Relocation<func_t> func{ REL::RelocationID(948516, 2193021) };  // VR: tested
			return func(a_description, a_file);
		}

		/**
		 * The description of a form with its tags replaced. What the two texts are for isn't settled.
		 */
		void GetDescriptionFormatted(BSStringT<char>& a_result, const char* a_unk2, const char* a_unk3, TESForm* a_parent)
		{
			using func_t = decltype(&TESDescription::GetDescriptionFormatted);
			static REL::Relocation<func_t> func{ REL::VariantID(1574024, 2193020, 0x156780) };  // VR: checked
			return func(this, a_result, a_unk2, a_unk3, a_parent);
		}

		// members
		std::uint32_t        fileOffset;       // 08
		std::uint32_t        chunkOffset;      // 0C
		BGSLocalizedStringDL descriptionText;  // 10
	};
	static_assert(sizeof(TESDescription) == 0x18);

	class __declspec(novtable) TESEnchantableForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESEnchantableForm };
		static constexpr auto VTABLE{ VTABLE::TESEnchantableForm };

		virtual MagicSystem::CastingType GetCastingType() const { return *castingType; }  // 07

		[[nodiscard]] std::uint16_t    GetBaseCharge() const noexcept { return amountOfEnchantment; }
		[[nodiscard]] EnchantmentItem* GetBaseEnchanting() const noexcept { return formEnchanting; }
		void                           SetBaseCharge(std::uint16_t a_amount) noexcept { amountOfEnchantment = a_amount; }
		void                           SetBaseEnchanting(EnchantmentItem* a_ench) noexcept { formEnchanting = a_ench; }

		/**
		 * The enchantment of an object: its TESEnchantableForm's formEnchanting, else the one a_extra adds (an instance's
		 * enchantment).
		 */
		[[nodiscard]] static EnchantmentItem* GetFormEnchanting(TESForm* a_form, ExtraDataList* a_extra)
		{
			using func_t = decltype(&TESEnchantableForm::GetFormEnchanting);
			static REL::Relocation<func_t> func{ REL::RelocationID(1184062, 2193031) };  // VR: tested
			return func(a_form, a_extra);
		}

		/**
		 * The enchantment charge of an object: its amountOfEnchantment when not 0, else the one a_extra holds.
		 */
		[[nodiscard]] static std::uint16_t GetFormBaseCharge(TESForm* a_form, ExtraDataList* a_extra)
		{
			using func_t = decltype(&TESEnchantableForm::GetFormBaseCharge);
			static REL::Relocation<func_t> func{ REL::RelocationID(1090692, 2193032) };  // VR: tested
			return func(a_form, a_extra);
		}

		// members
		EnchantmentItem*                                      formEnchanting;       // 08
		REX::EnumSet<MagicSystem::CastingType, std::uint16_t> castingType;          // 10
		std::uint16_t                                         amountOfEnchantment;  // 12
	};
	static_assert(sizeof(TESEnchantableForm) == 0x18);

	class __declspec(novtable) TESFullName :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESFullName };
		static constexpr auto VTABLE{ VTABLE::TESFullName };

		// add
		virtual std::uint32_t GetFullNameLength() const { return fullName.length(); }  // 07
		virtual const char*   GetFullName() const { return fullName.c_str(); }         // 08

		[[nodiscard]] static std::string_view GetFullName(const TESForm& a_form, bool a_strict = false);

		[[nodiscard]] static auto GetSparseFullNameMap()
			-> BSTHashMap<const TESForm*, BGSLocalizedString>&
		{
			static REL::Relocation<BSTHashMap<const TESForm*, BGSLocalizedString>*> sparseFullNameMap{ REL::RelocationID(226372, 2661402), -0x8 };
			return *sparseFullNameMap;
		}

		/**
		 * Empties the sparse full name map (GetSparseFullNameMap); TESDataHandler::ClearData calls it. 1.10.984 and
		 * later only: 1.10.163 and VR have no such step. In game it takes every sparse name away.
		 */
		static void ClearSparseFullNames()
		{
			using func_t = decltype(&TESFullName::ClearSparseFullNames);
			static REL::Relocation<func_t> func{ REL::RelocationID(0, 2193218) };  // VR: broken (VR has none)
			return func();
		}

		static void SetFullName(TESForm& a_form, std::string_view a_fullName);

		/**
		 * Gives a_form a_name in the sparse full name map, the names of forms without a TESFullName; an empty name
		 * takes it out.
		 */
		static void SetSparseFullName(TESForm* a_form, BGSLocalizedString& a_name)
		{
			using func_t = decltype(&TESFullName::SetSparseFullName);
			static REL::Relocation<func_t> func{ REL::RelocationID(1548495, 2193219) };  // VR: tested
			return func(a_form, a_name);
		}

		/**
		 * Whether a_other differs from this name: true when its form isn't a TESFullName or its GetFullName isn't the
		 * same text, false when they are equal. The engine casts a_other's complete object, so another component of
		 * the same form compares equal.
		 */
		[[nodiscard]] bool CompareComponent(BaseFormComponent* a_other) const
		{
			using func_t = decltype(&TESFullName::CompareComponent);
			static REL::Relocation<func_t> func{ REL::RelocationID(712589, 2193214) };  // VR: tested
			return func(this, a_other);
		}

		/**
		* Reads fullName from a_file's current chunk when it is a FULL chunk; nothing otherwise or for a null pointer.
		*/
		static void LoadFullNameChunk(TESFullName* a_name, TESFile* a_file)
		{
			using func_t = decltype(&TESFullName::LoadFullNameChunk);
			static REL::Relocation<func_t> func{ REL::RelocationID(180349, 2193215) };  // VR: tested
			return func(a_name, a_file);
		}

		// members
		BGSLocalizedString fullName;  // 08
	};
	static_assert(sizeof(TESFullName) == 0x10);

	class __declspec(novtable) TESHealthForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESHealthForm };
		static constexpr auto VTABLE{ VTABLE::TESHealthForm };

		// override (BaseFormComponent)
		void InitializeDataComponent() override;          // 02
		void ClearDataComponent() override;               // 03
		void CopyComponent(BaseFormComponent*) override;  // 06

		[[nodiscard]] static std::uint32_t GetFormHealth(const TESForm* a_form, const TBO_InstanceData* a_data)
		{
			using func_t = decltype(&TESHealthForm::GetFormHealth);
			static REL::Relocation<func_t> func{ REL::RelocationID(1515099, 2193227) };
			return func(a_form, a_data);
		}

		// members
		std::uint32_t health;  // 08
	};
	static_assert(sizeof(TESHealthForm) == 0x10);

	class __declspec(novtable) TESModel :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESModel };
		static constexpr auto VTABLE{ VTABLE::TESModel };

		// override (BaseFormComponent)
		void InitializeDataComponent() override;          // 02
		void ClearDataComponent() override;               // 03
		void CopyComponent(BaseFormComponent*) override;  // 06

		// add
		virtual const char*           GetModel() const { return model.c_str(); }          // 07
		virtual void                  SetModel(const char* a_model) { model = a_model; }  // 08
		virtual BGSModelMaterialSwap* GetAsModelMaterialSwap() { return nullptr; }        // 09

		// Address Library ID of LoadModelChildDataChunk, to hook: it runs only while a record loads.
		static constexpr REL::RelocationID LoadModelChildDataChunkID{ 1440069, 2193300 };

		/**
		 * Reads a_model's texture, material and addon arrays from the record a_file is on. Runs only at load: call it
		 * from a hook of a form's Load, never after.
		 */
		static void LoadModelChildDataChunk(TESModel* a_model, TESFile* a_file)
		{
			using func_t = decltype(&TESModel::LoadModelChildDataChunk);
			static REL::Relocation<func_t> func{ REL::RelocationID(1440069, 2193300) };  // VR: tested
			return func(a_model, a_file);
		}

		/**
		 * Reads the current chunk of a_file (one byte) into a_model's flags. Runs only at load, as LoadModelChildDataChunk.
		 */
		static void LoadFlags(TESModel* a_model, TESFile* a_file)
		{
			using func_t = decltype(&TESModel::LoadFlags);
			static REL::Relocation<func_t> func{ REL::VariantID(1201840, 2193296, 0x166C20) };  // VR: tested
			return func(a_model, a_file);
		}

		/**
		 * Parses the model's texture, material and addon chunks of a_file's record into new arrays and their counts:
		 * LoadModelChildDataChunk passes a model's textures, numTextures, numTexturesSRGB, addons, numAddons,
		 * materials and numMaterials. Runs only at load.
		 */
		static void LoadModelChildDataChunkIntoArrays(BSResource::ID*& a_textures, std::int8_t& a_numTextures, std::int8_t& a_numTexturesSRGB,
			std::uint32_t*& a_addons, std::int8_t& a_numAddons, BSResource::ID*& a_materials, std::int8_t& a_numMaterials, TESFile* a_file)
		{
			using func_t = decltype(&TESModel::LoadModelChildDataChunkIntoArrays);
			static REL::Relocation<func_t> func{ REL::RelocationID(908241, 2193302) };  // VR: tested
			return func(a_textures, a_numTextures, a_numTexturesSRGB, a_addons, a_numAddons, a_materials, a_numMaterials, a_file);
		}

		/**
		 * Queues the models of the model's addon nodes, and their textures, under a_parent and at its priority. a_loadLevel is
		 * the load level of the models and textures (BSModelDB::DBTraits::ArgsType's).
		 */
		void QueueAddons(QueuedFile* a_parent, std::uint32_t a_loadLevel)
		{
			using func_t = decltype(&TESModel::QueueAddons);
			static REL::Relocation<func_t> func{ REL::RelocationID(573534, 2193307) };  // VR: tested
			return func(this, a_parent, a_loadLevel);
		}

		/**
		 * The length of a_form's model path: its TESModel's, or a biped object's world model (GetWorldTESModel); 0
		 * without one.
		 */
		[[nodiscard]] static std::uint32_t GetModelLength(TESForm* a_form)
		{
			using func_t = decltype(&TESModel::GetModelLength);
			static REL::Relocation<func_t> func{ REL::VariantID(694547, 2193303, 0x1671B0) };  // VR: tested
			return func(a_form);
		}

		/**
		 * Writes a_form's model path with its extension replaced by "_far.NIF" into a_out (0x104 characters); a_out
		 * stays as it was when a_form has no TESModel.
		 */
		static void GetDistantModelName(char* a_out, TESForm* a_form)
		{
			using func_t = decltype(&TESModel::GetDistantModelName);
			static REL::Relocation<func_t> func{ REL::VariantID(680869, 2193305, 0x1672D0) };  // VR: tested
			return func(a_out, a_form);
		}

		/**
		* Reads one model chunk of a_file into a_model: MODL or PNAM the path (slot 08), MODT the texture data, MODS or
		* MODD one byte into +0x2C; other chunks are left alone, as is a null pointer.
		*/
		static void LoadModelChunk(TESModel* a_model, TESFile* a_file)
		{
			using func_t = decltype(&TESModel::LoadModelChunk);
			static REL::Relocation<func_t> func{ REL::RelocationID(1187988, 2193299) };  // VR: tested
			return func(a_model, a_file);
		}

		/**
		 * The model path of any form: its TESModel's, a biped object's world model (GetWorldTESModel) or an NPC's; ""
		 * without one.
		 */
		[[nodiscard]] static const char* GetFormModel(TESForm* a_form)
		{
			using func_t = decltype(&TESModel::GetFormModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1039522, 2193304) };  // VR: tested
			return func(a_form);
		}

		// members
		BSFixedString   model;            // 08
		BSResource::ID* textures;         // 10
		BSResource::ID* materials;        // 18
		std::uint32_t*  addons;           // 20
		std::int8_t     numTextures;      // 28
		std::int8_t     numTexturesSRGB;  // 29
		std::int8_t     numAddons;        // 2A
		std::int8_t     numMaterials;     // 2B
		std::int8_t     flags;            // 2C
	};
	static_assert(sizeof(TESModel) == 0x30);

	class __declspec(novtable) BGSBehaviorGraphModel :
		public TESModel  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSBehaviorGraphModel };
		static constexpr auto VTABLE{ VTABLE::BGSBehaviorGraphModel };
	};
	static_assert(sizeof(BGSBehaviorGraphModel) == 0x30);

	class __declspec(novtable) BGSModelMaterialSwap :
		public TESModel  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSModelMaterialSwap };
		static constexpr auto VTABLE{ VTABLE::BGSModelMaterialSwap };

		/**
		 * Applies a_swap (or a_component's swap form) to the materials under a_object, with the color remapping index of
		 * a_instance or a_component. a_queuedHandles is a BSTextureDB::QueuedHandles*, which isn't declared here.
		 */
		static void SwapMaterials(NiAVObject* a_object, BGSModelMaterialSwap* a_component, BGSMaterialSwap* a_swap, TBO_InstanceData* a_instance, void* a_queuedHandles)
		{
			using func_t = decltype(&BGSModelMaterialSwap::SwapMaterials);
			static REL::Relocation<func_t> func{ REL::RelocationID(283363, 2189270) };  // VR: tested
			return func(a_object, a_component, a_swap, a_instance, a_queuedHandles);
		}

		/**
		 * Reads the current MODS chunk of a_file into a_component's swapForm. It runs while the game loads its data files: call it from a hook of a form's Load.
		 */
		static void LoadModelMaterialSwapChunk(BGSModelMaterialSwap* a_component, TESFile* a_file)
		{
			using func_t = decltype(&BGSModelMaterialSwap::LoadModelMaterialSwapChunk);
			static REL::Relocation<func_t> func{ LoadModelMaterialSwapChunkID };
			return func(a_component, a_file);
		}

		/**
		 * Reads the current MODC chunk of a_file into a_component's colorRemappingIndex. It runs while the game loads its data files: call it from a hook of a form's Load.
		 */
		static void LoadColorRemappingIndexChunk(BGSModelMaterialSwap* a_component, TESFile* a_file)
		{
			using func_t = decltype(&BGSModelMaterialSwap::LoadColorRemappingIndexChunk);
			static REL::Relocation<func_t> func{ LoadColorRemappingIndexChunkID };
			return func(a_component, a_file);
		}

		/**
		 * Applies a_swap and the color remapping indexes to the materials under a_object (FLT_MAX: no index); nothing
		 * for a null object, or with no swap and no index. a_queuedHandles is a BSTextureDB::QueuedHandles*.
		 */
		static void Apply(NiAVObject* a_object, BGSMaterialSwap* a_swap, float a_componentColorIndex, float a_instanceColorIndex, void* a_queuedHandles)
		{
			using func_t = decltype(&BGSModelMaterialSwap::Apply);
			static REL::Relocation<func_t> func{ REL::RelocationID(708895, 2189271) };  // VR: tested
			return func(a_object, a_swap, a_componentColorIndex, a_instanceColorIndex, a_queuedHandles);
		}

		/**
		 * How many materials the geometry under a_object has, counted by a scene graph visit.
		 */
		[[nodiscard]] static std::uint32_t CountMaterials(NiAVObject* a_object)
		{
			using func_t = decltype(&BGSModelMaterialSwap::CountMaterials);
			static REL::Relocation<func_t> func{ REL::VariantID(1492955, 2189272, 0x53E90) };  // VR: tested
			return func(a_object);
		}

		/**
		 * Whether a_form's world model for a_ref (TESBipedModelForm::GetWorldTESModel), or else its own
		 * BGSModelMaterialSwap, has a material swap form.
		 */
		[[nodiscard]] static bool HasMaterialSwap(TESForm* a_form, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&BGSModelMaterialSwap::HasMaterialSwap);
			static REL::Relocation<func_t> func{ REL::RelocationID(376644, 2189269) };  // VR: tested
			return func(a_form, a_ref);
		}

		static constexpr REL::RelocationID LoadModelMaterialSwapChunkID{ 231508, 2189264 };    // VR: checked
		static constexpr REL::RelocationID LoadColorRemappingIndexChunkID{ 576980, 2189265 };  // VR: checked

		// members
		BGSMaterialSwap* swapForm;             // 30
		float            colorRemappingIndex;  // 38
	};
	static_assert(sizeof(BGSModelMaterialSwap) == 0x40);

	class __declspec(novtable) BGSTextureModel :
		public TESModel  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSTextureModel };
		static constexpr auto VTABLE{ VTABLE::BGSTextureModel };
	};
	static_assert(sizeof(BGSTextureModel) == 0x30);

	class __declspec(novtable) TESModelRDT :
		public TESModel  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESModelRDT };
		static constexpr auto VTABLE{ VTABLE::TESModelRDT };
	};
	static_assert(sizeof(TESModelRDT) == 0x30);

	struct ACTOR_BASE_DATA
	{
	public:
		enum class Flag
		{
			kNone = 0,
			kFemale = 1 << 0,
			kEssential = 1 << 1,
			kIsChargenFacePreset = 1 << 2,
			kRespawn = 1 << 3,
			kAutoCalcStats = 1 << 4,
			kUnique = 1 << 5,
			kDoesntAffectStealthMeter = 1 << 6,
			kPCLevelMult = 1 << 7,
			kUsesTemplate = 1 << 8,
			kProtected = 1 << 11,
			kSummonable = 1 << 14,
			kDoesntBleed = 1 << 16,
			kBleedoutOverride = 1 << 18,
			kOppositeGenderanims = 1 << 19,
			kSimpleActor = 1 << 20,
			kLoopedScript = 1 << 21,  // ?
			kLoopedAudio = 1 << 28,   // ?
			kIsGhost = 1 << 29,
			kInvulnerable = 1 << 31
		};

		enum class TEMPLATE_USE_FLAG
		{
			kNone = 0,
			kTraits = 1 << 0,
			kStats = 1 << 1,
			kFactions = 1 << 2,
			kSpells = 1 << 3,
			kAIData = 1 << 4,
			kAIPackages = 1 << 5,
			kUnused = 1 << 6,
			kBaseData = 1 << 7,
			kInventory = 1 << 8,
			kScript = 1 << 9,
			kAIDefPackList = 1 << 10,
			kAttackData = 1 << 11,
			kKeywords = 1 << 12
		};

		// members
		REX::EnumSet<Flag, std::uint32_t>              actorBaseFlags;    // 00
		std::int16_t                                   xpValueOffset;     // 04
		std::uint16_t                                  level;             // 06
		std::uint16_t                                  calcLevelMin;      // 08
		std::uint16_t                                  calcLevelMax;      // 0A
		std::uint16_t                                  baseDisposition;   // 0C
		REX::EnumSet<TEMPLATE_USE_FLAG, std::uint16_t> templateUseFlags;  // 0E
		std::int16_t                                   bleedoutOverride;  // 10
	};
	static_assert(sizeof(ACTOR_BASE_DATA) == 0x14);

	struct FACTION_RANK
	{
	public:
		// members
		TESFaction* faction;  // 00
		std::int8_t rank;     // 08
	};
	static_assert(sizeof(FACTION_RANK) == 0x10);

	class __declspec(novtable) TESActorBaseData :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESActorBaseData };
		static constexpr auto VTABLE{ VTABLE::TESActorBaseData };

		enum class ALIGNMENT : std::uint32_t
		{
			kGood = 0,
			kNeutral = 1,
			kEvil = 2,
			kVeryGood = 3,
			kVeryEvil = 4,
		};

		// add
		virtual void CopyFromTemplateForms([[maybe_unused]] TESActorBase** a_forceTemplates) { return; }  // 07
		virtual bool GetIsGhost() const;                                                                  // 08
		virtual bool GetInvulnerable() const;                                                             // 09

		[[nodiscard]] constexpr bool AffectsStealthMeter() const noexcept { return actorData.actorBaseFlags.none(ACTOR_BASE_DATA::Flag::kDoesntAffectStealthMeter); }
		[[nodiscard]] constexpr bool Bleeds() const noexcept { return actorData.actorBaseFlags.none(ACTOR_BASE_DATA::Flag::kDoesntBleed); }
		[[nodiscard]] constexpr bool IsEssential() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kEssential); }
		[[nodiscard]] constexpr bool IsFemale() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kFemale); }
		[[nodiscard]] inline bool    IsGhost() const { return GetIsGhost(); }
		[[nodiscard]] constexpr bool IsPreset() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kIsChargenFacePreset); }
		[[nodiscard]] constexpr bool IsProtected() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kProtected); }
		[[nodiscard]] constexpr bool IsSimpleActor() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kSimpleActor); }
		[[nodiscard]] constexpr bool IsSummonable() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kSummonable); }
		[[nodiscard]] constexpr bool IsUnique() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kUnique); }
		[[nodiscard]] inline bool    IsInvulnerable() const { return GetInvulnerable(); }
		[[nodiscard]] constexpr bool HasAutoCalcStats() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kAutoCalcStats); }
		[[nodiscard]] constexpr bool HasBleedoutOverride() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kBleedoutOverride); }
		[[nodiscard]] constexpr bool HasPCLevelMult() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kPCLevelMult); }
		[[nodiscard]] constexpr bool Respawns() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kRespawn); }
		[[nodiscard]] constexpr bool UsesOppositeGenderAnims() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kOppositeGenderanims); }
		[[nodiscard]] constexpr bool UsesTemplate() const noexcept { return actorData.actorBaseFlags.all(ACTOR_BASE_DATA::Flag::kUsesTemplate); }

		// The form an actor base takes this part of its template from: the flag's own (templateForms), else baseTemplateForm.
		// Null when the base doesn't use its template for it. kNone gives the base template.
		[[nodiscard]] TESForm* GetTemplateForm(ACTOR_BASE_DATA::TEMPLATE_USE_FLAG a_flag) const
		{
			using func_t = TESForm* (*)(const TESActorBaseData*, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1394291, 2192879) };  // VR: tested
			return func(this, TemplateIndex(a_flag));
		}

		// Sets the template of one part, null to take it out. Takes one flag, not several and not kNone.
		void SetTemplateForm(TESForm* a_form, ACTOR_BASE_DATA::TEMPLATE_USE_FLAG a_flag)
		{
			using func_t = void (*)(TESActorBaseData*, TESForm*, std::int32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(862440, 2192880) };  // VR: tested
			if (const auto index = TemplateIndex(a_flag); index >= 0) {
				func(this, a_form, index);
			}
		}

		// The place of a flag in templateForms, which is what the engine's functions take. -1 for kNone.
		[[nodiscard]] static constexpr std::int32_t TemplateIndex(ACTOR_BASE_DATA::TEMPLATE_USE_FLAG a_flag) noexcept
		{
			const auto bits = static_cast<std::uint32_t>(a_flag);
			return bits ? std::countr_zero(bits) : -1;
		}

		std::uint16_t GetLevel() const
		{
			using func_t = decltype(&TESActorBaseData::GetLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(151866, 2192891) };
			return func(this);
		}

		/**
		 * Sets or clears flags of actorData.actorBaseFlags (a mask: kFemale is 1). With a_markChanged the form records the
		 * change for the save; a female flag change also tells the face generator.
		 */
		void SetFlagBit(std::uint32_t a_flags, bool a_set, bool a_markChanged)
		{
			using func_t = decltype(&TESActorBaseData::SetFlagBit);
			static REL::Relocation<func_t> func{ REL::RelocationID(777246, 2192890) };  // VR: tested
			return func(this, a_flags, a_set, a_markChanged);
		}

		/**
		 * The base's rank in the faction, -2 when it isn't in it. With a_isPlayer also -2 for a faction the player is
		 * expelled from.
		 */
		[[nodiscard]] std::int8_t GetFactionRank(TESFaction* a_faction, bool a_isPlayer)
		{
			using func_t = decltype(&TESActorBaseData::GetFactionRank);
			static REL::Relocation<func_t> func{ REL::RelocationID(736048, 2192898) };  // VR: verified
			return func(this, a_faction, a_isPlayer);
		}

		void SetFactionRank(TESFaction* a_faction, std::int8_t a_rank)
		{
			using func_t = decltype(&TESActorBaseData::SetFactionRank);
			static REL::Relocation<func_t> func{ REL::RelocationID(1347036, 2192899) };  // VR: tested
			return func(this, a_faction, a_rank);
		}

		/**
		 * Picks a_ref's NPC from this base's leveled templates, once, and sets a_ref up with it: template base, object template
		 * mods, inventory, race and scripts. Nothing without a leveled template or when a_ref has its pick.
		 */
		void CalcTemplateForRef(TESObjectREFR* a_ref, bool a_skipInit)
		{
			using func_t = decltype(&TESActorBaseData::CalcTemplateForRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(382446, 2192884) };  // VR: tested
			return func(this, a_ref, a_skipInit);
		}

		// members
		ACTOR_BASE_DATA        actorData;         // 08
		std::int32_t           changeFlags;       // 1C
		TESLevItem*            deathItem;         // 20
		BGSVoiceType*          voiceType;         // 28
		TESForm*               baseTemplateForm;  // 30
		TESForm**              templateForms;     // 38
		TESGlobal*             legendChance;      // 40
		TESForm*               legendTemplate;    // 48
		BSTArray<FACTION_RANK> factions;          // 50
	};
	static_assert(sizeof(TESActorBaseData) == 0x68);

	struct AIDATA_GAME
	{
	public:
		// members
		std::uint32_t aggression: 2;      // 00:00
		std::uint32_t confidence: 3;      // 00:02
		std::uint32_t energy: 8;          // 00:05
		std::uint32_t morality: 2;        // 00:13
		std::uint32_t unused: 3;          // 00:15
		std::uint32_t assistance: 2;      // 00:18
		std::uint32_t useAggroRadius: 1;  // 00:20
		std::uint16_t aggroRadius[3];     // 04
		std::uint32_t noSlowApproach: 1;  // 0A:00
	};
	static_assert(sizeof(AIDATA_GAME) == 0x10);

	class PackageList
	{
	public:
		/**
		 * Appends a_package at the end of the list; nothing for null.
		 */
		void AddPackage(TESPackage* a_package)
		{
			using func_t = decltype(&PackageList::AddPackage);
			static REL::Relocation<func_t> func{ REL::RelocationID(196336, 2211899) };  // VR: tested
			return func(this, a_package);
		}

		/**
		 * Empties the list, then adds a_source's packages in their order.
		 */
		void Copy(const PackageList* a_source)
		{
			using func_t = decltype(&PackageList::Copy);
			static REL::Relocation<func_t> func{ REL::RelocationID(1322623, 2211905) };  // VR: tested
			return func(this, a_source);
		}

		/**
		 * Moves a_package one place: toward the end with a_down, else toward the front. False when the list doesn't
		 * hold it.
		 */
		bool MovePackage(TESPackage* a_package, bool a_down)
		{
			using func_t = decltype(&PackageList::MovePackage);
			static REL::Relocation<func_t> func{ REL::VariantID(714780, 2211900, 0x713710) };  // VR: tested
			return func(this, a_package, a_down);
		}

		/**
		 * Removes the first entry that is a_package.
		 */
		void RemovePackage(TESPackage* a_package)
		{
			using func_t = decltype(&PackageList::RemovePackage);
			static REL::Relocation<func_t> func{ REL::VariantID(925198, 2211902, 0x713B60) };  // VR: tested
			return func(this, a_package);
		}

		/**
		 * Whether a_package may go in a package list: not null, its type isn't 0x13, its interrupt override type isn't 4
		 * and it has no ownerQuest. When it may not, says why in a_error (the package's editor ID and form ID, then
		 * a_form's GetFormDetailedString when a_form isn't null); a_error is left as it is otherwise.
		 */
		[[nodiscard]] static bool GetIsValidPackage(TESPackage* a_package, BSStringT<char>& a_error, TESForm* a_form)
		{
			using func_t = decltype(&PackageList::GetIsValidPackage);
			static REL::Relocation<func_t> func{ REL::VariantID(351896, 2211906, 0x713F20) };  // VR: tested
			return func(a_package, a_error, a_form);
		}

		struct IPackageVisitor;
		// members
		BSSimpleList<TESPackage*> listPackages;
	};
	static_assert(sizeof(PackageList) == 0x10);

	class __declspec(novtable) TESAIForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESAIForm };
		static constexpr auto VTABLE{ VTABLE::TESAIForm };

		/**
		 * Whether the aggression radius behavior is on (aiData's flags).
		 */
		[[nodiscard]] bool HasAnAggroRadius() const
		{
			using func_t = decltype(&TESAIForm::HasAnAggroRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(1419049, 2192957) };  // VR: tested
			return func(this);
		}

		/**
		 * One of the three aggression radii: 0 warn, 1 warn or attack, 2 attack.
		 */
		[[nodiscard]] std::uint16_t GetAggroRadius(std::uint32_t a_index) const
		{
			using func_t = decltype(&TESAIForm::GetAggroRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(1325792, 2192959) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * Writes aiData to a save as 0x18 bytes (its bit fields one byte each, the three aggro radii as dwords) when
		 * the form buffer's change flags have the AI data bit (8). TESActorBase::SaveGame calls it.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer) const
		{
			using func_t = decltype(&TESAIForm::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(261971, 2192961) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * Reads what SaveGame wrote into aiData (SetAIData, which marks the actor base changed) when the load buffer's
		 * change flags have the AI data bit (8). TESActorBase::LoadGame calls it.
		 */
		void LoadGame(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&TESAIForm::LoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(780477, 2192962) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * The confidence of the AI data (aiData.confidence, 0 to 4: cowardly to foolhardy).
		 */
		[[nodiscard]] std::uint8_t GetConfidence() const
		{
			using func_t = decltype(&TESAIForm::GetConfidence);
			static REL::Relocation<func_t> func{ REL::RelocationID(1274077, 2192951) };  // VR: tested
			return func(this);
		}

		/**
		 * The aggression of the AI data (aiData.aggression, 0 to 3: unaggressive to frenzied).
		 */
		[[nodiscard]] std::uint8_t GetAggression() const
		{
			using func_t = decltype(&TESAIForm::GetAggression);
			static REL::Relocation<func_t> func{ REL::RelocationID(237587, 2192945) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets aiData.aggression (2 bits). a_markChanged marks the TESActorBase this component is part of changed
		 * (AddChange(8)): only for an actor base's TESAIForm, which the engine finds at this - 0xF8.
		 */
		void SetAggression(std::uint8_t a_aggression, bool a_markChanged)
		{
			using func_t = decltype(&TESAIForm::SetAggression);
			static REL::Relocation<func_t> func{ REL::RelocationID(676585, 2192946) };  // VR: tested
			return func(this, a_aggression, a_markChanged);
		}

		/**
		 * The assistance of the AI data (aiData.assistance, 0 to 2: helps nobody, allies, friends and allies).
		 */
		[[nodiscard]] std::uint8_t GetAssistance() const
		{
			using func_t = decltype(&TESAIForm::GetAssistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(410077, 2192947) };  // VR: tested
			return func(this);
		}

		/**
		 * The value of the game setting a confidence level (0 to 4) stands for; 0 for a higher level.
		 */
		[[nodiscard]] static float GetConfidenceLevel(std::uint8_t a_confidence)
		{
			using func_t = decltype(&TESAIForm::GetConfidenceLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(316987, 2192949) };  // VR: tested
			return func(a_confidence);
		}

		/**
		 * Sets aiData.confidence (3 bits); a_markChanged as SetAggression's.
		 */
		void SetConfidence(std::uint8_t a_confidence, bool a_markChanged)
		{
			using func_t = decltype(&TESAIForm::SetConfidence);
			static REL::Relocation<func_t> func{ REL::RelocationID(130489, 2192952) };  // VR: tested
			return func(this, a_confidence, a_markChanged);
		}

		/**
		 * The energy of the AI data (aiData.energy).
		 */
		[[nodiscard]] std::uint8_t GetEnergy() const
		{
			using func_t = decltype(&TESAIForm::GetEnergy);
			static REL::Relocation<func_t> func{ REL::RelocationID(303150, 2192953) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets aiData.energy (8 bits); a_markChanged as SetAggression's.
		 */
		void SetEnergy(std::uint8_t a_energy, bool a_markChanged)
		{
			using func_t = decltype(&TESAIForm::SetEnergy);
			static REL::Relocation<func_t> func{ REL::RelocationID(742280, 2192954) };  // VR: tested
			return func(this, a_energy, a_markChanged);
		}

		/**
		 * aiData.noSlowApproach: whether the actor skips the slow approach inside its aggression radius.
		 */
		[[nodiscard]] bool GetNoSlowApproachAggroRadius() const
		{
			using func_t = decltype(&TESAIForm::GetNoSlowApproachAggroRadius);
			static REL::Relocation<func_t> func{ REL::RelocationID(9208, 2192958) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes aiPackList a copy of a_source's: the list is cleared, then a_source's packages are appended in order.
		 */
		void CopyAIPackageList(const TESAIForm* a_source)
		{
			using func_t = decltype(&TESAIForm::CopyAIPackageList);
			static REL::Relocation<func_t> func{ REL::RelocationID(942198, 2192944) };  // VR: tested
			return func(this, a_source);
		}

		/**
		 * Appends a_package to aiPackList; nothing for null.
		 */
		void AddPackage(TESPackage* a_package)
		{
			using func_t = decltype(&TESAIForm::AddPackage);
			static REL::Relocation<func_t> func{ REL::VariantID(794229, 2192960, 0x153B70) };  // VR: tested
			return func(this, a_package);
		}

		/**
		 * The AI attributes as a plugin's record has them.
		 */
		struct AIDATA
		{
		public:
			// members
			std::uint8_t  aggression;           // 00
			std::uint8_t  confidence;           // 01
			std::uint8_t  energy;               // 02
			std::uint8_t  responsibility;       // 03
			std::uint8_t  unk04;                // 04
			std::uint8_t  mood;                 // 05
			std::uint8_t  aggroRadiusBehavior;  // 06
			std::uint8_t  unk07;                // 07
			std::uint32_t aggroRadii[3];        // 08 - warn, warn and attack, attack
			bool          noSlowApproach;       // 14
		};
		static_assert(sizeof(AIDATA) == 0x18);

		/**
		 * Takes over the AI attributes of a plugin's record, and marks the form as changed. Nothing happens for null.
		 */
		void SetAIData(AIDATA* a_data)
		{
			using func_t = decltype(&TESAIForm::SetAIData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1087475, 2192956) };  // VR: checked
			return func(this, a_data);
		}

		// members
		AIDATA_GAME aiData;      // 08
		PackageList aiPackList;  // 18
	};
	static_assert(sizeof(TESAIForm) == 0x28);

	class __declspec(novtable) TESBipedModelForm :
		public BaseFormComponent  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::TESBipedModelForm };
		static constexpr auto VTABLE{ VTABLE::TESBipedModelForm };

		/**
		 * The world model for a_sex: worldModel[0] male, worldModel[1] female; the female one falls back to the male one
		 * when its model path is empty.
		 */
		[[nodiscard]] TESModel* GetWorldTESModel(SEX a_sex)
		{
			using func_t = decltype(&TESBipedModelForm::GetWorldTESModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(204095, 2192980) };  // VR: tested
			return func(this, a_sex);
		}

		/**
		 * An armor's TESBipedModelForm; null for null or any other form type.
		 */
		[[nodiscard]] static TESBipedModelForm* GetFormAsBipedModel(TESForm* a_form)
		{
			using func_t = decltype(&TESBipedModelForm::GetFormAsBipedModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(684298, 2192975) };  // VR: tested
			return func(a_form);
		}

		/**
		 * a_form's inventory icon for the sex of a_ref's actor base (the male one without a ref, or when the female one
		 * is empty); null when a_form isn't a TESBipedModelForm.
		 */
		[[nodiscard]] static const char* GetIcon(TESForm* a_form, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESBipedModelForm::GetIcon);
			static REL::Relocation<func_t> func{ REL::VariantID(1561721, 2192976, 0x154490) };  // VR: tested
			return func(a_form, a_ref);
		}

		/**
		 * a_form's message icon, chosen by sex as GetIcon does; null when a_form isn't a TESBipedModelForm.
		 */
		[[nodiscard]] static const char* GetMessageIcon(TESForm* a_form, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESBipedModelForm::GetMessageIcon);
			static REL::Relocation<func_t> func{ REL::VariantID(936160, 2192977, 0x154560) };  // VR: tested
			return func(a_form, a_ref);
		}

		/**
		 * a_form's world model path (worldModel's GetModel), chosen by sex as GetIcon does; null when a_form isn't a
		 * TESBipedModelForm.
		 */
		[[nodiscard]] static const char* GetWorldModel(TESForm* a_form, TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESBipedModelForm::GetWorldModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(749981, 2192978) };  // VR: tested
			return func(a_form, a_ref);
		}

		/**
		 * a_out = a_maleName with its first "\M\" folder turned into "\F\"; empty when the name
		 * is null, empty or has no such folder.
		 */
		static void CalcFemaleFilename(const char* a_maleName, BSStringT<char>& a_out)
		{
			using func_t = decltype(&TESBipedModelForm::CalcFemaleFilename);
			static REL::Relocation<func_t> func{ REL::VariantID(1240610, 2192984, 0x154940) };  // VR: tested
			return func(a_maleName, a_out);
		}

		// members
		BGSModelMaterialSwap worldModel[2];       // 008
		TESIcon              inventoryIcon[2];    // 088
		BGSMessageIcon       messageIcon[2];      // 0A8
		TESModelRDT          constraintTemplate;  // 0D8
	};
	static_assert(sizeof(TESBipedModelForm) == 0x108);

	class __declspec(novtable) TESImageSpaceModifiableForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESImageSpaceModifiableForm };
		static constexpr auto VTABLE{ VTABLE::TESImageSpaceModifiableForm };

		// members
		TESImageSpaceModifier* formImageSpaceModifying;  // 08
	};
	static_assert(sizeof(TESImageSpaceModifiableForm) == 0x10);

	struct INSTANCE_FILTER
	{
	public:
		// members
		std::uint32_t                                      levelOverride;     // 00
		std::uint8_t                                       tierStartLevel;    // 04
		std::uint8_t                                       altLevelsPerTier;  // 05
		bool                                               epic;              // 06
		BSScrapArray<BSTTuple<BGSKeyword*, std::uint32_t>> keywordChances;    // 08
	};
	static_assert(sizeof(INSTANCE_FILTER) == 0x28);

	struct CALCED_OBJECT
	{
	public:
		// members
		TESBoundObject*    object;          // 00
		const char*        overrideName;    // 08
		std::int32_t       count;           // 10
		ContainerItemExtra itemExtra;       // 18
		INSTANCE_FILTER    instanceFilter;  // 30
	};
	static_assert(sizeof(CALCED_OBJECT) == 0x58);

	struct LEVELED_OBJECT
	{
	public:
		// members
		TESForm*            form;        // 00
		ContainerItemExtra* itemExtra;   // 08
		std::uint16_t       count;       // 10
		std::uint16_t       level;       // 12
		std::uint8_t        chanceNone;  // 14
	};
	static_assert(sizeof(LEVELED_OBJECT) == 0x18);

	class __declspec(novtable) TESLeveledList :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESLeveledList };
		static constexpr auto VTABLE{ VTABLE::TESLeveledList };

		enum class LeveledListAllBelowForce
		{
			kNever = -1,
			kDefault = 0,
			kAlways = 1,
			kShiftUp = 2,
		};

		// The bits of llFlags.
		enum class Flag : std::uint8_t
		{
			kCalculateFromAllLevels = 1 << 0,
			kCalculateForEachItemInCount = 1 << 1,
			kUseAll = 1 << 2
		};

		// add
		virtual std::uint8_t GetChanceNone();                                          // 07
		virtual bool         GetMultCalc();                                            // 08
		virtual std::int32_t GetMaxLevelDifference() { return 0; }                     // 09
		virtual const char*  GetOverrideName() { return nullptr; }                     // 0A
		virtual bool         GetCanContainFormsOfType(ENUM_FORM_ID a_type) const = 0;  // 0B

		LEVELED_OBJECT* AddLeveledObject(std::uint16_t a_level, std::uint16_t a_count, std::uint8_t a_chanceNone, TESForm* a_item, ContainerItemExtra* a_itemExtra)
		{
			using func_t = decltype(&TESLeveledList::AddLeveledObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1163308, 2193258) };
			return func(this, a_level, a_count, a_chanceNone, a_item, a_itemExtra);
		}

		// Adds an entry as Papyrus LeveledItem.AddForm does, which the save keeps. a_owner is the list's own form.
		// RemoveAllScriptAddedLeveledObjects takes such entries away again.
		void AddScriptAddedLeveledObject(TESForm* a_owner, std::uint16_t a_level, std::uint16_t a_count, TESForm* a_item)
		{
			using func_t = decltype(&TESLeveledList::AddScriptAddedLeveledObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(860553, 2193269) };  // VR: tested
			return func(this, a_owner, a_level, a_count, a_item);
		}

		void CalculateCurrentFormList(
			std::uint16_t                a_level,
			std::uint16_t                a_count,
			BSScrapArray<CALCED_OBJECT>& a_outCont,
			LeveledListAllBelowForce     a_allBelowForce = LeveledListAllBelowForce::kDefault,
			bool                         a_clampToPlayer = false,
			INSTANCE_FILTER*             a_instanceFilter = nullptr,
			const char*                  a_overrideName = nullptr)
		{
			using func_t = decltype(&TESLeveledList::CalculateCurrentFormList);
			static REL::Relocation<func_t> func{ REL::RelocationID(603811, 2193259) };
			return func(this, a_level, a_count, a_outCont, a_allBelowForce, a_clampToPlayer, a_instanceFilter, a_overrideName);
		}

		void CalculateCurrentFormListForRef(TESObjectREFR* a_ref, BSScrapArray<CALCED_OBJECT>& a_outCont, bool a_legendary)
		{
			using func_t = decltype(&TESLeveledList::CalculateCurrentFormListForRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(507405, 2193260) };
			return func(this, a_ref, a_outCont, a_legendary);
		}

		bool GetUseAll()
		{
			using func_t = decltype(&TESLeveledList::GetUseAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(233875, 2193253) };
			return func(this);
		}

		void RemoveAllScriptAddedLeveledObjects()
		{
			using func_t = decltype(&TESLeveledList::RemoveAllScriptAddedLeveledObjects);
			static REL::Relocation<func_t> func{ REL::RelocationID(1500052, 2193268) };  // VR: checked
			return func(this);
		}

		/**
		 * Deletes the list's own entries and those scripts added, and sets both counts to 0.
		 */
		void FreeLeveledList()
		{
			using func_t = decltype(&TESLeveledList::FreeLeveledList);
			static REL::Relocation<func_t> func{ REL::RelocationID(645214, 2193257) };  // VR: tested
			return func(this);
		}

		/**
		 * The global a leveled list takes its rarity's chance from (the Epic Loot Chance of the editor), null for none.
		 */
		[[nodiscard]] TESGlobal* GetSpecialGlobal()
		{
			using func_t = decltype(&TESLeveledList::GetSpecialGlobal);
			static REL::Relocation<func_t> func{ REL::RelocationID(1550105, 2193254) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds an object a leveled list has picked to the result, or raises the count of the same one. For a weapon that
		 * is new in the result it gives the weapon's list of ammo for NPCs (npcAddAmmoList), else null.
		 */
		[[nodiscard]] static TESLeveledList* AddCalcedObject(BSScrapArray<CALCED_OBJECT>& a_objects, TESBoundObject* a_object, std::int32_t a_count, ContainerItemExtra* a_extra, INSTANCE_FILTER* a_filter, const char* a_name)
		{
			using func_t = decltype(&TESLeveledList::AddCalcedObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1077611, 2193263) };  // VR: tested
			return func(a_objects, a_object, a_count, a_extra, a_filter, a_name);
		}

		// members
		TESGlobal*                                                      chanceGlobal;      // 08
		BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* keywordChances;    // 10
		LEVELED_OBJECT*                                                 leveledLists;      // 18
		LEVELED_OBJECT**                                                scriptAddedLists;  // 20
		std::uint8_t                                                    scriptListCount;   // 28 - of scriptAddedLists, which points into leveledLists
		std::uint8_t                                                    baseListCount;     // 29 - the entries of leveledLists, the scripts' among them
		std::uint8_t                                                    chanceNone;        // 2A
		std::int8_t                                                     llFlags;           // 2B - Flag
		std::int8_t                                                     maxUseAllCount;    // 2C
	};
	static_assert(sizeof(TESLeveledList) == 0x30);

	class __declspec(novtable) TESModelTri :
		public TESModel  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESModelTri };
		static constexpr auto VTABLE{ VTABLE::TESModelTri };
	};
	static_assert(sizeof(TESModelTri) == 0x30);

	class __declspec(novtable) TESProduceForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESProduceForm };
		static constexpr auto VTABLE{ VTABLE::TESProduceForm };

		/**
		 * Harvests a plant for a_activator: the produce goes to it, with the sound, and the plant is left harvested. False when
		 * there is nothing to take.
		 */
		[[nodiscard]] bool HandleActivate(TESObjectREFR* a_plant, TESObjectREFR* a_activator)
		{
			using func_t = decltype(&TESProduceForm::HandleActivate);
			static REL::Relocation<func_t> func{ REL::RelocationID(1148213, 2193330) };  // VR: tested
			return func(this, a_plant, a_activator);
		}

		/**
		 * Marks a plant harvested or grown again, changes its 3D to match and sends TESHarvestEvent::ItemHarvested, for either.
		 * False for a reference that isn't a plant.
		 */
		static bool SetHarvested(TESObjectREFR* a_plant, bool a_harvested)
		{
			using func_t = decltype(&TESProduceForm::SetHarvested);
			static REL::Relocation<func_t> func{ REL::RelocationID(1177, 2193332) };  // VR: tested
			return func(a_plant, a_harvested);
		}

		/**
		 * Shows the harvested or the full version of a plant's 3D, by its state; with a_queue the task queue does it later.
		 */
		static void UpdateProduce3D(TESObjectREFR& a_plant, NiAVObject* a_3D, bool a_queue)
		{
			using func_t = decltype(&TESProduceForm::UpdateProduce3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(1252415, 2193331) };  // VR: tested
			return func(a_plant, a_3D, a_queue);
		}

		// members
		BGSSoundDescriptorForm* harvestSound;      // 08
		TESBoundObject*         produceItem;       // 10
		std::int8_t             produceChance[4];  // 18
	};
	static_assert(sizeof(TESProduceForm) == 0x20);

	class __declspec(novtable) TESRaceForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRaceForm };
		static constexpr auto VTABLE{ VTABLE::TESRaceForm };

		// add
		virtual bool SwitchRace(TESRace* a_race)  // 07
		{
			formRace = a_race;
			return true;
		}

		[[nodiscard]] TESRace* GetFormRace() const noexcept { return formRace; }
		void                   SetFormRace(TESRace* a_race) noexcept { formRace = a_race; }

		// members
		TESRace* formRace;  // 08
	};
	static_assert(sizeof(TESRaceForm) == 0x10);

	enum class FIGHT_REACTION
	{
		kNeutral = 0,
		kEnemy = 1,
		kAlly = 2,
		kFriend = 3
	};

	struct GROUP_REACTION
	{
	public:
		F4_HEAP_REDEFINE_NEW(GROUP_REACTION);

		// members
		TESForm*       form;           // 00
		std::int32_t   reaction;       // 08
		FIGHT_REACTION fightReaction;  // 0C
	};
	static_assert(sizeof(GROUP_REACTION) == 0x10);

	class __declspec(novtable) TESReactionForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESReactionForm };
		static constexpr auto VTABLE{ VTABLE::TESReactionForm };

		// The fight reaction toward a form (a faction or a race), kNeutral where the list has none, as the engine's
		// TESReactionForm::GetFactionCombatRelation reads it; Papyrus Faction.GetFactionReaction reports kFriend as
		// kNeutral, this does not.
		[[nodiscard]] FIGHT_REACTION GetFightReaction(const TESForm* a_form) const noexcept
		{
			if (a_form) {
				for (const auto* entry : reactionList) {
					if (entry && entry->form == a_form) {
						return entry->fightReaction;
					}
				}
			}
			return FIGHT_REACTION::kNeutral;
		}

		/**
		 * Sets the reaction toward a faction or race: in its entry, or in a new one unless it is kNeutral.
		 * ProcessLists::ClearCachedFactionFightReactions makes the actors see it.
		 */
		void SetFightReaction(TESForm* a_form, FIGHT_REACTION a_reaction)
		{
			using func_t = decltype(&TESReactionForm::SetFightReaction);
			static REL::Relocation<func_t> func{ REL::RelocationID(339716, 2193378) };  // VR: tested
			return func(this, a_form, a_reaction);
		}

		// members
		BSSimpleList<GROUP_REACTION*> reactionList;   // 08
		std::int8_t                   groupFormType;  // 18
	};
	static_assert(sizeof(TESReactionForm) == 0x20);

	struct __declspec(novtable) TESRegionList :
		public BSSimpleList<TESRegion*>
	{
	public:
		static constexpr auto RTTI{ RTTI::TESRegionList };
		static constexpr auto VTABLE{ VTABLE::TESRegionList };

		virtual ~TESRegionList();  // 00

		/**
		 * The data of a kind the regions at a place give, by their priority. What it returns depends on the kind.
		 */
		[[nodiscard]] void* GetDerivedData(REGION_DATA_ID a_id, NiPoint3& a_position, TESWorldSpace* a_world)
		{
			using func_t = decltype(&TESRegionList::GetDerivedData);
			static REL::Relocation<func_t> func{ REL::RelocationID(931141, 2196341) };  // VR: checked
			return func(this, a_id, a_position, a_world);
		}

		// members
		bool          ownsRegionMemory;  // 18
		std::uint8_t  pad19;             // 19
		std::uint16_t pad1A;             // 1A
		std::uint32_t pad1C;             // 1C
	};
	static_assert(sizeof(TESRegionList) == 0x20);

	class __declspec(novtable) TESSpellList :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESSpellList };
		static constexpr auto VTABLE{ VTABLE::TESSpellList };

		struct SpellData
		{
		public:
			SpellData() :
				spells(nullptr),
				levSpells(nullptr),
				shouts(nullptr),
				numSpells(0),
				numLevSpells(0),
				numShouts(0)
			{}
			~SpellData() = default;

			F4_HEAP_REDEFINE_NEW(SpellData);

			void CopySpellList(const std::vector<TESLevSpell*>& a_copiedData)
			{
				const auto oldData = levSpells;

				const auto newSize = a_copiedData.size();
				const auto newData = calloc<TESLevSpell*>(newSize);
				std::ranges::copy(a_copiedData, newData);

				numLevSpells = static_cast<std::uint32_t>(newSize);
				levSpells = newData;

				free(oldData);
			}

			void CopySpellList(const std::vector<SpellItem*>& a_copiedData)
			{
				const auto oldData = spells;

				const auto newSize = a_copiedData.size();
				const auto newData = calloc<SpellItem*>(newSize);
				std::ranges::copy(a_copiedData, newData);

				numSpells = static_cast<std::uint32_t>(newSize);
				spells = newData;

				free(oldData);
			}

			bool AddLevSpells(const std::vector<TESLevSpell*>& a_levSpells)
			{
				std::vector<TESLevSpell*> copiedData{ levSpells, levSpells + numLevSpells };
				std::ranges::remove_copy_if(a_levSpells, std::back_inserter(copiedData), [&](auto& spell) {
					return std::ranges::find(copiedData, spell) != copiedData.end();
				});
				CopySpellList(copiedData);
				return true;
			}

			bool AddSpells(const std::vector<SpellItem*>& a_spells)
			{
				std::vector<SpellItem*> copiedData{ spells, spells + numSpells };
				std::ranges::remove_copy_if(a_spells, std::back_inserter(copiedData), [&](auto& spell) {
					return std::ranges::find(copiedData, spell) != copiedData.end();
				});
				CopySpellList(copiedData);
				return true;
			}

			std::optional<std::uint32_t> GetIndex(const SpellItem* a_spell) const
			{
				if (spells) {
					for (std::uint32_t i = 0; i < numSpells; i++) {
						if (spells[i] == a_spell) {
							return i;
						}
					}
				}
				return std::nullopt;
			}

			std::optional<std::uint32_t> GetIndex(const TESLevSpell* a_levSpell) const
			{
				if (levSpells) {
					for (std::uint32_t i = 0; i < numLevSpells; i++) {
						if (levSpells[i] == a_levSpell) {
							return i;
						}
					}
				}
				return std::nullopt;
			}

			bool RemoveLevSpells(const std::vector<TESLevSpell*>& a_levSpells)
			{
				std::vector<TESLevSpell*> copiedData{ levSpells, levSpells + numLevSpells };
				if (std::erase_if(copiedData, [&](auto& spell) { return std::ranges::find(a_levSpells, spell) != a_levSpells.end(); }) > 0) {
					CopySpellList(copiedData);
					return true;
				}
				return false;
			}

			bool RemoveSpells(const std::vector<SpellItem*>& a_spells)
			{
				std::vector<SpellItem*> copiedData{ spells, spells + numSpells };
				if (std::erase_if(copiedData, [&](auto& spell) { return std::ranges::find(a_spells, spell) != a_spells.end(); }) > 0) {
					CopySpellList(copiedData);
					return true;
				}
				return false;
			}

			// members
			SpellItem**   spells;        // 00
			TESLevSpell** levSpells;     // 08
			TESShout**    shouts;        // 10
			std::uint32_t numSpells;     // 18
			std::uint32_t numLevSpells;  // 1C
			std::uint32_t numShouts;     // 20
		};
		static_assert(sizeof(SpellData) == 0x28);

		bool AddSpell(TESForm* a_spell)
		{
			using func_t = decltype(&TESSpellList::AddSpell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1312083, 2193395) };
			return func(this, a_spell);
		}

		/**
		 * Takes a_spell out of the list; with a_keepOrder the rest move down, without it the last one takes its place.
		 */
		void RemoveSpell(SpellItem* a_spell, bool a_keepOrder)
		{
			using func_t = void (*)(TESSpellList*, SpellItem*, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(420758, 2193396) };  // VR: tested
			return func(this, a_spell, a_keepOrder);
		}

		/**
		 * The same for a_form as what it is: a spell, a leveled spell or a shout. Nothing for another form.
		 */
		void RemoveSpell(TESForm* a_form, bool a_keepOrder)
		{
			using func_t = void (*)(TESSpellList*, TESForm*, bool);
			static REL::Relocation<func_t> func{ REL::VariantID(220751, 2193399, 0x16E780) };  // VR: tested
			return func(this, a_form, a_keepOrder);
		}

		// members
		SpellData* spellData;  // 08
	};
	static_assert(sizeof(TESSpellList) == 0x10);

	class __declspec(novtable) TESTexture1024 :
		public TESTexture  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::TESTexture1024 };
		static constexpr auto VTABLE{ VTABLE::TESTexture1024 };

		// override (TESTexture)
		std::uint32_t GetMaxAllowedSize() override { return 1024; }  // 07
	};
	static_assert(sizeof(TESTexture1024) == 0x10);

	class __declspec(novtable) TESValueForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESValueForm };
		static constexpr auto VTABLE{ VTABLE::TESValueForm };

		[[nodiscard]] static std::uint32_t GetFormValue(const TESForm* a_form, const TBO_InstanceData* a_data)
		{
			using func_t = std::int32_t (*)(const TESForm*, const TBO_InstanceData*);
			static REL::Relocation<func_t> func{ REL::RelocationID(885783, 2193435) };
			return func(a_form, a_data);
		}

		[[nodiscard]] std::int32_t GetFormValue() const noexcept { return value; }
		static void                SetFormValue(TESForm& a_form, std::int32_t a_value);

		// members
		std::int32_t value;  // 08
	};
	static_assert(sizeof(TESValueForm) == 0x10);

	class __declspec(novtable) TESWeightForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWeightForm };
		static constexpr auto VTABLE{ VTABLE::TESWeightForm };

		[[nodiscard]] static float GetFormWeight(const TESForm* a_form, const TBO_InstanceData* a_data)
		{
			using func_t = float (*)(const TESForm*, const TBO_InstanceData*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1321341, 2193446) };
			return func(a_form, a_data);
		}

		[[nodiscard]] float GetFormWeight() const noexcept { return weight; }
		void                SetFormWeight(float a_weight) noexcept { weight = a_weight; }

		// members
		float weight;  // 08
	};
	static_assert(sizeof(TESWeightForm) == 0x10);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) BSISoundDescriptor::BSIPlaybackCharacteristics
	{
	public:
		static constexpr auto RTTI{ RTTI::BSISoundDescriptor__BSIPlaybackCharacteristics };
		static constexpr auto VTABLE{ VTABLE::BSISoundDescriptor__BSIPlaybackCharacteristics };

		// add
		virtual ~BSIPlaybackCharacteristics();  // 00
		virtual void Unk_01();                  // 01
		virtual void Unk_02();                  // 02
		virtual void Unk_03();                  // 03
		virtual void Unk_04();                  // 04
		virtual void Unk_05();                  // 05
	};
	static_assert(sizeof(BSISoundDescriptor::BSIPlaybackCharacteristics) == 0x8);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) BSISoundOutputModel::BSIAttenuationCharacteristics
	{
	public:
		static constexpr auto RTTI{ RTTI::BSISoundOutputModel__BSIAttenuationCharacteristics };
		static constexpr auto VTABLE{ VTABLE::BSISoundOutputModel__BSIAttenuationCharacteristics };

		// add
		virtual ~BSIAttenuationCharacteristics();            // 00
		virtual void  Unk_01();                              // 01
		virtual void  GetAttenCurve();                       // 02 - PDB: BGSSoundOutput::DynamicAttenuationCharacteristics::GetAttenCurve(BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint,BSTObjectArenaScrapAlloc,32>&)
		virtual float GetVolumeFromDistance(float a_value);  // 03
	};
	static_assert(sizeof(BSISoundOutputModel::BSIAttenuationCharacteristics) == 0x8);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) PackageList::IPackageVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::PackageList__IPackageVisitor };
		static constexpr auto VTABLE{ VTABLE::PackageList__IPackageVisitor };

		// add
		virtual void Unk_00();  // 00
	};
	static_assert(sizeof(PackageList::IPackageVisitor) == 0x8);

	/**
	 * A BSIMusicTrack of the engine's.
	 */
	class __declspec(novtable) BGSMusicTrack :
		public BSIMusicTrack  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMusicTrack };
		static constexpr auto VTABLE{ VTABLE::BGSMusicTrack };

		// add
		virtual void InitItem();  // 0B - PDB: BGSMusicTrack::InitItem(TESForm*)
		virtual void Load();      // 0C - PDB: BGSMusicPaletteTrack::Load(TESFile*)

		// members
		TESCondition* conditions;  // 10 - when the track may play
	};
	static_assert(sizeof(BGSMusicTrack) == 0x18);

	/**
	 * A BGSMusicTrack of the engine's.
	 */
	class __declspec(novtable) BGSMusicPaletteTrack :
		public BGSMusicTrack  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMusicPaletteTrack };
		static constexpr auto VTABLE{ VTABLE::BGSMusicPaletteTrack };

		// members
		std::uint8_t  tracks[3][0x18];  // 18 - three BSTArrays of BGSMusicTracks: one of each plays at a time
		std::int32_t  trackIndices[3];  // 60 - the one of each array that plays, -1 for none
		float         trackDuration;    // 6C - in seconds
		float         fadeOut;          // 70 - in seconds
		std::uint64_t startTime;        // 78 - from GetTickCount64
		std::uint64_t unk80;            // 80
	};
	static_assert(sizeof(BGSMusicPaletteTrack) == 0x88);

	/**
	 * A BGSMusicTrack of the engine's.
	 */
	class __declspec(novtable) BGSMusicSilenceTrack :
		public BGSMusicTrack  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMusicSilenceTrack };
		static constexpr auto VTABLE{ VTABLE::BGSMusicSilenceTrack };

		// members
		float         duration;   // 18
		std::uint64_t startTime;  // 20
		std::uint64_t pauseTime;  // 28
	};
	static_assert(sizeof(BGSMusicSilenceTrack) == 0x30);

	/**
	 * A BaseFormComponent of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) TESAttackDamageForm :
		public BaseFormComponent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESAttackDamageForm };
		static constexpr auto VTABLE{ VTABLE::TESAttackDamageForm };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(TESAttackDamageForm) == 0x10);

	/**
	 * A BGSMusicTrack of the engine's.
	 */
	class __declspec(novtable) BGSMusicSingleTrack :
		public BGSMusicTrack  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMusicSingleTrack };
		static constexpr auto VTABLE{ VTABLE::BGSMusicSingleTrack };

		// members
		BSResource::ID trackID;               // 18
		BSResource::ID finaleID;              // 24 - what ends it
		std::uint8_t   cuePoints[0x18];       // 30 - a BSTArray of floats
		std::uint32_t  nextCuePoint;          // 48 - an index into cuePoints
		std::uint32_t  loopsLeft;             // 4C - of loopData
		std::uint32_t  lastPlaybackPosition;  // 50 - in milliseconds
		std::uint32_t  unk54;                 // 54
		void*          loopData;              // 58
		BSSoundHandle  soundHandle;           // 60
		BSSoundHandle  finaleHandle;          // 68
	};
	static_assert(sizeof(BGSMusicSingleTrack) == 0x70);

	/**
	 * A BSISoundDescriptor of the engine's.
	 */
	class __declspec(novtable) BGSSoundDescriptor :
		public BSISoundDescriptor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSoundDescriptor };
		static constexpr auto VTABLE{ VTABLE::BGSSoundDescriptor };

		// override (BSISoundDescriptor)
		~BGSSoundDescriptor() override;  // 00

		// add
		virtual void          InitItem(TESForm* a_form);                               // 05 - InitItem
		virtual void          Load(TESFile* a_file);                                   // 06
		virtual std::uint32_t DoGetType() = 0;                                         // 07
		virtual float         DoGetMaxAudibleDistance() = 0;                           // 08
		virtual bool          DoGetIsLoop() const = 0;                                 // 09
		virtual bool          DoHasChildForm(TESForm* a_form, std::uint32_t a_value);  // 0A

		// members
		BGSSoundCategory* category;     // 08
		std::uint32_t     alternateID;  // 10 - DoResolve puts it in the resolution
	};
	static_assert(sizeof(BGSSoundDescriptor) == 0x18);

	/**
	 * A BGSSoundDescriptor of the engine's.
	 */
	class __declspec(novtable) BGSAutoWeaponSoundDef :
		public BGSSoundDescriptor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAutoWeaponSoundDef };
		static constexpr auto VTABLE{ VTABLE::BGSAutoWeaponSoundDef };

		// members
		BGSSoundDescriptorForm* baseDescriptor;  // 18
		std::uint8_t            rateData[0x18];  // 20 - a BSTArray: a sound file for each rate of fire, 0x10 each
	};
	static_assert(sizeof(BGSAutoWeaponSoundDef) == 0x38);

	/**
	 * A BGSSoundDescriptor of the engine's.
	 */
	class __declspec(novtable) BGSCompoundSoundDef :
		public BGSSoundDescriptor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSCompoundSoundDef };
		static constexpr auto VTABLE{ VTABLE::BGSCompoundSoundDef };

		// members
		std::uint8_t descriptors[0x30];  // 18 - a BSTSet of the descriptors that play together
	};
	static_assert(sizeof(BGSCompoundSoundDef) == 0x48);

	/**
	 * A BGSSoundDescriptor of the engine's.
	 */
	class __declspec(novtable) BGSStandardSoundDef :
		public BGSSoundDescriptor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStandardSoundDef };
		static constexpr auto VTABLE{ VTABLE::BGSStandardSoundDef };

		class SoundPlaybackCharacteristics;

		// members
		std::uint8_t    files[0x18];     // 18 - a BSTArray of BSResource::IDs: DoResolve takes one by chance, not the same twice
		std::uint8_t    playback[0x10];  // 30 - frequency, pitch, volume and priority
		TESCondition*   conditions;      // 40
		BGSSoundOutput* outputModel;     // 48
		std::uint32_t   flags;           // 50
		std::uint32_t   lastResolvedTo;  // 54 - the file that was taken last, -1 for none
	};
	static_assert(sizeof(BGSStandardSoundDef) == 0x58);

	/**
	 * A BSIPlaybackCharacteristics of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSStandardSoundDef::SoundPlaybackCharacteristics :
		public BSISoundDescriptor::BSIPlaybackCharacteristics  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStandardSoundDef__SoundPlaybackCharacteristics };
		static constexpr auto VTABLE{ VTABLE::BGSStandardSoundDef__SoundPlaybackCharacteristics };

		// override (BSISoundDescriptor::BSIPlaybackCharacteristics)
		~SoundPlaybackCharacteristics() override;  // 00
		void Unk_01() override;                    // 01
		void Unk_02() override;                    // 02
		void Unk_03() override;                    // 03
		void Unk_04() override;                    // 04
		void Unk_05() override;                    // 05

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BGSStandardSoundDef::SoundPlaybackCharacteristics) == 0x10);
}
