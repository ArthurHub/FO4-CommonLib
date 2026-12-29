#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESBoundObjects.h"
#include "RE/Bethesda/TESCondition.h"

namespace RE
{
	class TESFile;

	class EffectItem;

	class ActorValueOwner;
	namespace MagicSystem
	{
		enum class CastingSource;
	}

	class QueuedFile;
	namespace BSScript
	{
		class IVirtualMachine;
	};

	struct EffectItemData
	{
	public:
		// members
		float        magnitude;  // 0
		std::int32_t area;       // 4
		std::int32_t duration;   // 8
	};
	static_assert(sizeof(EffectItemData) == 0xC);

	class EffectItem
	{
	public:
		F4_HEAP_REDEFINE_NEW(EffectItem);

		/**
		 * Makes an effect item on the game's heap through the engine's constructor: the setting, magnitude, duration and
		 * area given, no conditions, rawCost computed from the setting. Free it with Destroy; null when the heap has no room.
		 */
		[[nodiscard]] static EffectItem* Create(EffectSetting* a_effect, float a_magnitude, std::int32_t a_duration, std::int32_t a_area)
		{
			auto* item = malloc<EffectItem>();
			return item ? item->ctor(a_effect, a_magnitude, a_duration, a_area) : nullptr;
		}

		/**
		 * Runs the engine's destructor on an item from Create or the engine's heap (it clears the conditions), then frees it.
		 */
		static void Destroy(EffectItem* a_item)
		{
			if (a_item) {
				a_item->dtor();
				free(a_item);
			}
		}

		void GetDescription(BSStringT<char>* a_buffer, const char* a_beginTagFormat, const char* a_endTagFormat, float a_magnitude, float a_duration)
		{
			using func_t = decltype(&EffectItem::GetDescription);
			static REL::Relocation<func_t> func{ REL::RelocationID(949839, 2189612) };
			return func(this, a_buffer, a_beginTagFormat, a_endTagFormat, a_magnitude, a_duration);
		}

		/**
		* The effect's magicka cost for a_caster.
		*/
		[[nodiscard]] float GetCost(Actor* a_caster) const
		{
			using func_t = decltype(&EffectItem::GetCost);
			static REL::Relocation<func_t> func{ REL::RelocationID(1575288, 2189610) };  // VR: tested
			return func(this, a_caster);
		}

		/**
		 * Sets the magnitude and the cost with it; false for a negative one or an effect without a magnitude.
		 */
		bool SetMagnitude(float a_magnitude)
		{
			using func_t = decltype(&EffectItem::SetMagnitude);
			static REL::Relocation<func_t> func{ REL::VariantID(365771, 2189601, 0x6DE20) };  // VR: verified
			return func(this, a_magnitude);
		}

		/**
		 * Sets the area and the cost with it; false for a negative one or an effect without an area.
		 */
		bool SetArea(std::int32_t a_area)
		{
			using func_t = decltype(&EffectItem::SetArea);
			static REL::Relocation<func_t> func{ REL::VariantID(1415883, 2189603, 0x6DE80) };  // VR: tested
			return func(this, a_area);
		}

		/**
		 * Sets the duration, in seconds, and the cost with it; false for a negative one or an effect without a duration.
		 */
		bool SetDuration(std::int32_t a_duration)
		{
			using func_t = decltype(&EffectItem::SetDuration);
			static REL::Relocation<func_t> func{ REL::VariantID(884031, 2189605, 0x6DEE0) };  // VR: verified
			return func(this, a_duration);
		}

		/**
		 * Works rawCost out again from the effect setting, magnitude, area and duration; to be called after changing them.
		 */
		void RecalculateRawCost()
		{
			using func_t = decltype(&EffectItem::RecalculateRawCost);
			static REL::Relocation<func_t> func{ REL::RelocationID(1202255, 2189613) };  // VR: tested
			return func(this);
		}

