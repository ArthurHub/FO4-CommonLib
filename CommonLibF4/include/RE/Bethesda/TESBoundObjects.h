#pragma once

#include "RE/Bethesda/BGSMod.h"
#include "RE/Bethesda/BSFadeNode.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESCondition.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class TESRace;

	struct WeaponFiredEvent;

	enum class CHUNK_ID;
	enum class WEAPON_RUMBLE_PATTERN;

	enum class WEAPON_RUMBLE_PATTERN : std::int32_t
	{
		kConstant = 0,
		kPeriodicSquare = 1,
		kPeriodicTriangle = 2,
		kPeriodicSawtooth = 3,
		kPatternCount = 4,
	};

	enum class WEAPONHITBEHAVIOR : std::int32_t
	{
		kNormal = 0,
		kDismemberOnly = 1,
		kExplodeOnly = 2,
		kNoDismemberOrExplode = 3
	};

	class BGSObjectInstanceExtra;
	class NiAVObject;

	// The bones a tree bends in the wind.
	struct BaseTreeData :
		public BSIntrusiveRefCounted  // 00
	{
	public:
		class BoneData
		{
		public:
			// members
			NiMatrix3     localBoneRotation;             // 00
			NiPoint3      worldBoneDir;                  // 30
			std::uint32_t parentWorldBoneRotationIndex;  // 3C
		};
		static_assert(sizeof(BoneData) == 0x40);

		// members
		BSTArray<BoneData>  branchBoneData;            // 08
		BSTArray<NiMatrix3> parentWorldBoneRotations;  // 20
	};
	static_assert(sizeof(BaseTreeData) == 0x38);

	class __declspec(novtable) TESObject :
		public TESForm  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObject };
		static constexpr auto VTABLE{ VTABLE::TESObject };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNONE };

		// add
		virtual bool          IsBoundAnimObject() { return false; }                              // 4A
		virtual TESWaterForm* GetWaterType() const { return nullptr; }                           // 4B
		virtual bool          IsAutoCalc() const { return false; }                               // 4C
		virtual void          SetAutoCalc(bool) { return; }                                      // 4D
		virtual void          Clone3D(TESObjectREFR*, NiPointer<NiAVObject>&, bool) { return; }  // 4E
		virtual void          UnClone3D(TESObjectREFR* a_requester);                             // 4F
		virtual bool          IsMarker();                                                        // 50
		virtual bool          IsOcclusionMarker();                                               // 51
		virtual bool          ReplaceModel();                                                    // 52
		virtual std::uint32_t IncRef() { return 0; }                                             // 53
		virtual std::uint32_t DecRef() { return 0; }                                             // 54
		virtual NiAVObject*   LoadGraphics(TESObjectREFR* a_ref);                                // 55
	};
	static_assert(sizeof(TESObject) == 0x20);

	struct NiNPShortPoint3
	{
	public:
		// members
		std::int16_t x;  // 0
		std::int16_t y;  // 2
		std::int16_t z;  // 4
	};
	static_assert(sizeof(NiNPShortPoint3) == 0x6);

	class __declspec(novtable) TESBoundObject :
		public TESObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESBoundObject };
		static constexpr auto VTABLE{ VTABLE::TESBoundObject };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNONE };

		struct BOUND_DATA
		{
		public:
			// members
			NiNPShortPoint3 boundMin;  // 00
			NiNPShortPoint3 boundMax;  // 06
		};
		static_assert(sizeof(BOUND_DATA) == 0xC);

		// add
		virtual TBO_InstanceData*       CreateInstanceData(const TBO_InstanceData*) const { return nullptr; }                                                     // 56
		virtual const TBO_InstanceData* GetBaseInstanceData() const { return nullptr; }                                                                           // 57
		virtual bool                    GetAttachedMarkersVisible(NiAVObject*) const { return false; }                                                            // 58
		virtual void                    SetAttachedMarkersVisible(NiAVObject*, bool) const { return; }                                                            // 59
		virtual bool                    QSupportsCountPerInstance() const { return false; }                                                                       // 5A
		virtual void                    SetObjectVoiceType(BGSVoiceType*) { return; }                                                                             // 5B
		virtual BGSVoiceType*           GetObjectVoiceType() const { return nullptr; }                                                                            // 5C
		virtual BGSSoundDescriptorForm* GetSoundForTag(const BSFixedString& a_tag) const;                                                                         // 5D
		virtual void                    Clone3D(TESObjectREFR* a_requester, NiPointer<NiAVObject>& a_obj3D) { TESObject::Clone3D(a_requester, a_obj3D, false); }  // 5E
		virtual bool                    ReplaceModel(const char* a_filename);                                                                                     // 5F
		virtual bool                    GetActivateText(TESObjectREFR* a_itemActivated, BSStringT<char>& a_resultString);                                         // 60
		virtual COMMAND_REFUSAL_TYPE    CalculateDoFavor(Actor* a_actor, bool a_owned, TESObjectREFR*, float a_moralityMult) const;                               // 61
		virtual void                    HandleRemoveItemFromContainer(TESObjectREFR*) { return; }                                                                 // 62
		virtual void                    OnRemove3D(NiAVObject*) { return; }                                                                                       // 63
		virtual void                    OnCheckModels() { return; }                                                                                               // 64
		virtual void                    OnCopyReference() { return; }                                                                                             // 65
		virtual void                    OnFinishScale() { return; }                                                                                               // 66

		void ApplyMods(BSTSmartPointer<TBO_InstanceData>& a_dest, const BGSObjectInstanceExtra* a_extra) const
		{
			using func_t = decltype(&TESBoundObject::ApplyMods);
			static REL::Relocation<func_t> func{ REL::RelocationID(113585, 2198325) };
			return func(this, a_dest, a_extra);
		}

		/**
		 * The size of the object's bound (boundData), in units.
		 */
		[[nodiscard]] float GetBoundSize() const
		{
			using func_t = decltype(&TESBoundObject::GetBoundSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(480545, 2198333) };  // VR: tested
			return func(this);
		}

		/**
		 * The size of the object's bound on the ground plane, in units.
		 */
		[[nodiscard]] float GetBoundXYSize() const
		{
			using func_t = decltype(&TESBoundObject::GetBoundXYSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(1092084, 2198334) };  // VR: tested
			return func(this);
		}

		/**
		 * The bound's lower corner: boundData.boundMin as floats.
		 */
		[[nodiscard]] NiPoint3 GetBoundMin() const
		{
			using func_t = decltype(&TESBoundObject::GetBoundMin);
			static REL::Relocation<func_t> func{ REL::RelocationID(135107, 2198331) };  // VR: verified
			return func(this);
		}

		/**
		 * The bound's upper corner: boundData.boundMax as floats.
		 */
		[[nodiscard]] NiPoint3 GetBoundMax() const
		{
			using func_t = decltype(&TESBoundObject::GetBoundMax);
			static REL::Relocation<func_t> func{ REL::RelocationID(307823, 2198332) };  // VR: tested
			return func(this);
		}

		// members
		BOUND_DATA              boundData;          // 20
		BGSMod::Template::Items objectTemplate;     // 30
		BGSPreviewTransform     previewTransform;   // 50
		BGSSoundTagComponent    soundTagComponent;  // 60
	};
	static_assert(sizeof(TESBoundObject) == 0x68);
	// f4sevr-port: lock down field offsets confirmed against f4sevr Forms.h
	static_assert(offsetof(TESBoundObject, objectTemplate) == 0x30);
	static_assert(offsetof(TESBoundObject, previewTransform) == 0x50);
	static_assert(offsetof(TESBoundObject, soundTagComponent) == 0x60);

	class __declspec(novtable) BGSComponent :
		public TESBoundObject,      // 00
		public TESFullName,         // 68
		public TESValueForm,        // 78
		public BGSCraftingUseSound  // 88
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSComponent };
		static constexpr auto VTABLE{ VTABLE::BGSComponent };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kCMPO };

		// members
		TESObjectMISC* scrapItem;       // 98
		TESGlobal*     modScrapScalar;  // A0
	};
	static_assert(sizeof(BGSComponent) == 0xA8);

	class __declspec(novtable) BGSAcousticSpace :
		public TESBoundObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAcousticSpace };
		static constexpr auto VTABLE{ VTABLE::BGSAcousticSpace };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kASPC };

		// members
		BGSSoundDescriptorForm* loopingSound;           // 68
		TESRegion*              soundRegion;            // 70
		BGSReverbParameters*    reverbType;             // 78
		std::uint16_t           weatherAttenMillibels;  // 80
		bool                    isInterior;             // 82
	};
	static_assert(sizeof(BGSAcousticSpace) == 0x88);

	class __declspec(novtable) TESObjectARMO :
		public TESBoundObject,             // 000
		public TESFullName,                // 068
		public TESRaceForm,                // 078
		public TESEnchantableForm,         // 088
		public BGSDestructibleObjectForm,  // 0A0
		public BGSPickupPutdownSounds,     // 0B0
		public TESBipedModelForm,          // 0C8
		public BGSEquipType,               // 1D0
		public BGSBipedObjectForm,         // 1E0
		public BGSBlockBashData,           // 1F0
		public BGSKeywordForm,             // 208
		public TESDescription,             // 228
		public BGSInstanceNamingRulesForm  // 240
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectARMO };
		static constexpr auto VTABLE{ VTABLE::TESObjectARMO };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kARMO };

		// An armor's bits of TESForm::formFlags, as xEdit names the record's. GetPlayable reads kNonPlayable.
		struct RecordFlags
		{
			enum RecordFlag : std::uint32_t
			{
				kNonPlayable = 1 << 2,
				kShield = 1 << 6
			};
		};

		struct __declspec(novtable) InstanceData :
			public TBO_InstanceData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::TESObjectARMO__InstanceData };
			static constexpr auto VTABLE{ VTABLE::TESObjectARMO__InstanceData };

			// members
			BSTArray<EnchantmentItem*>*                                     enchantments;         // 10
			BSTArray<BGSMaterialSwap*>*                                     materialSwaps;        // 18
			BGSBlockBashData*                                               blockBashData;        // 20
			BGSKeywordForm*                                                 keywords;             // 28
			BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* damageTypes;          // 30
			BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* actorValues;          // 38
			float                                                           weight;               // 40
			float                                                           colorRemappingIndex;  // 44
			std::uint32_t                                                   value;                // 48
			std::uint32_t                                                   health;               // 4C
			REX::EnumSet<STAGGER_MAGNITUDE, std::int32_t>                   staggerRating;        // 50
			std::uint16_t                                                   rating;               // 54
			std::uint16_t                                                   index;                // 56
		};
		static_assert(sizeof(InstanceData) == 0x58);

		class ArmorAddon
		{
		public:
			// members
			std::uint16_t  index;       // 00
			TESObjectARMA* armorAddon;  // 08
		};
		static_assert(sizeof(ArmorAddon) == 0x10);

		// Whether the armor covers the body part of a limb's condition. With a_only, whether it covers no other too.
		[[nodiscard]] bool Protects(const ActorValueInfo* a_condition, bool a_only)
		{
			using func_t = decltype(&TESObjectARMO::Protects);
			static REL::Relocation<func_t> func{ REL::RelocationID(1028523, 2198535) };  // VR: tested
			return func(this, a_condition, a_only);
		}

		/**
		 * Fills the slots of a_biped with the armour addons of a_armor that fit a_race; BipedAnim::LoadBipedParts loads them.
		 */
		static void AddToBiped(const BGSObjectInstanceT<TESObjectARMO>& a_armor, TESRace* a_race, BSTSmartPointer<BipedAnim>& a_biped, SEX a_sex, std::uint16_t a_addonIndex)
		{
			using func_t = decltype(&TESObjectARMO::AddToBiped);
			static REL::Relocation<func_t> func{ REL::RelocationID(724793, 2198529) };  // VR: checked
			return func(a_armor, a_race, a_biped, a_sex, a_addonIndex);
		}

		// members
		InstanceData         armorData;      // 250
		BSTArray<ArmorAddon> modelArray;     // 2A8
		TESObjectARMO*       armorTemplate;  // 2C0
		BGSAttachParentArray attachParents;  // 2C8
	};
	static_assert(sizeof(TESObjectARMO) == 0x2E0);
	// f4sevr-port: lock down field offsets confirmed against f4sevr Forms.h
	static_assert(offsetof(TESObjectARMO, armorData) == 0x250);
	static_assert(offsetof(TESObjectARMO, modelArray) == 0x2A8);
	static_assert(offsetof(TESObjectARMO, attachParents) == 0x2C8);

	struct OBJ_BOOK
	{
	public:
		union Teaches
		{
			ActorValueInfo* actorValueToAdvance;
			SpellItem*      spell;
			BGSPerk*        perk;
		};
		static_assert(sizeof(Teaches) == 0x8);

		// The bits of `flags`, as xEdit names the record's (BOOK DNAM); the three that teach say which of `teaches` it is.
		enum class Flag : std::int8_t
		{
			kAdvanceActorValue = 1 << 0,
			kCantBeTaken = 1 << 1,
			kAddSpell = 1 << 2,
			kAddPerk = 1 << 4
		};

		// members
		std::int8_t   flags;        // 00
		Teaches       teaches;      // 08
		std::uint32_t textOffsetX;  // 10
		std::uint32_t textOffsetY;  // 14
	};
	static_assert(sizeof(OBJ_BOOK) == 0x18);

	class __declspec(novtable) TESObjectBOOK :
		public TESBoundObject,             // 000
		public TESFullName,                // 068
		public BGSModelMaterialSwap,       // 078
		public TESIcon,                    // 0B8
		public TESValueForm,               // 0C8
		public TESWeightForm,              // 0D8
		public TESDescription,             // 0E8
		public BGSDestructibleObjectForm,  // 100
		public BGSMessageIcon,             // 110
		public BGSPickupPutdownSounds,     // 128
		public BGSKeywordForm,             // 140
		public BGSFeaturedItemMessage      // 160
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectBOOK };
		static constexpr auto VTABLE{ VTABLE::TESObjectBOOK };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kBOOK };

		void SetPerkToAdd(BGSPerk* a_perk)
		{
			using func_t = decltype(&TESObjectBOOK::SetPerkToAdd);
			static REL::Relocation<func_t> func{ REL::VariantID(472219, 2198603, 0x31CA20) };  // VR: checked
			return func(this, a_perk);
		}

		// members
		OBJ_BOOK       data;                 // 170
		TESObjectSTAT* inventoryModel;       // 188
		TESDescription itemCardDescription;  // 190
	};
	static_assert(sizeof(TESObjectBOOK) == 0x1A8);

	class __declspec(novtable) TESObjectMISC :
		public TESBoundObject,             // 000
		public TESFullName,                // 068
		public BGSModelMaterialSwap,       // 078
		public TESIcon,                    // 0B8
		public TESValueForm,               // 0C8
		public TESWeightForm,              // 0D8
		public BGSDestructibleObjectForm,  // 0E8
		public BGSMessageIcon,             // 0F8
		public BGSPickupPutdownSounds,     // 110
		public BGSKeywordForm,             // 128
		public BGSFeaturedItemMessage      // 148
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectMISC };
		static constexpr auto VTABLE{ VTABLE::TESObjectMISC };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMISC };

		// add
		virtual void SaveImpl() { return; }                    // 67
		virtual void LoadImpl(TESFile*, CHUNK_ID) { return; }  // 68

		[[nodiscard]] bool IsLooseMod() const noexcept
		{
			return ((formFlags & 0x80) != 0);
		}

		/**
		 * The mod the loose mod item stands for, null for any other item.
		 */
		[[nodiscard]] BGSMod::Attachment::Mod* GetDefaultMod()
		{
			using func_t = decltype(&TESObjectMISC::GetDefaultMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(1297095, 2198795) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the item the loose mod of a_mod. Nothing for an item without the loose mod flag.
		 */
		void SetDefaultMod(BGSMod::Attachment::Mod* a_mod)
		{
			using func_t = decltype(&TESObjectMISC::SetDefaultMod);
			static REL::Relocation<func_t> func{ REL::RelocationID(1376431, 2198796) };  // VR: tested
			return func(this, a_mod);
		}

		// members
		BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* componentData;   // 158
		std::int8_t*                                                    displayIndices;  // 160
	};
	static_assert(sizeof(TESObjectMISC) == 0x168);

	struct TESObjectSTATData
	{
	public:
		// members
		BGSMaterialObject* materialObj;             // 00
		float              materialThresholdAngle;  // 08
		float              leafAmplitude;           // 0C
		float              leafFrequency;           // 10
	};
	static_assert(sizeof(TESObjectSTATData) == 0x18);

	class __declspec(novtable) TESObjectSTAT :
		public TESBoundObject,        // 00
		public BGSModelMaterialSwap,  // 68
		public BGSPropertySheet,      // A8
		public BGSForcedLocRefType,   // B8
		public BGSNavmeshableObject   // C8
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectSTAT };
		static constexpr auto VTABLE{ VTABLE::TESObjectSTAT };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSTAT };

		// members
		TESObjectSTATData data;  // D0
	};
	static_assert(sizeof(TESObjectSTAT) == 0xE8);

	class __declspec(novtable) BGSStaticCollection :
		public TESBoundObject,       // 00
		public BGSModelMaterialSwap  // 68
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStaticCollection };
		static constexpr auto VTABLE{ VTABLE::BGSStaticCollection };
		class RootFacade;
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSCOL };

		// override (TESForm)
		void InitItemImpl() override;  // 16

		/**
		* The ID of InitItemImpl, which names the collection's combined mesh as BuildCreatedNIFName does. Daytripper4
		* patches that naming for light files.
		*/
		static constexpr REL::VariantID InitItemImplID{ 1048630, 2197656, 0x2E2C20 };  // VR: checked

		/**
		* Writes the name of a form's combined mesh into a_buffer of a_size bytes: "SCOL\<its file>\CM<its ID less the
		* file's index bits, 8 hex digits>.NIF". Nothing in the game calls it.
		*/
		static void BuildCreatedNIFName(const TESForm* a_form, char* a_buffer, std::uint32_t a_size)
		{
			using func_t = decltype(&BGSStaticCollection::BuildCreatedNIFName);
			static REL::Relocation<func_t> func{ REL::VariantID(465982, 2197667, 0x2E4620) };  // VR: tested
			return func(a_form, a_buffer, a_size);
		}

		struct REF_COL_DATA
		{
		public:
			// members
			NiPoint3 location;  // 00
			NiPoint3 angle;     // 0C
			float    scale;     // 18
		};
		static_assert(sizeof(REF_COL_DATA) == 0x1C);

		// members
		BSTHashMap<TESBoundObject*, BSSimpleList<BGSStaticCollection::REF_COL_DATA>*>* dataMap;  // A8
	};
	static_assert(sizeof(BGSStaticCollection) == 0xB0);

	struct MOVABLE_STATIC_DATA
	{
	public:
		// members
		std::int8_t flags;  // 0
	};
	static_assert(sizeof(MOVABLE_STATIC_DATA) == 0x1);

	class __declspec(novtable) BGSMovableStatic :
		public TESObjectSTAT,              // 000
		public BGSDestructibleObjectForm,  // 0E8
		public BGSKeywordForm              // 0F8
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSMovableStatic };
		static constexpr auto VTABLE{ VTABLE::BGSMovableStatic };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kMSTT };

		// members
		BGSSoundDescriptorForm* soundLoop;  // 118
		MOVABLE_STATIC_DATA     data;       // 120
	};
	static_assert(sizeof(BGSMovableStatic) == 0x128);

	class __declspec(novtable) TESGrass :
		public TESBoundObject,  // 00
		public TESModel         // 68
	{
	public:
		static constexpr auto RTTI{ RTTI::TESGrass };
		static constexpr auto VTABLE{ VTABLE::TESGrass };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kGRAS };

		enum class GRASS_WATER_STATE
		{
			kAboveOnlyAtLeast = 0x0,
			kAboveOnlyAtMost = 0x1,
			kBelowOnlyAtLeast = 0x2,
			kBelowOnlyAtMost = 0x3,
			kBothAtLeast = 0x4,
			kBothAtMost = 0x5,
			kBothAtMostAbove = 0x6,
			kBothAtMostBelow = 0x7,
			kTotal = 0x8
		};

		struct GRASS_DATA
		{
		public:
			// The bits of flags
			enum class Flags : std::int8_t
			{
				kVertexLighting = 0x1,
				kUniformScaling = 0x2,
				kFitToSlope = 0x4
			};

			// members
			std::int8_t                                   density;                 // 00
			std::int8_t                                   minSlopeDegrees;         // 01
			std::int8_t                                   maxSlopeDegrees;         // 02
			std::uint16_t                                 distanceFromWaterLevel;  // 04
			REX::EnumSet<GRASS_WATER_STATE, std::int32_t> underwater;              // 08
			float                                         positionRange;           // 0C
			float                                         heightRange;             // 10
			float                                         colorRange;              // 14
			float                                         wavePeriod;              // 18
			std::int8_t                                   flags;                   // 1C
		};
		static_assert(sizeof(GRASS_DATA) == 0x20);

		// add
		virtual std::int8_t       GetDensity() const { return data.density; }                                                                                          // 67
		virtual bool              SetDensity(std::int8_t a_density);                                                                                                   // 68
		virtual std::int8_t       GetMinSlopeDegrees() const { return data.minSlopeDegrees; }                                                                          // 69
		virtual bool              SetMinSlopeDegrees(std::int8_t a_minSlopeDegrees);                                                                                   // 6A
		virtual std::int8_t       GetMaxSlopeDegrees() const { return data.maxSlopeDegrees; }                                                                          // 6B
		virtual bool              SetMaxSlopeDegrees(std::int8_t a_maxSlopeDegrees);                                                                                   // 6C
		virtual float             GetMinSlope() const;                                                                                                                 // 6D
		virtual float             GetMaxSlope() const;                                                                                                                 // 6E
		virtual std::uint16_t     GetDistanceFromWaterLevel() const { return data.distanceFromWaterLevel; }                                                            // 6F
		virtual void              SetDistanceFromWaterLevel(const std::uint16_t a_distanceFromWaterLevel) { data.distanceFromWaterLevel = a_distanceFromWaterLevel; }  // 70
		virtual GRASS_WATER_STATE GetUnderwaterState() const { return *data.underwater; }                                                                              // 71
		virtual void              SetUnderwaterState(const GRASS_WATER_STATE a_underwater) { data.underwater = a_underwater; }                                         // 72
		virtual float             GetPositionRange() const { return data.positionRange; }                                                                              // 73
		virtual bool              SetPositionRange(float a_range);                                                                                                     // 74
		virtual float             GetHeightRange() const { return data.heightRange; }                                                                                  // 75
		virtual bool              SetHeightRange(float a_range);                                                                                                       // 76
		virtual float             GetColorRange() const { return data.colorRange; }                                                                                    // 77
		virtual bool              SetColorRange(float a_range);                                                                                                        // 78
		virtual float             GetWavePeriod() const { return data.wavePeriod; }                                                                                    // 79
		virtual bool              SetWavePeriod(float a_period);                                                                                                       // 7A
		virtual bool              GetVertexLighting() const;                                                                                                           // 7B
		virtual void              SetVertexLighting(bool a_flag);                                                                                                      // 7C
		virtual bool              GetUniformScaling() const;                                                                                                           // 7D
		virtual void              SetUniformScaling(bool a_flag);                                                                                                      // 7E
		virtual bool              GetFitToSlope() const;                                                                                                               // 7F
		virtual void              SetFitToSlope(bool a_flag) const;                                                                                                    // 80

		// members
		GRASS_DATA data;  // 98
	};
	static_assert(sizeof(TESGrass) == 0xB8);

	// How one kind of grass grows, as the renderer takes it.
	class GrassParam
	{
	public:
		// members
		const char*   geomFilename;     // 00
		std::uint32_t grassID;          // 08
		float         positionRange;    // 0C
		float         heightRange;      // 10
		float         colorRange;       // 14
		float         waveOffsetRange;  // 18
		float         wavePeriod;       // 1C
		bool          vertexLighting;   // 20
		bool          uniformScaling;   // 21
		bool          fitToSlope;       // 22
		bool          wind;             // 23
	};
	static_assert(sizeof(GrassParam) == 0x28);

	class TESGrassAreaParam
	{
	public:
		// members
		GrassParam grassParam;  // 00
		float      density[9];  // 28
	};
	static_assert(sizeof(TESGrassAreaParam) == 0x50);

	struct CreateGrassParams
	{
	public:
		// members
		std::int32_t                cellX;            // 00
		std::int32_t                cellY;            // 04
		std::int32_t                block;            // 08
		const TESObjectLAND*        land;             // 10
		const NiPoint3*             coord;            // 18
		const GrassParam*           grassParam;       // 20
		const float*                density;          // 28
		float                       heightLimit;      // 30
		TESGrass::GRASS_WATER_STATE waterState;       // 34
		float                       cellWaterHeight;  // 38
		std::uint32_t               minSlope;         // 3C
		std::uint32_t               maxSlope;         // 40
		std::uint32_t               randomSeed;       // 44
	};
	static_assert(sizeof(CreateGrassParams) == 0x48);

	struct OBJ_TREE
	{
	public:
		// members
		float trunkFlexibility;   // 00
		float branchFlexibility;  // 04
		float trunkAmplitude;     // 08
		float frontAmplitude;     // 0C
		float backAmplitude;      // 10
		float sideAmplitude;      // 14
		float frontFrequency;     // 18
		float backFrequency;      // 1C
		float sideFrequency;      // 20
		float leafFlexibility;    // 24
		float leafAmplitude;      // 28
		float leafFrequency;      // 2C
	};
	static_assert(sizeof(OBJ_TREE) == 0x30);

	class __declspec(novtable) TESObjectTREE :
		public TESBoundObject,        // 000
		public BGSModelMaterialSwap,  // 068
		public TESFullName,           // 0A8
		public TESProduceForm         // 0B8
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectTREE };
		static constexpr auto VTABLE{ VTABLE::TESObjectTREE };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kTREE };

		enum class etTreeType
		{
			kShortAndThin = 0,
			kShortAndThick = 1,
			kTallAndThin = 2,
			kTallAndThick = 3,

			kTotal = 4
		};

		// members
		OBJ_TREE                               data;      // 0D8
		BaseTreeData*                          baseData;  // 108
		REX::EnumSet<etTreeType, std::int32_t> type;      // 110
	};
	static_assert(sizeof(TESObjectTREE) == 0x118);

	enum class MELEE_ATTACK_SPEED : std::int32_t
	{
		kVerySlow = 0,
		kSlow = 1,
		kMedium = 2,
		kFast = 3,
		kVeryFast = 4
	};

	enum class WEAPON_TYPE : std::uint8_t
	{
		kNone = 0xFF,
		kHandToHand = 0,
		kOneHandSword = 1,
		kOneHandDagger = 2,
		kOneHandAxe = 3,
		kOneHandMace = 4,
		kTwoHandSword = 5,
		kTwoHandAxe = 6,
		kBow = 7,
		kStaff = 8,
		kGun = 9,
		kGrenade = 10,
		kMine = 11,
	};

	enum class WEAPON_FLAGS : std::uint32_t
	{
		kPlayerOnly = 0x00000001,
		kNPCsUseAmmo = 0x00000002,
		kNoJamAfterReload = 0x00000004,
		kChargingReload = 0x00000008,
		kMinorCrime = 0x00000010,
		kFixedRange = 0x00000020,
		kNotUsedInNormalCombat = 0x00000040,
		kCritEffectOnDeath = 0x00000100,
		kChargingAttack = 0x00000200,
		kHoldInputToPower = 0x00000800,
		kNonHostile = 0x00001000,
		kBoundWeapon = 0x00002000,
		kIgnoresNormalWeaponResistance = 0x00004000,
		kAutomatic = 0x00008000,
		kRepeatableSingleFire = 0x00010000,
		kCantDrop = 0x00020000,
		kHideBackpack = 0x00040000,
		kEmbeddedWeapon = 0x00080000,
		kNotPlayable = 0x00100000,
		kHasScope = 0x00200000,
		kBoltAction = 0x00400000,
		kSecondaryWeapon = 0x00800000,
		kDisableShells = 0x01000000,
	};

	// The kinds of weapon the combat code tells apart.
	enum class COMBAT_WEAPON_TYPE : std::int32_t
	{
		kMelee = 0,
		kBow = 1,
		kGun = 2,
		kGrenade = 3,  // a grenade that explodes by a timer
		kThrown = 4,   // any other thrown weapon
		kStaff = 5,
		kMine = 6,
		kNone = 7,  // also: any
		kInvalid = 8
	};

	class __declspec(novtable) TESObjectWEAP :
		public TESBoundObject,             // 000
		public TESFullName,                // 068
		public BGSModelMaterialSwap,       // 078
		public TESIcon,                    // 0B8
		public TESEnchantableForm,         // 0C8
		public BGSDestructibleObjectForm,  // 0E0
		public BGSEquipType,               // 0F0
		public BGSPreloadable,             // 100
		public BGSMessageIcon,             // 108
		public BGSPickupPutdownSounds,     // 120
		public BGSBlockBashData,           // 138
		public BGSKeywordForm,             // 150
		public TESDescription,             // 170
		public BGSInstanceNamingRulesForm  // 188
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectWEAP };
		static constexpr auto VTABLE{ VTABLE::TESObjectWEAP };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kWEAP };

		struct RangedData
		{
		public:
			// members
			BGSProjectile*                                    overrideProjectile;              // 00
			float                                             fireSeconds;                     // 08
			float                                             firingRumbleLeftMotorStrength;   // 0C
			float                                             firingRumbleRightMotorStrength;  // 10
			float                                             firingRumbleDuration;            // 14
			float                                             reloadSeconds;                   // 18
			float                                             boltChargeSeconds;               // 1C
			float                                             sightedTransitionSeconds;        // 20
			std::uint32_t                                     rumblePeriod;                    // 24
			REX::EnumSet<WEAPON_RUMBLE_PATTERN, std::int32_t> rumblePattern;                   // 28
			std::int8_t                                       numProjectiles;                  // 2C
		};
		static_assert(sizeof(RangedData) == 0x30);

		struct __declspec(novtable) InstanceData :
			public TBO_InstanceData  // 000
		{
		public:
			static constexpr auto RTTI{ RTTI::TESObjectWEAP__InstanceData };
			static constexpr auto VTABLE{ VTABLE::TESObjectWEAP__InstanceData };

			// members
			BGSSoundDescriptorForm*                                         attackSound;            // 010
			BGSSoundDescriptorForm*                                         attackSound2D;          // 018
			BGSSoundDescriptorForm*                                         attackLoop;             // 020
			BGSSoundDescriptorForm*                                         attackFailSound;        // 028
			BGSSoundDescriptorForm*                                         idleSound;              // 030
			BGSSoundDescriptorForm*                                         equipSound;             // 038
			BGSSoundDescriptorForm*                                         unEquipSound;           // 040
			BGSSoundDescriptorForm*                                         fastEquipSound;         // 048
			BGSBlockBashData*                                               blockBashData;          // 050
			BGSImpactDataSet*                                               impactDataSet;          // 058
			TESLevItem*                                                     npcAddAmmoList;         // 060
			TESAmmo*                                                        ammo;                   // 068
			BGSEquipSlot*                                                   equipSlot;              // 070
			SpellItem*                                                      effect;                 // 078
			BGSKeywordForm*                                                 keywords;               // 080
			BGSAimModel*                                                    aimModel;               // 088
			BGSZoomData*                                                    zoomData;               // 090
			RangedData*                                                     rangedData;             // 098
			BSTArray<EnchantmentItem*>*                                     enchantments;           // 0A0
			BSTArray<BGSMaterialSwap*>*                                     materialSwaps;          // 0A8
			BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* damageTypes;            // 0B0
			BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* actorValues;            // 0B8
			float                                                           attackSeconds;          // 0C0
			float                                                           reloadSpeed;            // 0C4
			float                                                           speed;                  // 0C8
			float                                                           reach;                  // 0CC
			float                                                           minRange;               // 0D0
			float                                                           maxRange;               // 0D4
			float                                                           attackDelaySec;         // 0D8
			float                                                           damageToWeaponMult;     // 0DC
			float                                                           outOfRangeDamageMult;   // 0E0
			float                                                           secondaryDamage;        // 0E4
			float                                                           criticalChargeBonus;    // 0E8
			float                                                           weight;                 // 0EC
			float                                                           soundLevelMult;         // 0F0
			float                                                           attackActionPointCost;  // 0F4
			float                                                           fullPowerSeconds;       // 0F8
			float                                                           minPowerPerShot;        // 0FC
			float                                                           colorRemappingIndex;    // 100
			float                                                           criticalDamageMult;     // 104
			REX::EnumSet<STAGGER_MAGNITUDE, std::int32_t>                   staggerValue;           // 108
			std::uint32_t                                                   value;                  // 10C
			REX::EnumSet<WEAPON_FLAGS, std::uint32_t>                       flags;                  // 110
			REX::EnumSet<SOUND_LEVEL, std::int32_t>                         soundLevel;             // 114
			REX::EnumSet<WEAPONHITBEHAVIOR, std::int32_t>                   hitBehavior;            // 118
			ActorValueInfo*                                                 skill;                  // 120
			ActorValueInfo*                                                 resistance;             // 128
			std::uint16_t                                                   ammoCapacity;           // 130
			std::uint16_t                                                   attackDamage;           // 132
			std::uint16_t                                                   rank;                   // 134
			std::int8_t                                                     accuracyBonus;          // 136
			REX::EnumSet<WEAPON_TYPE, std::uint8_t>                         type;                   // 137
		};
		static_assert(sizeof(InstanceData) == 0x138);

		struct __declspec(novtable) Data :
			public InstanceData  // 000
		{
		public:
			static constexpr auto RTTI{ RTTI::TESObjectWEAP__Data };
			static constexpr auto VTABLE{ VTABLE::TESObjectWEAP__Data };
		};
		static_assert(sizeof(Data) == 0x138);

		static void EjectShellCasing(TESObjectREFR& a_shooter, const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, BGSEquipIndex a_equipIndex)
		{
			using func_t = decltype(&TESObjectWEAP::EjectShellCasing);
			static REL::Relocation<func_t> func{ REL::RelocationID(1578899, 2198917) };  // VR: tested
			return func(a_shooter, a_weapon, a_equipIndex);
		}

		// Fires the weapon from a shooter that has 3D. Null ammo takes the shooter's current ammo.
		static void Fire(const BGSObjectInstanceT<TESObjectWEAP>& a_weapon, TESObjectREFR* a_shooter, BGSEquipIndex a_equipIndex, TESAmmo* a_ammo, AlchemyItem* a_poison)
		{
			using func_t = decltype(&TESObjectWEAP::Fire);
			static REL::Relocation<func_t> func{ REL::RelocationID(1056037, 2198960) };  // VR: tested
			return func(a_weapon, a_shooter, a_equipIndex, a_ammo, a_poison);
		}

		/**
		 * The weapon's attack damage: a_data's attackDamage plus a_ammo's damage. With no ammo it is attackDamage, but
		 * a gun's (type kGun) secondaryDamage.
		 */
		[[nodiscard]] static float CalculateAttackDamage(InstanceData& a_data, TESAmmo* a_ammo)
		{
			using func_t = decltype(&TESObjectWEAP::CalculateAttackDamage);
			static REL::Relocation<func_t> func{ REL::RelocationID(579254, 2198955) };  // VR: tested
			return func(a_data, a_ammo);
		}

		// The node shots leave from, in a_attached3D or, where that is null, in the weapon's 3D. With a_useRoot, that root itself
		// for a grenade or a mine.
		[[nodiscard]] NiAVObject* GetFireNode(NiAVObject* a_weapon3D, NiAVObject* a_attached3D, bool a_useRoot)
		{
			using func_t = decltype(&TESObjectWEAP::GetFireNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(154322, 2198953) };  // VR: tested
			return func(this, a_weapon3D, a_attached3D, a_useRoot);
		}

		// The zoom data's field of view multiplier, the base weapon's where the instance data is null or has none.
		[[nodiscard]] float GetIronSightFOV(const InstanceData* a_instanceData) const
		{
			using func_t = decltype(&TESObjectWEAP::GetIronSightFOV);
			static REL::Relocation<func_t> func{ REL::RelocationID(848088, 2198936) };  // VR: tested
			return func(this, a_instanceData);
		}

		/**
		* The field of view through the weapon's scope, in degrees: 2 * atan(tan(a_fov / 2) / m) with m the zoom data's
		* multiplier (GetIronSightFOV's); a_fov itself where m is not above 0. The name is ours.
		*/
		[[nodiscard]] static float GetZoomedFieldOfView(const TESObjectWEAP* a_weapon, float a_fov, const InstanceData* a_instanceData)
		{
			using func_t = decltype(&TESObjectWEAP::GetZoomedFieldOfView);
			static REL::Relocation<func_t> func{ REL::VariantID(1273199, 2198938, 0x332CB0) };  // VR: tested
			return func(a_weapon, a_fov, a_instanceData);
		}

		[[nodiscard]] MELEE_ATTACK_SPEED GetMeleeAttackSpeed()
		{
			using func_t = decltype(&TESObjectWEAP::GetMeleeAttackSpeed);
			static REL::Relocation<func_t> func{ REL::RelocationID(817670, 2198957) };
			return func(this);
		}

		[[nodiscard]] static const char* GetMeleeAttackSpeedLabel(MELEE_ATTACK_SPEED a_speed)
		{
			using func_t = decltype(&TESObjectWEAP::GetMeleeAttackSpeedLabel);
			static REL::Relocation<func_t> func{ REL::RelocationID(178784, 2198959) };
			return func(a_speed);
		}

		// What the weapon fires: the projectile its ranged data overrides, else the ammo's. Either argument may be null.
		[[nodiscard]] BGSProjectile* GetProjectile(const TESAmmo* a_ammo, const InstanceData* a_instanceData) const
		{
			using func_t = decltype(&TESObjectWEAP::GetProjectile);
			static REL::Relocation<func_t> func{ REL::RelocationID(1379893, 2198934) };  // VR: verified
			return func(this, a_ammo, a_instanceData);
		}

		float GetShotsPerSecond(InstanceData* a_instanceData)
		{
			using func_t = decltype(&TESObjectWEAP::GetShotsPerSecond);
			static REL::Relocation<func_t> func{ REL::RelocationID(752116, 2198956) };  // VR: tested
			return func(this, a_instanceData);
		}

		bool IsMeleeWeapon() const
		{
			const auto type = weaponData.type.get();
			return type == WEAPON_TYPE::kOneHandSword ||
			       type == WEAPON_TYPE::kOneHandDagger ||
			       type == WEAPON_TYPE::kOneHandAxe ||
			       type == WEAPON_TYPE::kOneHandMace ||
			       type == WEAPON_TYPE::kTwoHandSword ||
			       type == WEAPON_TYPE::kTwoHandAxe;
		}

		bool IsGunWeapon() const
		{
			return weaponData.type.get() == WEAPON_TYPE::kGun;
		}

		bool IsThrownWeapon() const
		{
			const auto type = weaponData.type.get();
			return type == WEAPON_TYPE::kGrenade ||
			       type == WEAPON_TYPE::kMine;
		}

		bool IsOneHandedWeapon() const
		{
			const auto type = weaponData.type.get();
			return type == WEAPON_TYPE::kOneHandSword ||
			       type == WEAPON_TYPE::kOneHandDagger ||
			       type == WEAPON_TYPE::kOneHandAxe ||
			       type == WEAPON_TYPE::kOneHandMace;
		}

		bool IsTwoHandedWeapon() const
		{
			const auto type = weaponData.type.get();
			return type == WEAPON_TYPE::kTwoHandSword ||
			       type == WEAPON_TYPE::kTwoHandAxe;
		}

		bool IsRangedWeapon() const
		{
			const auto type = weaponData.type.get();
			return type == WEAPON_TYPE::kBow ||
			       type == WEAPON_TYPE::kStaff ||
			       type == WEAPON_TYPE::kGun ||
			       type == WEAPON_TYPE::kGrenade ||
			       type == WEAPON_TYPE::kMine;
		}

		bool IsBoundWeapon() const
		{
			return weaponData.flags.all(
				WEAPON_FLAGS::kBoundWeapon);
		}

		bool IsEmbeddedWeapon() const
		{
			return weaponData.flags.all(
				WEAPON_FLAGS::kEmbeddedWeapon);
		}

		/**
		* Adds a sink to the weapon fired event source.
		*/
		static void RegisterWeaponFiredEvent(BSTEventSink<WeaponFiredEvent>* a_sink)
		{
			using func_t = decltype(&TESObjectWEAP::RegisterWeaponFiredEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(528622, 2198914) };  // VR: tested
			return func(a_sink);
		}

		/**
		* Removes a sink from the weapon fired event source.
		*/
		static void UnregisterWeaponFiredEvent(BSTEventSink<WeaponFiredEvent>* a_sink)
		{
			using func_t = decltype(&TESObjectWEAP::UnregisterWeaponFiredEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(1405846, 2198915, 0x330C40) };  // VR: tested
			return func(a_sink);
		}

		/**
		 * The weapon's kind for the combat code. a_data gives the ammunition a thrown weapon is told apart by, null takes the weapon's own.
		 */
		[[nodiscard]] COMBAT_WEAPON_TYPE GetCombatWeaponType(const InstanceData* a_data) const
		{
			using func_t = decltype(&TESObjectWEAP::GetCombatWeaponType);
			static REL::Relocation<func_t> func{ REL::RelocationID(1311272, 2198951) };  // VR: tested
			return func(this, a_data);
		}

		// members
		TESObjectWEAP::Data      weaponData;         // 198
		BGSModelMaterialSwap*    firstPersonModel;   // 2D0
		TESObjectWEAP*           weaponTemplate;     // 2D8
		BGSMod::Attachment::Mod* embeddedWeaponMod;  // 2E0
		BGSAttachParentArray     attachParents;      // 2E8
	};
	static_assert(sizeof(TESObjectWEAP) == 0x300);

	struct AMMO_DATA
	{
	public:
		// The bits of `flags`, as xEdit names the record's (AMMO DNAM). TESAmmo::GetPlayable reads kNonPlayable.
		enum class Flag : std::int8_t
		{
			kIgnoresNormalWeaponResistance = 1 << 0,
			kNonPlayable = 1 << 1,
			kHasCountBased3D = 1 << 2
		};

		// members
		BGSProjectile* projectile;  // 00
		std::uint32_t  health;      // 08
		std::int8_t    flags;       // 0C
		float          damage;      // 10
	};
	static_assert(sizeof(AMMO_DATA) == 0x18);

	class __declspec(novtable) TESAmmo :
		public TESBoundObject,             // 000
		public TESFullName,                // 068
		public BGSModelMaterialSwap,       // 078
		public TESIcon,                    // 0B8
		public BGSMessageIcon,             // 0C8
		public TESValueForm,               // 0E0
		public BGSDestructibleObjectForm,  // 0F0
		public BGSPickupPutdownSounds,     // 100
		public TESDescription,             // 118
		public BGSKeywordForm,             // 130
		public TESWeightForm               // 150
	{
	public:
		static constexpr auto RTTI{ RTTI::TESAmmo };
		static constexpr auto VTABLE{ VTABLE::TESAmmo };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kAMMO };

		[[nodiscard]] static bool GetReloadsWithAmmoRef(const TESAmmo* a_ammo)
		{
			using func_t = decltype(&TESAmmo::GetReloadsWithAmmoRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1035622, 2197864) };
			return func(a_ammo);
		}

		/**
		 * How many shots of an ammunition a reference carries. One with a health, a fusion core, counts what is left in each.
		 */
		[[nodiscard]] static std::uint32_t GetInventoryAmmoTotal(TESObjectREFR& a_ref, TESAmmo* a_ammo)
		{
			using func_t = decltype(&TESAmmo::GetInventoryAmmoTotal);
			static REL::Relocation<func_t> func{ REL::VariantID(1488545, 2197863, 0x2F2FD0) };  // VR: tested
			return func(a_ref, a_ammo);
		}

		// members
		AMMO_DATA          data;         // 160
		BGSLocalizedString shortDesc;    // 178
		TESModel           shellCasing;  // 180
	};
	static_assert(sizeof(TESAmmo) == 0x1B0);

	class __declspec(novtable) TESKey :
		public TESObjectMISC  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::TESKey };
		static constexpr auto VTABLE{ VTABLE::TESKey };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kKEYM };
	};
	static_assert(sizeof(TESKey) == 0x168);

	class __declspec(novtable) BGSIdleMarker :
		public TESBoundObject,    // 00
		public BGSKeywordForm,    // 68
		public TESModel,          // 88
		public BGSIdleCollection  // B8
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSIdleMarker };
		static constexpr auto VTABLE{ VTABLE::BGSIdleMarker };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kIDLM };

		// members
		BGSKeyword* animArchType;  // D8
		BGSKeyword* flavorAnim;    // E0
	};
	static_assert(sizeof(BGSIdleMarker) == 0xE8);

	class __declspec(novtable) BGSNote :
		public TESBoundObject,         // 000
		public TESWeightForm,          // 068
		public TESValueForm,           // 078
		public TESModel,               // 088
		public TESFullName,            // 0B8
		public TESIcon,                // 0C8
		public BGSPickupPutdownSounds  // 0D8
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSNote };
		static constexpr auto VTABLE{ VTABLE::BGSNote };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNOTE };

		enum NOTE_TYPE : std::int8_t
		{
			kVoice,
			kScene,
			kProgram,
			kTerminal
		};

		BGSSoundDescriptorForm* GetNoteSound()
		{
			return (type == NOTE_TYPE::kVoice) ? noteSound : nullptr;
		}

		BGSScene* GetNoteScene()
		{
			return (type == NOTE_TYPE::kScene) ? TESForm::GetFormByID<BGSScene>(static_cast<std::uint32_t>(noteFormID)) : nullptr;
		}

		const BSFixedString GetNoteProgram()
		{
			return (type == NOTE_TYPE::kProgram) ? programFile : BSFixedString{ ""sv };
		}

		BGSTerminal* GetNoteTerminal()
		{
			return (type == NOTE_TYPE::kTerminal) ? TESForm::GetFormByID<BGSTerminal>(static_cast<std::uint32_t>(noteFormID)) : nullptr;
		}

		// members
		BSFixedString programFile;  // 0F0
		union
		{
			BGSSoundDescriptorForm* noteSound;
			std::size_t             noteFormID;
		};                        // 0F8
		std::int8_t type;         // 100
		bool        hasBeenRead;  // 101
	};
	static_assert(sizeof(BGSNote) == 0x108);

	struct BGSProjectileData
	{
	public:
		// members
		std::uint32_t           flags;                // 00
		float                   gravity;              // 04
		float                   speed;                // 08
		float                   range;                // 0C
		TESObjectLIGH*          light;                // 10
		TESObjectLIGH*          muzzleFlashLight;     // 18
		float                   explosionProximity;   // 20
		float                   explosionTimer;       // 24
		BGSExplosion*           explosionType;        // 28
		BGSSoundDescriptorForm* activeSoundLoop;      // 30
		float                   muzzleFlashDuration;  // 38
		float                   fadeOutTime;          // 3C
		float                   force;                // 40
		BGSSoundDescriptorForm* countdownSound;       // 48
		BGSSoundDescriptorForm* deactivateSound;      // 50
		TESObjectWEAP*          defaultWeaponSource;  // 58
		float                   coneSpread;           // 60
		float                   collisionRadius;      // 64
		float                   lifetime;             // 68
		float                   relaunchInterval;     // 6C
		BGSTextureSet*          decalData;            // 70
		BGSCollisionLayer*      collisionLayer;       // 78
		BGSProjectile*          vatsProjectile;       // 80
		std::int8_t             tracerFrequency;      // 88
	};
	static_assert(sizeof(BGSProjectileData) == 0x90);

	class __declspec(novtable) BGSProjectile :
		public TESBoundObject,            // 000
		public TESFullName,               // 068
		public TESModel,                  // 078
		public BGSPreloadable,            // 0A8
		public BGSDestructibleObjectForm  // 0B0
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProjectile };
		static constexpr auto VTABLE{ VTABLE::BGSProjectile };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kPROJ };

		// BGSProjectileData::flags
		enum class BGSProjectileFlags : std::uint32_t
		{
			kHitscan = 1 << 0,
			kExplosion = 1 << 1,
			kExplosionAltTrigger = 1 << 2,
			kMuzzleFlash = 1 << 3,
			kBounceOnImpact = 1 << 4,
			kCanTurnOff = 1 << 5,
			kCanPickup = 1 << 6,
			kSupersonic = 1 << 7,
			kPinsLimbs = 1 << 8,
			kPassSMTransparent = 1 << 9,
			kDisableCombatAimCorrection = 1 << 10,
			kPenetratesGeometry = 1 << 11,
			kContinuousUpdate = 1 << 12,
			kSeeksTarget = 1 << 13,

			kMotionMissile = 1 << 16,
			kMotionGrenade = 1 << 17,
			kMotionBeam = 1 << 18,
			kMotionFlamethrower = 1 << 19,
			kMotionCone = 1 << 20,
			kMotionBarrier = 1 << 21,
			kMotionArrow = 1 << 22,
			kMotionTypes = 0x7F0000
		};

		bool CollidesWithSmallTransparentLayer()
		{
			using func_t = decltype(&BGSProjectile::CollidesWithSmallTransparentLayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1115694, 2197620) };
			return func(this);
		}

		// members
		BGSProjectileData                       data;              // 0C0
		TESModel                                muzzleFlashModel;  // 150
		REX::EnumSet<SOUND_LEVEL, std::int32_t> soundLevel;        // 180
	};
	static_assert(sizeof(BGSProjectile) == 0x188);

	struct BGSHazardData
	{
	public:
		enum class BGSHazardFlags
		{
			kNone = 0,
			kPlayerOnly = 1 << 0,
			kInheritDuration = 1 << 1,
			kAlignToNormal = 1 << 2,
			kInheritRadius = 1 << 3,
			kDropToGround = 1 << 4,
			kTaperEffectiveness = 1 << 5,
		};

		// members
		std::uint32_t                               limit;             // 00
		float                                       radius;            // 04
		float                                       lifetime;          // 08
		float                                       imageSpaceRadius;  // 0C
		float                                       targetInterval;    // 10
		REX::EnumSet<BGSHazardFlags, std::uint32_t> flags;             // 14
		SpellItem*                                  spell;             // 18
		TESObjectLIGH*                              light;             // 20
		BGSImpactDataSet*                           impactDataSet;     // 28
		BGSSoundDescriptorForm*                     sound;             // 30
		float                                       fullEffectRadius;  // 38
		float                                       taperWeight;       // 3C
		float                                       taperCurve;        // 40
	};
	static_assert(sizeof(BGSHazardData) == 0x48);

	class __declspec(novtable) BGSHazard :
		public TESBoundObject,              // 000
		public TESFullName,                 // 068
		public TESModel,                    // 078
		public BGSPreloadable,              // 0A8
		public TESImageSpaceModifiableForm  // 0B0
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSHazard };
		static constexpr auto VTABLE{ VTABLE::BGSHazard };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kHAZD };

		// members
		BGSHazardData data;  // 0C0
	};
	static_assert(sizeof(BGSHazard) == 0x108);

	class __declspec(novtable) BGSBendableSpline :
		public TESBoundObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSBendableSpline };
		static constexpr auto VTABLE{ VTABLE::BGSBendableSpline };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kBNDS };

		struct SplineData_Untilv130
		{
		public:
			// members
			float         numTiles;   // 00
			std::uint16_t numSlices;  // 04
			std::uint16_t flags;      // 06
			NiColor       color;      // 08
		};
		static_assert(sizeof(SplineData_Untilv130) == 0x14);

		struct SplineData :
			public SplineData_Untilv130  // 00
		{
		public:
			// members
			float windSensibility;  // 14
			float flexibility;      // 18
		};
		static_assert(sizeof(SplineData) == 0x1C);

		// members
		SplineData     data;        // 68
		BGSTextureSet* textureSet;  // 88
	};
	static_assert(sizeof(BGSBendableSpline) == 0x90);

	class __declspec(novtable) TESSoulGem :
		public TESObjectMISC  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::TESSoulGem };
		static constexpr auto VTABLE{ VTABLE::TESSoulGem };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSLGM };

		// members
		TESSoulGem* linkedSoulGem;  // 168
		std::int8_t currentSoul;    // 170
		std::int8_t soulCapacity;   // 171
	};
	static_assert(sizeof(TESSoulGem) == 0x178);

	class __declspec(novtable) TESLevItem :
		public TESBoundObject,  // 00
		public TESLeveledList   // 68
	{
	public:
		static constexpr auto RTTI{ RTTI::TESLevItem };
		static constexpr auto VTABLE{ VTABLE::TESLevItem };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLVLI };

		/**
		 * Rolls a_item once at the level of a_actor's NPC and adds what comes out to the actor's inventory, without a message.
		 * Whether anything was added.
		 */
		static bool AddLevItemToActor(TESLevItem* a_item, Actor& a_actor)
		{
			using func_t = decltype(&TESLevItem::AddLevItemToActor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1331946, 2230799) };  // VR: tested
			return func(a_item, a_actor);
		}
	};
	static_assert(sizeof(TESLevItem) == 0x98);

	class __declspec(novtable) TESLevSpell :
		public TESBoundObject,  // 00
		public TESLeveledList   // 68
	{
	public:
		static constexpr auto RTTI{ RTTI::TESLevSpell };
		static constexpr auto VTABLE{ VTABLE::TESLevSpell };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kLVSP };
	};
	static_assert(sizeof(TESLevSpell) == 0x98);

	struct BGSExplosionData
	{
	public:
		// members
		TESObjectLIGH*                                light;                  // 00
		BGSSoundDescriptorForm*                       sound1;                 // 08
		BGSSoundDescriptorForm*                       sound2;                 // 10
		BGSImpactDataSet*                             impactDataSet;          // 18
		TESBoundObject*                               impactPlacedObject;     // 20
		BGSProjectile*                                spawnProjectile;        // 28
		NiPoint3                                      projectileVector;       // 30
		float                                         projectileSpread;       // 3C
		std::uint32_t                                 projectileCount;        // 40
		float                                         force;                  // 44
		float                                         damage;                 // 48
		float                                         innerRadius;            // 4C
		float                                         outerRadius;            // 50
		float                                         imageSpaceRadius;       // 54
		float                                         verticalOffsetMult;     // 58
		std::uint32_t                                 flags;                  // 5C
		REX::EnumSet<SOUND_LEVEL, std::int32_t>       soundLevel;             // 60
		float                                         placedObjectFadeDelay;  // 64
		REX::EnumSet<STAGGER_MAGNITUDE, std::int32_t> staggerMagnitude;       // 68
	};
	static_assert(sizeof(BGSExplosionData) == 0x70);

	class __declspec(novtable) BGSExplosion :
		public TESBoundObject,              // 000
		public TESFullName,                 // 068
		public TESModel,                    // 078
		public TESEnchantableForm,          // 0A8
		public BGSPreloadable,              // 0C0
		public TESImageSpaceModifiableForm  // 0C8
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSExplosion };
		static constexpr auto VTABLE{ VTABLE::BGSExplosion };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kEXPL };

		enum class EXPLOSION_TYPE
		{
			kNormal = 0,
			kChain = 1
		};

		enum class KnockDownMode
		{
			kNever = 0,
			kAlways = 1,
			kFormula = 2,
			kNPC = 3
		};

		// members
		BGSExplosionData data;  // 0D8
	};
	static_assert(sizeof(BGSExplosion) == 0x148);

	struct ADDON_DATA
	{
	public:
		// members
		std::uint16_t masterParticleCap;  // 0
		std::int8_t   flags;              // 2
	};
	static_assert(sizeof(ADDON_DATA) == 0x4);

	class __declspec(novtable) BGSAddonNode :
		public TESBoundObject,       // 00
		public BGSModelMaterialSwap  // 68
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAddonNode };
		static constexpr auto VTABLE{ VTABLE::BGSAddonNode };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kADDN };

		// members
		std::uint32_t           index;               // A8
		BGSSoundDescriptorForm* sound;               // B0
		TESObjectLIGH*          light;               // B8
		ADDON_DATA              data;                // C0
		BSNonReentrantSpinLock  masterParticleLock;  // C4
	};
	static_assert(sizeof(BGSAddonNode) == 0xC8);

	struct OBJ_ARMA
	{
	public:
		// members
		std::int8_t priorities[2];  // 0
		std::int8_t modelRange[2];  // 2
		std::int8_t unused[2];      // 4
		std::int8_t soundValue;     // 6
		float       weaponAdjust;   // 8
	};
	static_assert(sizeof(OBJ_ARMA) == 0xC);

	class __declspec(novtable) TESObjectARMA :
		public TESObject,          // 000
		public TESRaceForm,        // 020
		public BGSBipedObjectForm  // 030
	{
	public:
		static constexpr auto RTTI{ RTTI::TESObjectARMA };
		static constexpr auto VTABLE{ VTABLE::TESObjectARMA };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kARMA };

		// f4sevr-port: SDK GameObjects.cpp:7 — formats a node-name suffix string from
		// this addon's formID, the NPC's sex, and the parent armor's formID.
		// Original signature: bool GetNodeName(char* dest, TESNPC* npc, TESObjectARMO* armor).
		// Buffer must be at least MAX_PATH bytes (260). Defined inline at end of header
		// (after TESNPC + TESObjectARMO are fully visible).
		bool GetNodeName(char* a_dstBuff, std::size_t a_buffSize, TESNPC* a_npc, TESObjectARMO* a_armor);

		/**
		 * The path of the third-person model for a sex.
		 */
		[[nodiscard]] const char* GetBipedModel(SEX a_sex)
		{
			using func_t = decltype(&TESObjectARMA::GetBipedModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(109687, 2198462) };  // VR: tested
			return func(this, a_sex);
		}

		/**
		 * Whether the armor addon is for a race: its own race, one of its additional ones, or the race whose armor
		 * a_race wears. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] bool UseModel(TESRace* a_race)
		{
			using func_t = decltype(&TESObjectARMA::UseModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(976291, 0) };  // VR: checked
			return func(this, a_race);
		}

		// members
		OBJ_ARMA                             data;                     // 040
		BGSModelMaterialSwap                 bipedModel[2];            // 050
		BGSModelMaterialSwap                 bipedModelFacebones[2];   // 0D0
		BGSModelMaterialSwap                 bipedModel1stPerson[2];   // 150
		BGSTextureSet*                       skinTextures[2];          // 1D0
		BGSListForm*                         skinTextureSwapLists[2];  // 1E0
		BSTArray<TESRace*>                   additionalRaces;          // 1F0
		BGSFootstepSet*                      footstepSet;              // 208
		BGSArtObject*                        artObject;                // 210
		BSTHashMap<BSFixedString, NiPoint3>* scaleModifiers[2];        // 218
	};
	static_assert(sizeof(TESObjectARMA) == 0x228);

	class __declspec(novtable) BGSArtObject :
		public TESBoundObject,       // 00
		public BGSKeywordForm,       // 68
		public BGSModelMaterialSwap  // 88
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSArtObject };
		static constexpr auto VTABLE{ VTABLE::BGSArtObject };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kARTO };

		enum class ArtType
		{
			kMagicCastingArt = 0x0,
			kMagicHitEffect = 0x1,
			kMagicEnchantEffect = 0x2,
			kTotal = 0x3
		};

		struct Data
		{
		public:
			// members
			REX::EnumSet<ArtType, std::int32_t> artType;  // 0
		};
		static_assert(sizeof(Data) == 0x4);

		// members
		Data data;  // C8
	};
	static_assert(sizeof(BGSArtObject) == 0xD0);

	struct BGSDualCastDataDEF
	{
	public:
		// members
		BGSProjectile*    projectile;     // 00
		BGSExplosion*     explosion;      // 08
		TESEffectShader*  effectShader;   // 10
		BGSArtObject*     hitEffectArt;   // 18
		BGSImpactDataSet* impactDataSet;  // 20
		std::uint32_t     flags;          // 28
	};
	static_assert(sizeof(BGSDualCastDataDEF) == 0x30);

	class __declspec(novtable) BGSDualCastData :
		public TESBoundObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSDualCastData };
		static constexpr auto VTABLE{ VTABLE::BGSDualCastData };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kDUAL };

		// members
		BGSDualCastDataDEF data;  // 68
	};
	static_assert(sizeof(BGSDualCastData) == 0x98);

	/**
	 * A BSFadeNode of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSStaticCollection::RootFacade :
		public BSFadeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSStaticCollection__RootFacade };
		static constexpr auto VTABLE{ VTABLE::BGSStaticCollection__RootFacade };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BGSStaticCollection__RootFacade };

		// members
#if !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk1C0[0x10];  // 1C0 (VR 200)
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BGSStaticCollection::RootFacade) == 0x210);
#elif !defined(ENABLE_FALLOUT_VR)
	static_assert(sizeof(BGSStaticCollection::RootFacade) == 0x1D0);
#endif

	class Projectile;

	/**
	 * A weapon was fired by anybody. TESObjectWEAP::Fire sends it after the projectiles are made; a sink is added with
	 * TESObjectWEAP::RegisterWeaponFiredEvent.
	 */
	struct WeaponFiredEvent
	{
	public:
		// members
		const BGSObjectInstanceT<TESObjectWEAP>*                      weapon;       // 00 - the form and its instance data, as Fire was given them
		NiPointer<TESObjectREFR>                                      shooter;      // 08
		const BSTArray<NiPointer<Projectile>, BSScrapArrayAllocator>* projectiles;  // 10 - what was shot, only for the time of the call
	};
	static_assert(sizeof(WeaponFiredEvent) == 0x18);
}
