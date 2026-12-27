#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class Actor;
	class BGSKeyword;
	class CombatController;
	class EffectItem;
	class MagicItem;
	class TESObjectREFR;

	/**
	 * A visitor over a caster's magic items. It takes 0x10 bytes on every version, not the 8 declared: a functor a mod derives
	 * from it must leave 08 alone and start it as zero.
	 */
	class __declspec(novtable) MagicItemTraversalFunctor
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicItemTraversalFunctor };
		static constexpr auto VTABLE{ VTABLE::MagicItemTraversalFunctor };

		// add
		virtual ~MagicItemTraversalFunctor();                                 // 00
		virtual BSContainer::ForEachResult operator()(EffectItem* a_effect);  // 01
	};
	static_assert(sizeof(MagicItemTraversalFunctor) == 0x8);

	/**
	 * A MagicItemTraversalFunctor that stops at the first item its own test (slot 02) accepts: slot 01 counts the items
	 * it visits in unk10 and keeps the accepted one's count in unk08 (the same offsets and size on all four runtimes).
	 */
	class __declspec(novtable) MagicItemFindFunctor :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicItemFindFunctor };
		static constexpr auto VTABLE{ VTABLE::MagicItemFindFunctor };

		// add
		virtual bool MatchCondition(EffectItem* a_effectItem);  // 02

		// members
		std::int32_t  matchIndex;    // 08 - of the effect MatchCondition accepted
		std::uint32_t currentIndex;  // 10 - of the effect it is at
		std::uint32_t unk14;         // 14
	};
	static_assert(sizeof(MagicItemFindFunctor) == 0x18);

	/**
	 * A MagicItemTraversalFunctor of the engine's, 0x50 with the same offsets and size on all four runtimes.
	 */
	class __declspec(novtable) CombatMagicItemData :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicItemData };
		static constexpr auto VTABLE{ VTABLE::CombatMagicItemData };

		// members
		std::uint64_t     unk08;             // 08
		const MagicItem*  magicItem;         // 10
		CombatController* combatController;  // 18
		NiPointer<Actor>  attacker;          // 20
		NiPointer<Actor>  target;            // 28
		EffectItem*       bestEffect;        // 30
		float             bestEffectScore;   // 38
		void*             bestEffectData;    // 40 - a CombatMagicEffectData
		float             totalScore;        // 48
		bool              self;              // 4C - the item works on its caster
		bool              concentration;     // 4D
	};
	static_assert(sizeof(CombatMagicItemData) == 0x50);

	/**
	 * A MagicItemTraversalFunctor of the engine's, 0x28 with the same offsets and size on all four runtimes.
	 */
	class __declspec(novtable) CombatMagicItemSkillChecker :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatMagicItemSkillChecker };
		static constexpr auto VTABLE{ VTABLE::CombatMagicItemSkillChecker };

		// members
		std::uint64_t    unk08;      // 08
		Actor*           caster;     // 10
		const MagicItem* magicItem;  // 18
		bool             passed;     // 20 - true when made
	};
	static_assert(sizeof(CombatMagicItemSkillChecker) == 0x28);

	/**
	 * A MagicItemTraversalFunctor of the engine's, 0x28 with the same offsets and size on all four runtimes.
	 */
	class __declspec(novtable) GetCostliestEffectFunctor :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GetCostliestEffectFunctor };
		static constexpr auto VTABLE{ VTABLE::GetCostliestEffectFunctor };

		// members
		std::uint64_t unk08;            // 08
		EffectItem*   costliestEffect;  // 10
		std::int32_t  highestCost;      // 18
		std::int32_t  delivery;         // 1C - only effects delivered like this count; 5 takes all
		bool          areaOnly;         // 20 - only effects with an area count
	};
	static_assert(sizeof(GetCostliestEffectFunctor) == 0x28);

	/**
	 * A MagicItemTraversalFunctor of the engine's, 0x30 with the same offsets and size on all four runtimes. Its fields are not
	 * mapped.
	 */
	class __declspec(novtable) GetMagicItemDescriptionFunctor :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GetMagicItemDescriptionFunctor };
		static constexpr auto VTABLE{ VTABLE::GetMagicItemDescriptionFunctor };

		// members
		std::uint8_t unk08[0x28];  // 08
	};
	static_assert(sizeof(GetMagicItemDescriptionFunctor) == 0x30);

	/**
	 * A MagicItemTraversalFunctor of the engine's, 0x20 with the same offsets and size on all four runtimes.
	 */
	class __declspec(novtable) HealthDamageFunctor :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HealthDamageFunctor };
		static constexpr auto VTABLE{ VTABLE::HealthDamageFunctor };

		// members
		float          totalDamage;  // 08
		TESObjectREFR* caster;       // 10
		TESObjectREFR* target;       // 18
	};
	static_assert(sizeof(HealthDamageFunctor) == 0x20);

	/**
	 * A MagicItemTraversalFunctor that finds the largest area of a magic item's effects, with
	 * the same offsets and size on all four runtimes.
	 */
	class __declspec(novtable) LargestAreaFunctor :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LargestAreaFunctor };
		static constexpr auto VTABLE{ VTABLE::LargestAreaFunctor };

		// members
		std::uint32_t largestArea;  // 08 - slot 01 keeps the largest EffectItem::GetArea of the items
		std::uint32_t pad0C;        // 0C
	};
	static_assert(sizeof(LargestAreaFunctor) == 0x10);

	/**
	 * A MagicItemTraversalFunctor that finds the longest duration of a magic item's effects, with
	 * the same offsets and size on all four runtimes.
	 */
	class __declspec(novtable) LongestDurationFunctor :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LongestDurationFunctor };
		static constexpr auto VTABLE{ VTABLE::LongestDurationFunctor };

		// members
		std::uint32_t longestDuration;  // 08 - slot 01 keeps the longest EffectItem::GetDuration of the items
		std::uint32_t pad0C;            // 0C
	};
	static_assert(sizeof(LongestDurationFunctor) == 0x10);

	/**
	 * A MagicItemTraversalFunctor of the engine's, 0x50 with the same offsets and size on all four runtimes.
	 */
	class __declspec(novtable) MagicItemDataCollector :
		public MagicItemTraversalFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicItemDataCollector };
		static constexpr auto VTABLE{ VTABLE::MagicItemDataCollector };

		// members
		std::uint64_t unk08;                      // 08
		std::uint8_t  projectileEffects[0x18];    // 10 - a BSTArray of the effects with a projectile
		EffectItem*   costliestEffect;            // 28
		std::int32_t  highestCost;                // 30
		EffectItem*   largestAreaEffect;          // 38
		float         highestArea;                // 40
		std::uint32_t flags;                      // 44
		bool          summonsExtraLargeCreature;  // 48
	};
	static_assert(sizeof(MagicItemDataCollector) == 0x50);

	/**
	 * A MagicItemFindFunctor of the engine's.
	 */
	class __declspec(novtable) MagicItemFindKeywordFunctor :
		public MagicItemFindFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MagicItemFindKeywordFunctor };
		static constexpr auto VTABLE{ VTABLE::MagicItemFindKeywordFunctor };

		// members
		const BGSKeyword* keyword;  // 18
	};
	static_assert(sizeof(MagicItemFindKeywordFunctor) == 0x20);

	/**
	 * Finds one effect of a magic item by its address.
	 */
	class __declspec(novtable) FindEqualsFunctor :
		public MagicItemFindFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FindEqualsFunctor };
		static constexpr auto VTABLE{ VTABLE::FindEqualsFunctor };

		// members
		const EffectItem* effect;  // 18 - the one to find
	};
	static_assert(sizeof(FindEqualsFunctor) == 0x20);

	/**
	 * Finds the first effect of a magic item that is delivered in another way than one.
	 */
	class __declspec(novtable) FindNonExcludedDeliveryFunctor :
		public MagicItemFindFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FindNonExcludedDeliveryFunctor };
		static constexpr auto VTABLE{ VTABLE::FindNonExcludedDeliveryFunctor };

		// members
		std::int32_t excludedDelivery;  // 18 - a MagicSystem::Delivery
	};
	static_assert(sizeof(FindNonExcludedDeliveryFunctor) == 0x20);

	/**
	 * A MagicItemFindKeywordFunctor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) FindEffectKeywordOnTargetFunctor :
		public MagicItemFindKeywordFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FindEffectKeywordOnTargetFunctor };
		static constexpr auto VTABLE{ VTABLE::FindEffectKeywordOnTargetFunctor };

		// override (MagicItemFindKeywordFunctor)
		~FindEffectKeywordOnTargetFunctor() override;  // 00

		// members
		std::uint8_t unk20[0x8];  // 20
	};
	static_assert(sizeof(FindEffectKeywordOnTargetFunctor) == 0x28);
}