		// members
		EffectItemData data;           // 00
		EffectSetting* effectSetting;  // 10
		float          rawCost;        // 18
		TESCondition   conditions;     // 20

	private:
		EffectItem* ctor(EffectSetting* a_effect, float a_magnitude, std::int32_t a_duration, std::int32_t a_area)
		{
			using func_t = decltype(&EffectItem::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1219158, 2189591) };  // VR: tested
			return func(this, a_effect, a_magnitude, a_duration, a_area);
		}

		void dtor()
		{
			using func_t = decltype(&EffectItem::dtor);
			static REL::Relocation<func_t> func{ REL::RelocationID(155056, 2189593) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(EffectItem) == 0x28);

	class __declspec(novtable) MagicItem :
		public TESBoundObject,  // 00
		public TESFullName,     // 68
		public BGSKeywordForm   // 70
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicItem };
		static constexpr auto VTABLE{ VTABLE::MagicItem };
		class PreloadableVisitor;
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kNONE };

		struct SkillUsageData
		{
		public:
			// members
			EffectItem*     effect;     // 00
			ActorValueInfo* skill;      // 08
			float           magnitude;  // 10
			bool            custom;     // 14
		};
		static_assert(sizeof(SkillUsageData) == 0x18);

		class Data
		{
		public:
			// members
			std::int32_t  costOverride;  // 0
			std::uint32_t flags;         // 4
		};
		static_assert(sizeof(Data) == 0x8);

		// add
		virtual MagicSystem::SpellType   GetSpellType() const = 0;                                                                              // 67
		virtual void                     SetCastingType([[maybe_unused]] MagicSystem::CastingType a_castingType) { return; }                    // 68
		virtual MagicSystem::CastingType GetCastingType() const = 0;                                                                            // 69
		virtual void                     SetDelivery([[maybe_unused]] MagicSystem::Delivery a_delivery) { return; }                             // 6A
		virtual MagicSystem::Delivery    GetDelivery() const = 0;                                                                               // 6B
		virtual bool                     IsValidDelivery(MagicSystem::Delivery) { return true; }                                                // 6C
		virtual float                    GetFixedCastDuration() const { return 0.0F; }                                                          // 6D
		virtual float                    GetRange() const { return 0.0F; }                                                                      // 6E
		virtual bool                     IgnoreResistance() const { return false; }                                                             // 6F
		virtual bool                     IgnoreLOS() const { return false; }                                                                    // 70
		virtual bool                     IsFood() const { return false; }                                                                       // 71
		virtual bool                     GetNoAbsorb() const { return false; }                                                                  // 72
		virtual bool                     GetNoDualCastModifications() const { return false; }                                                   // 73
		virtual bool                     GetSkillUsageData([[maybe_unused]] SkillUsageData& a_data) const { return false; }                     // 74
		virtual bool                     IsPoison() const;                                                                                      // 75
		virtual bool                     IsMedicine() const { return false; }                                                                   // 76
		virtual void                     AdjustCost(float&, Actor*) const { return; }                                                           // 77
		virtual float                    GetChargeTime() const { return 0.0F; }                                                                 // 78
		virtual std::uint32_t            GetMaxEffectCount() const { return 0; }                                                                // 79
		virtual ActorValueInfo*          GetAssociatedSkill() const { return nullptr; }                                                         // 7A
		virtual bool                     IsTwoHanded() const { return false; }                                                                  // 7B
		virtual CHUNK_ID                 GetChunkID() = 0;                                                                                      // 7C
		virtual void                     CopyMagicItemData(MagicItem* a_copy) = 0;                                                              // 7D
		virtual void                     LoadMagicItemChunk([[maybe_unused]] TESFile* a_file, [[maybe_unused]] CHUNK_ID a_chunkID) { return; }  // 7E
		virtual void                     LoadChunkDataPostProcess([[maybe_unused]] TESFile* a_file) { return; }                                 // 7F
		virtual Data*                    GetData() = 0;                                                                                         // 81
		virtual const Data*              GetData() const = 0;                                                                                   // 80
		virtual std::size_t              GetDataSize() const = 0;                                                                               // 82
		virtual void                     InitFromChunk(TESFile* a_file) = 0;                                                                    // 83

		// The cost: the record's when it overrides the effects', else the sum of its effects' costs, then the caster's perks
		// (a_caster may be null). Never below 0.
		[[nodiscard]] float GetCost(Actor* a_caster)
		{
			using func_t = decltype(&MagicItem::GetCost);
			static REL::Relocation<func_t> func{ REL::RelocationID(1499699, 2189851) };  // VR: tested
			return func(this, a_caster);
		}

		/**
		 * Loads the models and sounds of the item's effects ahead of its use.
		 */
		void Preload()
		{
			using func_t = decltype(&MagicItem::Preload);
			static REL::Relocation<func_t> func{ REL::RelocationID(68426, 2189833) };  // VR: tested
			return func(this);
		}

		/**
		 * The effect that is loaded now. Null outside LoadEffectItemList.
		 */
		[[nodiscard]] static EffectItem*& GetCurrentLoadEffect()
		{
			static REL::Relocation<EffectItem**> data{ REL::VariantID(902242, 2688964, 0x5931FB0, 4796254) };  // VR: checked
			return *data;
		}

		/**
		 * Reads one effect of a spell, an enchantment or a potion from a plugin's record; a_name is for the error
		 * messages.
		 */
		void LoadEffectItemList(TESFile* a_file, const char* a_name)
		{
			using func_t = decltype(&MagicItem::LoadEffectItemList);
			static REL::Relocation<func_t> func{ REL::VariantID(282300, 2189830, 0x78A30) };  // VR: tested
			return func(this, a_file, a_name);
		}

		/**
		 * The effect with the highest cost, of those a_delivery delivers (5, one past the last, for any) and, with a_areaOnly, that have an
		 * area. The first of equals, null when none fits. Costs are compared as whole numbers.
		 */
		[[nodiscard]] EffectItem* GetCostliestEffect(MagicSystem::Delivery a_delivery, bool a_areaOnly) const
		{
			using func_t = decltype(&MagicItem::GetCostliestEffect);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112524, 2189854) };  // VR: tested
			return func(this, a_delivery, a_areaOnly);
		}

		/**
		 * The largest area of the item's effects, in feet, 0 without one.
		 */
		[[nodiscard]] std::int32_t GetLargestArea() const
		{
			using func_t = decltype(&MagicItem::GetLargestArea);
			static REL::Relocation<func_t> func{ REL::RelocationID(473394, 2189857) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether an effect of the item has an area and isn't barred from using it.
		 */
		[[nodiscard]] bool HasAreaEffect()
		{
			using func_t = decltype(&MagicItem::HasAreaEffect);
			static REL::Relocation<func_t> func{ REL::RelocationID(1353874, 2189847) };  // VR: tested
			return func(this);
		}

		// members
		BSTArray<EffectItem*>                                        listOfEffects;    // 98
		std::int32_t                                                 hostileCount;     // B0
		EffectSetting*                                               avEffectSetting;  // B8
		std::uint32_t                                                preloadCount;     // C0
		BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> preloadedItem;    // C8
	};
	static_assert(sizeof(MagicItem) == 0xD0);

	class __declspec(novtable) EnchantmentItem :
		public MagicItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::EnchantmentItem };
		static constexpr auto VTABLE{ VTABLE::EnchantmentItem };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kENCH };

		class Data :
			public MagicItem::Data  // 00
		{
		public:
			// members
			REX::EnumSet<MagicSystem::CastingType, std::int32_t> castingType;       // 08
			std::int32_t                                         chargeOverride;    // 0C
			REX::EnumSet<MagicSystem::Delivery, std::int32_t>    delivery;          // 10
			REX::EnumSet<MagicSystem::SpellType, std::int32_t>   spellType;         // 14
			float                                                chargeTime;        // 18
			EnchantmentItem*                                     baseEnchantment;   // 20
			BGSListForm*                                         wornRestrictions;  // 28
		};
		static_assert(sizeof(Data) == 0x30);

		// members
		Data data;  // 0D0
	};
	static_assert(sizeof(EnchantmentItem) == 0x100);

	class __declspec(novtable) SpellItem :
		public MagicItem,             // 000
		public BGSEquipType,          // 0D0
		public BGSMenuDisplayObject,  // 0E0
		public TESDescription         // 0F0
	{
	public:
		static constexpr auto RTTI{ RTTI::SpellItem };
		static constexpr auto VTABLE{ VTABLE::SpellItem };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSPEL };

		class Data :
			public MagicItem::Data  // 00
		{
		public:
			// members
			REX::EnumSet<MagicSystem::SpellType, std::int32_t>   spellType;     // 08
			float                                                chargeTime;    // 0C
			REX::EnumSet<MagicSystem::CastingType, std::int32_t> castingType;   // 10
			REX::EnumSet<MagicSystem::Delivery, std::int32_t>    delivery;      // 14
			float                                                castDuration;  // 18
			float                                                range;         // 1C
			BGSPerk*                                             castingPerk;   // 20
		};
		static_assert(sizeof(Data) == 0x28);

		// CHANGED: takes stackID, the calling script's stack, which the game passes with vm to its error report. Calls
		// without it compile as before and pass 0. 1.10.984 and 1.11.x inline it into CastFunctor: no function there.
		bool Cast(TESObjectREFR* caster, TESObjectREFR* target, Actor* anyActor, BSScript::IVirtualMachine* vm, std::uint32_t stackID = 0)
		{
			using func_t = decltype(&SpellItem::Cast);
			static REL::Relocation<func_t> func{ REL::RelocationID(1511987, 0) };  // VR: checked
			return func(this, caster, target, anyActor, vm, stackID);
		}

		// members
		Data data;  // 108
	};
	static_assert(sizeof(SpellItem) == 0x130);

	class __declspec(novtable) ScrollItem :
		public SpellItem,                  // 000
		public BGSModelMaterialSwap,       // 130
		public BGSDestructibleObjectForm,  // 170
		public BGSPickupPutdownSounds,     // 180
		public TESWeightForm,              // 198
		public TESValueForm                // 1A8
	{
	public:
		static constexpr auto RTTI{ RTTI::ScrollItem };
		static constexpr auto VTABLE{ VTABLE::ScrollItem };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kSCRL };
	};
	static_assert(sizeof(ScrollItem) == 0x1B8);

	class __declspec(novtable) IngredientItem :
		public MagicItem,                  // 000
		public BGSModelMaterialSwap,       //0D0
		public TESIcon,                    // 110
		public TESWeightForm,              // 120
		public BGSEquipType,               // 130
		public BGSDestructibleObjectForm,  // 140
		public BGSPickupPutdownSounds,     // 150
		public TESValueForm                // 168
	{
	public:
		static constexpr auto RTTI{ RTTI::IngredientItem };
		static constexpr auto VTABLE{ VTABLE::IngredientItem };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kINGR };

		struct GameData
		{
		public:
			// members
			std::uint16_t knownEffectFlags;  // 0
			std::uint16_t playerUses;        // 2
		};
		static_assert(sizeof(GameData) == 0x4);

		/**
		 * Marks the effect at a_index as known to the player, in the save too.
		 */
		void SetIngredientEffectLearned(std::uint32_t a_index)
		{
			using func_t = decltype(&IngredientItem::SetIngredientEffectLearned);
			static REL::Relocation<func_t> func{ REL::RelocationID(273133, 2189765) };  // VR: tested
			return func(this, a_index);
		}

		// members
		MagicItem::Data data;      // 178
		GameData        gamedata;  // 180
	};
	static_assert(sizeof(IngredientItem) == 0x188);

	class __declspec(novtable) AlchemyItem :
		public MagicItem,                  // 000
		public BGSModelMaterialSwap,       // 0D0
		public TESIcon,                    // 110
		public BGSMessageIcon,             // 120
		public TESWeightForm,              // 138
		public BGSEquipType,               // 148
		public BGSDestructibleObjectForm,  // 158
		public BGSPickupPutdownSounds,     // 168
		public BGSCraftingUseSound,        // 180
		public TESDescription              // 190
	{
	public:
		static constexpr auto RTTI{ RTTI::AlchemyItem };
		static constexpr auto VTABLE{ VTABLE::AlchemyItem };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kALCH };

		// The bits of `data.flags`, as xEdit names the record's (ALCH ENIT).
		enum class AlchemyFlag : std::uint32_t
		{
			kNoAutoCalc = 1 << 0,
			kFoodItem = 1 << 1,
			kMedicine = 1 << 16,
			kPoison = 1 << 17
		};

		class Data :
			public MagicItem::Data  // 00
		{
		public:
			// members
			SpellItem*              addictionItem;     // 08
			float                   addictionChance;   // 10
			BGSSoundDescriptorForm* consumptionSound;  // 18
			BGSLocalizedString      addictionName;     // 20
		};
		static_assert(sizeof(Data) == 0x28);

		// members
		Data    data;         // 1A8
		TESIcon messageIcon;  // 1D0
	};
	static_assert(sizeof(AlchemyItem) == 0x1E0);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) MagicItem::PreloadableVisitor
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicItem__PreloadableVisitor };
		static constexpr auto VTABLE{ VTABLE::MagicItem__PreloadableVisitor };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01
	};
	static_assert(sizeof(MagicItem::PreloadableVisitor) == 0x8);

	namespace MagicUtilities
	{
		/**
		* The actor value casting the item spends.
		*/
		[[nodiscard]] inline const ActorValueInfo* GetAssociatedResource(const MagicItem* a_item, MagicSystem::CastingSource a_source)
		{
			using func_t = decltype(&GetAssociatedResource);
			static REL::Relocation<func_t> func{ REL::RelocationID(153312, 2226466) };  // VR: tested
			return func(a_item, a_source);
		}

		[[nodiscard]] inline bool UsesResourceWhileCharging(const MagicItem* a_item, MagicSystem::CastingSource a_source)
		{
			using func_t = decltype(&UsesResourceWhileCharging);
			static REL::Relocation<func_t> func{ REL::RelocationID(1548990, 2226468) };  // VR: checked
			return func(a_item, a_source);
		}

		[[nodiscard]] inline bool UsesResourceWhileCasting(const MagicItem* a_item, MagicSystem::CastingSource a_source)
		{
			using func_t = decltype(&UsesResourceWhileCasting);
			static REL::Relocation<func_t> func{ REL::RelocationID(45965, 2226469) };  // VR: tested
			return func(a_item, a_source);
		}

		[[nodiscard]] inline bool UsesResourceOnRelease(const MagicItem* a_item, MagicSystem::CastingSource a_source)
		{
			using func_t = decltype(&UsesResourceOnRelease);
			static REL::Relocation<func_t> func{ REL::VariantID(1269169, 2226470, 0xCBA500) };  // VR: tested
			return func(a_item, a_source);
		}
	}

	namespace MagicFormulas
	{
		/**
		* The spell cost after the caster's perks and values.
		*/
		[[nodiscard]] inline float AdjustMagicSpellCost(ActorValueOwner* a_caster, float a_cost, std::int32_t a_skill)
		{
			using func_t = decltype(&AdjustMagicSpellCost);
			static REL::Relocation<func_t> func{ REL::RelocationID(899491, 2209092) };  // VR: tested
			return func(a_caster, a_cost, a_skill);
		}
	}
}
