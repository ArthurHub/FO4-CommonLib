#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/SCRIPT_OUTPUT.h"

namespace RE
{
	class TESGlobal;
	class TESObjectREFR;

	struct ConditionCheckParams;

	enum class SCRIPT_OUTPUT;

	enum class CONDITIONITEMOBJECT : unsigned
	{
		kSelf,
		kTarget,
		kRef,
		kCombatTarget,
		kLinkedRef,
		kQuestAlias,
		kPackData,
		kEventData,
		kCommandTarget,
		kEventCameraRef,
		kMyKiller
	};

	enum class ENUM_COMPARISON_CONDITION : std::uint8_t
	{
		kEqual,
		kNotEqual,
		kGreaterThan,
		kGreaterThanEqual,
		kLessThan,
		kLessThanEqual
	};

	struct FUNCTION_DATA
	{
	public:
		// members
		REX::EnumSet<SCRIPT_OUTPUT, std::uint16_t> function;  // 00
		void*                                      param[2];  // 08
	};
	static_assert(sizeof(FUNCTION_DATA) == 0x18);

	struct CONDITION_ITEM_DATA
	{
	public:
		// members
		union
		{
			TESGlobal* global;
			float      value;
		};                                                                         // 00
		ObjectRefHandle                                 runOnRef;                  // 08
		std::uint32_t                                   dataID;                    // 0C
		FUNCTION_DATA                                   functionData;              // 10
		std::uint8_t                                    compareOr: 1;              // 28:0
		std::uint8_t                                    aliasParams: 1;            // 28:1
		std::uint8_t                                    valueIsGlobal: 1;          // 28:2
		std::uint8_t                                    packDataParams: 1;         // 28:3
		std::uint8_t                                    swapsSubjectAndTarget: 1;  // 28:4
		ENUM_COMPARISON_CONDITION                       condition: 3;              // 28:5
		REX::EnumSet<CONDITIONITEMOBJECT, std::uint8_t> object;                    // 29
	};
	static_assert(sizeof(CONDITION_ITEM_DATA) == 0x30);

	class TESConditionItem
	{
	public:
		[[nodiscard]] float GetComparisonValue()
		{
			using func_t = decltype(&TESConditionItem::GetComparisonValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1373349, 2212007) };
			return func(this);
		}

		[[nodiscard]] bool IsTrue(TESObjectREFR* a_actionRef, TESObjectREFR* a_targetRef)
		{
			using func_t = bool (TESConditionItem::*)(TESObjectREFR*, TESObjectREFR*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1453240, 2212008) };
			return func(this, a_actionRef, a_targetRef);
		}

		// The item for the references and scope that a_params names.
		[[nodiscard]] bool IsTrue(ConditionCheckParams& a_params)
		{
			using func_t = bool (TESConditionItem::*)(ConditionCheckParams&);
			static REL::Relocation<func_t> func{ REL::RelocationID(43452, 2212009) };  // VR: verified
			return func(this, a_params);
		}

		// members
		TESConditionItem*   next;  // 00
		CONDITION_ITEM_DATA data;  // 08
	};
	static_assert(sizeof(TESConditionItem) == 0x38);

	class TESCondition
	{
	public:
		[[nodiscard]] explicit operator bool() const noexcept { return head != nullptr; }

		[[nodiscard]] bool operator()(TESObjectREFR* a_actionRef, TESObjectREFR* a_targetRef) const
		{
			return IsTrue(a_actionRef, a_targetRef);
		}

		[[nodiscard]] bool IsTrue(TESObjectREFR* a_actionRef, TESObjectREFR* a_targetRef) const
		{
			using func_t = decltype(&TESCondition::IsTrue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1275731, 2211989) };
			return func(this, a_actionRef, a_targetRef);
		}

		[[nodiscard]] bool IsTrueForAllButFunction(ConditionCheckParams& a_paramData, SCRIPT_OUTPUT a_function) const
		{
			using func_t = decltype(&TESCondition::IsTrueForAllButFunction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1182457, 2211991) };  // VR: tested
			return func(this, a_paramData, a_function);
		}

		// Frees every item and leaves the condition empty (always true).
		void ClearAllConditionItems()
		{
			using func_t = decltype(&TESCondition::ClearAllConditionItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(757713, 2211988) };  // VR: tested
			return func(this);
		}

		/**
		 * Compares two numbers as a condition does.
		 */
		[[nodiscard]] static bool CheckValue(ENUM_COMPARISON_CONDITION a_comparison, float a_left, float a_right)
		{
			// the code compares the whole register, and the enum has one byte
			using func_t = bool (*)(std::uint32_t, float, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(650626, 2211992) };  // VR: checked
			return func(std::to_underlying(a_comparison), a_left, a_right);
		}

		/**
		 * Whether the whole list of conditions holds. The items are joined by AND, and by OR where an item says so.
		 * The engine's name is IsTrue; this one is ours, to keep it apart from the overload above.
		 */
		[[nodiscard]] bool IsTrueFor(ConditionCheckParams& a_params)
		{
			using func_t = decltype(&TESCondition::IsTrueFor);
			static REL::Relocation<func_t> func{ REL::RelocationID(743921, 2211990) };  // VR: checked
			return func(this, a_params);
		}

		// members
		TESConditionItem* head;  // 0
	};
	static_assert(sizeof(TESCondition) == 0x8);
}
