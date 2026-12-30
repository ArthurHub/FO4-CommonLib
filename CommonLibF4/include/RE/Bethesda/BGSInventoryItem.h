#pragma once

#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace BGSMod
	{
		namespace Attachment
		{
			class Mod;
		}
	}

	class AlchemyItem;
	class BGSEquipSlot;
	class BGSKeyword;
	class BGSKeywordForm;
	class BGSLoadFormBuffer;
	class BGSSaveFormBuffer;
	class EnchantmentItem;
	class TESForm;
	class TESBoundObject;
	class TESObjectREFR;
	struct CompletelyRemoveWornFunctor;
	struct FindEquippedExtraDataFunctor;
	struct GetCurrentWeaponHealthPctFunctor;
	struct UnequipObjectFunctor;

	class BGSInventoryItem
	{
	public:
		class __declspec(novtable) Stack :
			public BSIntrusiveRefCounted  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__Stack };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__Stack };

			enum class Flag
			{
				kSlotIndex1 = 1 << 0,
				kSlotIndex2 = 1 << 1,
				kSlotIndex3 = 1 << 2,
				kEquipStateLocked = 1 << 3,
				kInvShouldEquip = 1 << 4,
				kTemporary = 1 << 5,
				kSlotMask = kSlotIndex1 | kSlotIndex2 | kSlotIndex3
			};

			virtual ~Stack();  // 00

			[[nodiscard]] std::uint32_t GetCount() const noexcept { return count; }
			[[nodiscard]] bool          IsEquipped() const noexcept { return flags.any(Flag::kSlotMask); }

			/**
			 * Copies this stack and the ones after it into a_copy: new stacks with the same count and flags, each sharing
			 * the extra data list of the one it copies.
			 */
			void MakeDeepCopy(BSTSmartPointer<Stack>& a_copy) const
			{
				using func_t = decltype(&Stack::MakeDeepCopy);
				static REL::Relocation<func_t> func{ REL::RelocationID(709198, 2194054) };  // VR: verified
				return func(this, a_copy);
			}

			/**
			 * Whether a quest alias holding the stack has a_keyword (ExtraDataList::HasKeyWordOnAlias), else whether
			 * a_keywordForm has it for the stack's instance data; a null a_keywordForm asks the aliases alone. The stack
			 * must have its extra data list.
			 */
			[[nodiscard]] bool HasKeyword(BGSKeyword* a_keyword, BGSKeywordForm* a_keywordForm) const
			{
				using func_t = decltype(&Stack::HasKeyword);
				static REL::Relocation<func_t> func{ REL::RelocationID(1385696, 2194057) };  // VR: tested
				return func(this, a_keyword, a_keywordForm);
			}

			/**
			 * Whether a menu shows a_other as one with this stack: the same flags apart from the equip slots and
			 * kInvShouldEquip, and extra data in which ExtraDataList::CompareListForUI finds no difference.
			 */
			[[nodiscard]] bool IsUIEqual(const Stack& a_other) const
			{
				using func_t = decltype(&Stack::IsUIEqual);
				static REL::Relocation<func_t> func{ REL::RelocationID(1213434, 2194056) };  // VR: tested
				return func(this, a_other);
			}

			/**
			 * Writes the stack to a save: its extra data (ExtraDataList::SaveGame), its count (4 bytes) and flags (2 bytes).
			 */
			void SaveGame(BGSSaveFormBuffer* a_buffer) const
			{
				using func_t = decltype(&Stack::SaveGame);
				static REL::Relocation<func_t> func{ REL::RelocationID(149217, 2194058) };  // VR: tested
				return func(this, a_buffer);
			}

			/**
			 * The stack's first load step: runs ExtraDataList::InitLoadGame on its extra data. Nothing in the game calls it
			 * directly (BGSInventoryItem::InitLoadGame has the same step inlined).
			 */
			void InitLoadGame(BGSLoadFormBuffer* a_buffer)
			{
				using func_t = decltype(&Stack::InitLoadGame);
				static REL::Relocation<func_t> func{ REL::VariantID(919557, 2194060, 0x1ADC10) };  // VR: tested
				return func(this, a_buffer);
			}

			// members
			BSTSmartPointer<Stack>            nextStack;  // 10
			BSTSmartPointer<ExtraDataList>    extra;      // 18
			std::uint32_t                     count;      // 20
			REX::EnumSet<Flag, std::uint16_t> flags;      // 24
		};
		static_assert(sizeof(Stack) == 0x28);

		class __declspec(novtable) StackDataCompareFunctor
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__StackDataCompareFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__StackDataCompareFunctor };

			// add
			virtual bool CompareData(const BGSInventoryItem::Stack& a_stack) = 0;  // 00
			virtual bool UseDefaultStackIfNoMatch() const { return false; }        // 01
		};
		static_assert(sizeof(StackDataCompareFunctor) == 0x8);

		class alignas(0x08) CheckStackIDFunctor :
			public StackDataCompareFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__CheckStackIDFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__CheckStackIDFunctor };

			CheckStackIDFunctor(std::uint32_t a_targetIndex) noexcept :
				targetIndex(a_targetIndex)
			{}

			// override (StackDataCompareFunctor)
			bool CompareData(const BGSInventoryItem::Stack&) override { return targetIndex-- == 0; }  // 00

			// members
			std::uint32_t targetIndex;  // 08
		};
		static_assert(sizeof(CheckStackIDFunctor) == 0x10);

		// Matches the stack with this very extra data list.
		class __declspec(novtable) CheckExtraDataFunctor :
			public StackDataCompareFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__CheckExtraDataFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__CheckExtraDataFunctor };

			explicit CheckExtraDataFunctor(const ExtraDataList* a_extra) :
				extra(a_extra)
			{
				stl::emplace_vtable(this);
			}

			// override (StackDataCompareFunctor)
			bool CompareData(const BGSInventoryItem::Stack&) override;  // 00

			// members
			const ExtraDataList* extra;  // 08
		};
		static_assert(sizeof(CheckExtraDataFunctor) == 0x10);

		// Matches an equipped stack.
		class __declspec(novtable) FindEquippedStackFunctor :
			public StackDataCompareFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__FindEquippedStackFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__FindEquippedStackFunctor };

			FindEquippedStackFunctor()
			{
				stl::emplace_vtable(this);
			}

			// override (StackDataCompareFunctor)
			bool CompareData(const BGSInventoryItem::Stack&) override;  // 00
		};
		static_assert(sizeof(FindEquippedStackFunctor) == 0x8);

		// Matches a stack that has extra data of a type. Every stack must have a list.
		class __declspec(novtable) HasExtraDataFunctor :
			public StackDataCompareFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__HasExtraDataFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__HasExtraDataFunctor };

			explicit HasExtraDataFunctor(EXTRA_DATA_TYPE a_type) :
				type(a_type)
			{
				stl::emplace_vtable(this);
			}

			// override (StackDataCompareFunctor)
			bool CompareData(const BGSInventoryItem::Stack&) override;  // 00

			// members
			REX::EnumSet<EXTRA_DATA_TYPE, std::uint8_t> type;  // 08
		};
		static_assert(sizeof(HasExtraDataFunctor) == 0x10);

		// Matches another stack that a menu shows as one with this one.
		class __declspec(novtable) IsUIEquivalentStackFunctor :
			public StackDataCompareFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__IsUIEquivalentStackFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__IsUIEquivalentStackFunctor };

			explicit IsUIEquivalentStackFunctor(Stack* a_stack) :
				stack(a_stack)
			{
				stl::emplace_vtable(this);
			}

			// override (StackDataCompareFunctor)
			bool CompareData(const BGSInventoryItem::Stack&) override;  // 00

			// members
			BSTSmartPointer<Stack> stack;  // 08
		};
		static_assert(sizeof(IsUIEquivalentStackFunctor) == 0x10);

		class __declspec(novtable) alignas(0x08) StackDataWriteFunctor
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__StackDataWriteFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__StackDataWriteFunctor };

			// add
			virtual void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) = 0;  // 01

			/**
			 * Runs WriteDataImpl inside the engine's global lock for stack writes, as WriteStackData does.
			 */
			void WriteData(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack)
			{
				using func_t = decltype(&StackDataWriteFunctor::WriteData);
				static REL::Relocation<func_t> func{ REL::RelocationID(1170479, 2194116) };  // VR: tested
				return func(this, a_baseObj, a_stack);
			}

			// members
			bool shouldSplitStacks{ true };              // 08
			bool transferEquippedToSplitStack{ false };  // 09
		};
		static_assert(sizeof(StackDataWriteFunctor) == 0x10);

		// What ForEachStack(GetEquippedStackFunctor&) fills in, as GetEquippedStackID builds it. It has no vtable.
		struct GetEquippedStackFunctor
		{
		public:
			// members
			Stack*              stack{ nullptr };   // 00 - out: the first equipped stack, null for none
			std::uint16_t       stackIndex{ 0 };    // 08 - out: the stacks before it
			TESBoundObject*     object{ nullptr };  // 10 - in: the item's object, for the slot's index
			const BGSEquipSlot* slot{ nullptr };    // 18 - in: only a stack equipped in this slot; null for any
		};
		static_assert(sizeof(GetEquippedStackFunctor) == 0x20);

		class __declspec(novtable) ModifyModDataFunctor :
			public StackDataWriteFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__ModifyModDataFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__ModifyModDataFunctor };

			ModifyModDataFunctor(BGSMod::Attachment::Mod* a_mod, std::int8_t a_slotIndex, bool a_attach, bool* a_success) :
				mod(a_mod),
				success(a_success),
				slotIndex(a_slotIndex),
				attach(a_attach)
			{
				stl::emplace_vtable(this);
				if (success) {
					*success = true;
				}
			}

			// override (StackDataWriteFunctor)
			void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack&) override;  // 01

			// members
			BGSMod::Attachment::Mod* mod;                   // 10
			TESBoundObject*          foundObj{ nullptr };   // 18
			bool*                    success;               // 20
			const std::int8_t        slotIndex;             // 28
			const bool               attach;                // 29
			bool                     equipLocked{ false };  // 2A
		};
		static_assert(sizeof(ModifyModDataFunctor) == 0x30);

		// Gives a stack a custom name, as the workbench's rename does: makes the stack's ExtraTextDisplayData where it
		// has none, and sets its name unless a message or a quest names it. Splits the stack off where it has more than one.
		// VR: tested (vtable 0x2D51FC8, WriteDataImpl 0x1B0210 reads name at +0x10 as flat 1.10.163's does)
		class __declspec(novtable) WriteTextExtra :
			public StackDataWriteFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__WriteTextExtra };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__WriteTextExtra };

			explicit WriteTextExtra(const char* a_name) :
				name(a_name)
			{
				stl::emplace_vtable(this);
			}

			// override (StackDataWriteFunctor)
			void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack&) override;  // 00

			// members
			const char* name;  // 10
		};
		static_assert(sizeof(WriteTextExtra) == 0x18);

		// Clears the flags of the equip slots and the lock, without unequipping.
		class __declspec(novtable) ClearEquipFlagsFunctor :
			public StackDataWriteFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__ClearEquipFlagsFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__ClearEquipFlagsFunctor };

			ClearEquipFlagsFunctor()
			{
				stl::emplace_vtable(this);
			}

			// override (StackDataWriteFunctor)
			void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack&) override;  // 00
		};
		static_assert(sizeof(ClearEquipFlagsFunctor) == 0x10);

		// Adds to a stack's count, which stops at 0.
		class __declspec(novtable) ModCountFunctor :
			public StackDataWriteFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__ModCountFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__ModCountFunctor };

			explicit ModCountFunctor(std::int32_t a_count) :
				count(a_count)
			{
				stl::emplace_vtable(this);
			}

			// override (StackDataWriteFunctor)
			void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack&) override;  // 00

			// members
			std::int32_t count;  // 10 - after a write, the change applied: unchanged, or -(the stack's count) where it had too few
		};
		static_assert(sizeof(ModCountFunctor) == 0x18);

		// Sets or clears a flag of Stack::Flag, named by its bit's number: 3 for kEquipStateLocked.
		class __declspec(novtable) SetFlagFunctor :
			public StackDataWriteFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__SetFlagFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__SetFlagFunctor };

			SetFlagFunctor(std::uint32_t a_flagIndex, bool a_setFlag) :
				flagIndex(a_flagIndex),
				setFlag(a_setFlag)
			{
				stl::emplace_vtable(this);
			}

			// override (StackDataWriteFunctor)
			void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack&) override;  // 00

			// members
			std::uint32_t flagIndex;  // 10
			bool          setFlag;    // 14
		};
		static_assert(sizeof(SetFlagFunctor) == 0x18);

		// Sets a stack's health, as ExtraDataList::SetHealthPercent does.
		class __declspec(novtable) SetHealthFunctor :
			public StackDataWriteFunctor  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSInventoryItem__SetHealthFunctor };
			static constexpr auto VTABLE{ VTABLE::BGSInventoryItem__SetHealthFunctor };

			explicit SetHealthFunctor(float a_health) :
				health(a_health)
			{
				stl::emplace_vtable(this);
			}

			// override (StackDataWriteFunctor)
			void WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack&) override;  // 00

			// members
			float health;  // 10
		};
		static_assert(sizeof(SetHealthFunctor) == 0x18);

		bool FindAndWriteStackData(StackDataCompareFunctor& a_compareFunc, StackDataWriteFunctor& a_writeFunc, bool a_manualMerge, const ObjectRefHandle& a_owner)
		{
			using func_t = decltype(&BGSInventoryItem::FindAndWriteStackData);
			static REL::Relocation<func_t> func{ REL::RelocationID(770140, 2194123) };
			return func(this, a_compareFunc, a_writeFunc, a_manualMerge, a_owner);
		}

		/**
		 * The favorites slot of a stack; for a_stackID -1 the first stack's that has one. -2 when none is a favorite.
		 */
		[[nodiscard]] std::int8_t GetQuickkeyIndex(std::uint32_t a_stackID)
		{
			using func_t = decltype(&BGSInventoryItem::GetQuickkeyIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1003632, 2194095) };  // VR: tested
			return func(this, a_stackID);
		}

		/**
		 * This thread's scratch item: one item with an empty extra data list, made on first use and kept.
		 */
		[[nodiscard]] static BGSInventoryItem* GetScratchItem()
		{
			using func_t = decltype(&BGSInventoryItem::GetScratchItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(785366, 2194067) };  // VR: tested
			return func();
		}

		/**
		 * Whether any stack's extra data has the type; takes each list's read lock in turn.
		 */
		[[nodiscard]] bool HasExtra(EXTRA_DATA_TYPE a_type)
		{
			using func_t = decltype(&BGSInventoryItem::HasExtra);
			static REL::Relocation<func_t> func{ REL::RelocationID(1497955, 2194090) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * Whether any stack has the flag whose bit NUMBER is a_flagBit (3 for kEquipStateLocked), not a Stack::Flag mask.
		 */
		[[nodiscard]] bool IsAnyStackFlagged(std::uint32_t a_flagBit)
		{
			using func_t = decltype(&BGSInventoryItem::IsAnyStackFlagged);
			static REL::Relocation<func_t> func{ REL::RelocationID(1491862, 2194106) };  // VR: tested
			return func(this, a_flagBit);
		}

		/**
		 * Poisons the first stack with a_count doses (a SetPoisonFunctor through WriteStackData), merges the stacks and sends the change event.
		 */
		void Poison(AlchemyItem* a_poison, std::uint32_t a_count)
		{
			using func_t = decltype(&BGSInventoryItem::Poison);
			static REL::Relocation<func_t> func{ REL::RelocationID(762504, 2194102) };  // VR: tested
			return func(this, a_poison, a_count);
		}

		[[nodiscard]] std::uint32_t GetCount() const noexcept;

		/**
		 * The stack of an index, null past the last one.
		 */
		[[nodiscard]] Stack* GetStackByID(std::uint32_t a_stackID) const
		{
			auto iter = stackData.get();
			while (iter && a_stackID--) {
				iter = iter->nextStack.get();
			}

			return iter;
		}

		[[nodiscard]] const char* GetDisplayFullName(std::uint32_t a_stackID)
		{
			using func_t = const char* (*)(BGSInventoryItem*, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(277641, 2194079) };
			return func(this, a_stackID);
		}

		// The item's name with this extra data, its object's where the extra data names none.
		[[nodiscard]] const char* GetDisplayFullName(const ExtraDataList& a_extra) const
		{
			using func_t = const char* (*)(const BGSInventoryItem*, const ExtraDataList&);
			static REL::Relocation<func_t> func{ REL::RelocationID(623232, 2194080) };  // VR: verified
			return func(this, a_extra);
		}

		// The index of the equipped stack, -1 for none.
		[[nodiscard]] std::uint32_t GetEquippedStackID() const
		{
			using func_t = decltype(&BGSInventoryItem::GetEquippedStackID);
			static REL::Relocation<func_t> func{ REL::RelocationID(886081, 2194089) };  // VR: tested
			return func(this);
		}

		/**
		* The engine's ForEachStack with GetEquippedStackFunctor: finds the first equipped stack (equipped in a_functor.slot
		* when it names one) and counts the stacks before it. GetEquippedStackID runs it.
		*/
		void ForEachStack(GetEquippedStackFunctor& a_functor) const
		{
			using func_t = void (*)(const BGSInventoryItem*, GetEquippedStackFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(283854, 2227211) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		* The engine's ForEachStack with FindEquippedExtraDataFunctor: the extra of a_functor.type on the first equipped
		* stack, read under its list's lock. An equipped stack always has an extra data list.
		*/
		void ForEachStack(FindEquippedExtraDataFunctor& a_functor) const
		{
			using func_t = void (*)(const BGSInventoryItem*, FindEquippedExtraDataFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1118561, 2194399) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		* The engine's ForEachStack with GetCurrentWeaponHealthPctFunctor: the health of the first stack equipped in
		* a_functor.slot. 1.10.163 and VR only: 1.10.984 and 1.11.x inline it into Actor::GetEquippedItemHealth, so there
		* it does nothing and a_functor.notFound stays 1.
		*/
		void ForEachStack(GetCurrentWeaponHealthPctFunctor& a_functor) const
		{
			if (REL::Module::IsNG()) {
				return;
			}
			using func_t = void (*)(const BGSInventoryItem*, GetCurrentWeaponHealthPctFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(849818, 0) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		* The engine's Unequip with UnequipObjectFunctor: ActorEquipManager::UnequipObject of each slot of each equipped
		* stack from a_functor.actor, then clears the stacks' equip flags and merges the stacks. Actor::UnequipAll runs it.
		* 1.10.163 and VR only: 1.10.984 and 1.11.x inline it into Actor::UnequipAll, so a call there stops with the missing-ID box.
		*/
		void Unequip(UnequipObjectFunctor& a_functor)
		{
			using func_t = void (*)(BGSInventoryItem*, UnequipObjectFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1108706, 0) };  // VR: tested
			return func(this, a_functor);
		}

		/**
		* The engine's Unequip with CompletelyRemoveWornFunctor: a_functor.ref's PostRemoveWornObject for each slot of each
		* equipped stack, then clears the stacks' equip flags and merges the stacks. TESObjectREFR::RemoveAllObjectsWorn runs it.
		* 1.10.163 and VR only: 1.10.984 and 1.11.x inline it into the loop over the inventory, so a call there stops with the
		* missing-ID box.
		*/
		void Unequip(CompletelyRemoveWornFunctor& a_functor)
		{
			using func_t = void (*)(BGSInventoryItem*, CompletelyRemoveWornFunctor&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1555758, 0) };  // VR: tested
			return func(this, a_functor);
		}

		// The stack's own list, null past the last stack.
		[[nodiscard]] ExtraDataList* GetExtraDataAt(std::uint32_t a_stackID) const
		{
			using func_t = decltype(&BGSInventoryItem::GetExtraDataAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(340277, 2194092) };  // VR: verified
			return func(this, a_stackID);
		}

		[[nodiscard]] TBO_InstanceData* GetInstanceData(std::uint32_t a_stackID)
		{
			using func_t = decltype(&BGSInventoryItem::GetInstanceData);
			static REL::Relocation<func_t> func{ REL::RelocationID(491493, 2194072) };
			return func(this, a_stackID);
		}

		[[nodiscard]] std::int32_t GetInventoryValue(std::uint32_t a_stackID, bool a_scale) const
		{
			using func_t = decltype(&BGSInventoryItem::GetInventoryValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(430292, 2194099) };
			return func(this, a_stackID, a_scale);
		}

		// The weight of all its stacks.
		[[nodiscard]] float GetTotalWeight() const
		{
			using func_t = decltype(&BGSInventoryItem::GetTotalWeight);
			static REL::Relocation<func_t> func{ REL::VariantID(571297, 2194074, 0x1AE300) };  // VR: tested
			return func(this);
		}

		// The index of the first stack whose extra data has a_data as instance data, -1 for none.
		[[nodiscard]] std::uint32_t GetInstanceDataStack(const TBO_InstanceData* a_data) const
		{
			using func_t = decltype(&BGSInventoryItem::GetInstanceDataStack);
			static REL::Relocation<func_t> func{ REL::RelocationID(664604, 2194073) };  // VR: verified
			return func(this, a_data);
		}

		std::uint32_t GetStackCount()
		{
			using func_t = decltype(&BGSInventoryItem::GetStackCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(82050, 2194107) };
			return func(this);
		}

		[[nodiscard]] bool IsEquipped(std::uint32_t a_stackID) const
		{
			using func_t = decltype(&BGSInventoryItem::IsEquipped);
			static REL::Relocation<func_t> func{ REL::RelocationID(806787, 2194086) };  // VR: verified
			return func(this, a_stackID);
		}

		/**
		 * Whether one stack, by its index, is a quest's item. False for an index it doesn't have: -1 doesn't ask for any stack
		 * (TESObjectREFR::HasQuestObject looks at all of them).
		 */
		bool IsQuestObject(std::uint32_t a_stackID)
		{
			using func_t = decltype(&BGSInventoryItem::IsQuestObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(823447, 2194076) };
			return func(this, a_stackID);
		}

		// Joins the stacks that a menu shows as one, and drops the empty ones.
		void MergeStacks()
		{
			using func_t = decltype(&BGSInventoryItem::MergeStacks);
			static REL::Relocation<func_t> func{ REL::RelocationID(1132179, 2194109) };  // VR: tested
			return func(this);
		}

		// Lets a_writeFunc write to a stack of the item, or to one copy it splits off it where the functor says so.
		void WriteStackData(BSTSmartPointer<Stack> a_stack, StackDataWriteFunctor& a_writeFunc)
		{
			using func_t = decltype(&BGSInventoryItem::WriteStackData);
			static REL::Relocation<func_t> func{ REL::RelocationID(224388, 2194126) };  // VR: tested
			return func(this, a_stack, a_writeFunc);
		}

		/**
		 * Enchants the first stack with a_enchantment (a SetEnchantmentFunctor through WriteStackData), merges the stacks
		 * and sends the change event.
		 */
		void Enchant(EnchantmentItem* a_enchantment)
		{
			using func_t = decltype(&BGSInventoryItem::Enchant);
			static REL::Relocation<func_t> func{ REL::RelocationID(1014412, 2194103) };  // VR: tested
			return func(this, a_enchantment);
		}

		/**
		 * How many equip slots the stacks hold: each stack's set Stack::Flag slot bits, added up.
		 */
		[[nodiscard]] std::uint32_t GetEquippedCount() const
		{
			using func_t = decltype(&BGSInventoryItem::GetEquippedCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(979200, 2194087) };  // VR: tested
			return func(this);
		}

		/**
		 * Appends the equip slot (BGSEquipType::GetEquipSlot) of each slot bit of each equipped stack to a_slots, and
		 * gives a_slots' size after.
		 */
		std::uint32_t GetEquippedSlots(BSScrapArray<BGSEquipSlot*>& a_slots) const
		{
			using func_t = decltype(&BGSInventoryItem::GetEquippedSlots);
			static REL::Relocation<func_t> func{ REL::VariantID(1152019, 2194088, 0x1AED00) };  // VR: tested
			return func(this, a_slots);
		}

		/**
		 * The owner of the first stack whose extra data names one (ExtraDataList::GetOwner), null when none does.
		 */
		[[nodiscard]] TESForm* GetOwnerForm() const
		{
			using func_t = decltype(&BGSInventoryItem::GetOwnerForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(337265, 2194100) };  // VR: tested
			return func(this);
		}

		/**
		 * The value of the first a_count items, stack by stack, whose stack a_owner owns (or nobody owns, with
		 * a_countUnowned), at the unit value of stack a_stackID; with a_countUnowned, a_count more units are added.
		 */
		[[nodiscard]] std::int32_t GetStealValue(TESForm* a_owner, std::uint32_t a_stackID, std::int32_t a_count, bool a_countUnowned) const
		{
			using func_t = decltype(&BGSInventoryItem::GetStealValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(510049, 2194101) };  // VR: tested
			return func(this, a_owner, a_stackID, a_count, a_countUnowned);
		}

		/**
		 * Lets a_writeFunc write to every stack a_compareFunc matches; nothing when a_writeFunc splits stacks
		 * (shouldSplitStacks). Then merges and sends the change event for a valid a_owner, unless a_manualMerge.
		 */
		void MassWriteStackData(StackDataCompareFunctor& a_compareFunc, StackDataWriteFunctor& a_writeFunc, bool a_manualMerge, const ObjectRefHandle& a_owner)
		{
			using func_t = decltype(&BGSInventoryItem::MassWriteStackData);
			static REL::Relocation<func_t> func{ REL::VariantID(144685, 2194125, 0x1B05E0) };  // VR: tested
			return func(this, a_compareFunc, a_writeFunc, a_manualMerge, a_owner);
		}

		/**
		 * Takes a_count off stack a_stackID (a ModCountFunctor, which stops at 0), then merges and sends the change event
		 * for a valid a_owner, unless a_manualMerge. Gives how many it took: a_count, or the stack's count when it had
		 * fewer; a_count too when no stack has a_stackID (nothing is taken then).
		 */
		std::uint32_t RemoveFromStack(std::uint32_t a_stackID, std::uint32_t a_count, bool a_manualMerge, const ObjectRefHandle& a_owner)
		{
			using func_t = decltype(&BGSInventoryItem::RemoveFromStack);
			static REL::Relocation<func_t> func{ REL::RelocationID(361620, 2194105) };  // VR: tested
			return func(this, a_stackID, a_count, a_manualMerge, a_owner);
		}

		/**
		 * Unlinks a_stack from the item, first handing its equip and favorite state to a stack a menu shows as one with it.
		 * False for a null stack, one the item doesn't have, or its only stack.
		 */
		bool RemoveStack(Stack* a_stack)
		{
			using func_t = decltype(&BGSInventoryItem::RemoveStack);
			static REL::Relocation<func_t> func{ REL::RelocationID(1266839, 2194104) };  // VR: tested
			return func(this, a_stack);
		}

		/**
		 * Sets or clears the slot bit of a_slot (BGSEquipType::GetEquipSlotIndex) and the lock on the stack whose extra
		 * data matches a_extra (the first for null), skipping a locked one unless a_force. Equipping splits what is past
		 * a_count off into a new last stack. Then merges the stacks.
		 */
		void SetEquipState(bool a_equipped, ExtraDataList* a_extra, BGSEquipSlot* a_slot, std::uint32_t a_count, bool a_locked, bool a_force)
		{
			using func_t = decltype(&BGSInventoryItem::SetEquipState);
			static REL::Relocation<func_t> func{ REL::RelocationID(1376573, 2194094) };  // VR: tested
			return func(this, a_equipped, a_extra, a_slot, a_count, a_locked, a_force);
		}

		/**
		 * Sets or clears kEquipStateLocked on the equipped stack (the first stack when none is), merges the stacks and
		 * sends the change event.
		 */
		void SetEquipStateLocked(bool a_locked)
		{
			using func_t = decltype(&BGSInventoryItem::SetEquipStateLocked);
			static REL::Relocation<func_t> func{ REL::RelocationID(513077, 2194093) };  // VR: tested
			return func(this, a_locked);
		}

		/**
		 * Makes stack a_stackID a favorite in quickkey slot a_index (-1 for none); for a_stackID -1 every stack. Then
		 * merges the stacks and sends the change event.
		 */
		void SetQuickkeyIndex(std::uint32_t a_stackID, std::int8_t a_index)
		{
			using func_t = decltype(&BGSInventoryItem::SetQuickkeyIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(1349090, 2194096) };  // VR: tested
			return func(this, a_stackID, a_index);
		}

		/**
		 * Gives a_other this item's object and stacks: the two then share the same stack chain.
		 */
		void ShareWith(BGSInventoryItem& a_other) const
		{
			a_other.object = object;
			a_other.stackData = stackData;
		}

		/**
		 * Takes the favorite off when a stack of the item is one, else makes stack a_stackID a favorite without a
		 * quickkey slot. Then merges the stacks and sends the change event.
		 */
		void ToggleFavorite(std::uint32_t a_stackID)
		{
			using func_t = decltype(&BGSInventoryItem::ToggleFavorite);
			static REL::Relocation<func_t> func{ REL::RelocationID(1508612, 2194097) };  // VR: tested
			return func(this, a_stackID);
		}

		/**
		 * Writes the item to a save: its object's form ID, then its stacks (each as Stack::SaveGame writes it).
		 * BGSInventoryList::SaveGame calls it for each item.
		 */
		void SaveGame(BGSSaveFormBuffer* a_buffer) const
		{
			using func_t = decltype(&BGSInventoryItem::SaveGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(1234736, 2194081) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * Reads what SaveGame wrote: the object by its saved form ID, then the stacks, each made new with its count and
		 * flags. BGSInventoryList::LoadGame calls it for each item.
		 */
		void LoadGame(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&BGSInventoryItem::LoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(343255, 2194082) };  // VR: tested
			return func(this, a_buffer);
		}

		/**
		 * The item's first load step: runs ExtraDataList::InitLoadGame on each stack's extra data
		 * (BGSInventoryList::InitLoadGame calls it for each item).
		 */
		void InitLoadGame(BGSLoadFormBuffer* a_buffer)
		{
			using func_t = decltype(&BGSInventoryItem::InitLoadGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(222749, 2194083) };  // VR: checked
			return func(this, a_buffer);
		}

		/**
		 * The item's last load step: merges its stacks (a jump to MergeStacks).
		 */
		void FinishLoadGame()
		{
			using func_t = decltype(&BGSInventoryItem::FinishLoadGame);
			static REL::Relocation<func_t> func{ REL::VariantID(820395, 2194084, 0x1AEB60) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the player may take the item: a playable object, by its first stack, that no quest alias holds and that isn't
		 * an embedded weapon (kEmbeddedWeapon).
		 */
		[[nodiscard]] bool CanBePickedUp() const
		{
			using func_t = decltype(&BGSInventoryItem::CanBePickedUp);
			static REL::Relocation<func_t> func{ REL::RelocationID(1434670, 2194077) };  // VR: verified
			return func(this);
		}

		/**
		 * The stack with an index, null past the last.
		 */
		[[nodiscard]] Stack* GetStackAt(std::uint32_t a_index)
		{
			using func_t = decltype(&BGSInventoryItem::GetStackAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(1398059, 2194108) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * The number of pieces in all the item's stacks.
		 */
		[[nodiscard]] std::uint32_t SumStackCounts()
		{
			using func_t = decltype(&BGSInventoryItem::SumStackCounts);
			static REL::Relocation<func_t> func{ REL::RelocationID(1196488, 2194071) };  // VR: checked
			return func(this);
		}

		// members
		TESBoundObject*        object;     // 00
		BSTSmartPointer<Stack> stackData;  // 08
	};
	static_assert(sizeof(BGSInventoryItem) == 0x10);

	// What BGSInventoryItem::ForEachStack(FindEquippedExtraDataFunctor&) fills in. It has no vtable.
	struct FindEquippedExtraDataFunctor
	{
	public:
		// members
		BSExtraData*                                extra{ nullptr };  // 00 - out: null when the stack has none of the type
		std::uint32_t                               stackIndex{ 0 };   // 08 - out: the stacks before the equipped one
		REX::EnumSet<EXTRA_DATA_TYPE, std::uint8_t> type;              // 0C - in
	};
	static_assert(sizeof(FindEquippedExtraDataFunctor) == 0x10);

	// What BGSInventoryItem::Unequip(CompletelyRemoveWornFunctor&) takes the item off. It has no vtable.
	struct CompletelyRemoveWornFunctor
	{
	public:
		// members
		TESObjectREFR* ref{ nullptr };  // 00
	};
	static_assert(sizeof(CompletelyRemoveWornFunctor) == 0x8);

	// What BGSInventoryItem::ForEachStack(GetCurrentWeaponHealthPctFunctor&) fills in. It has no vtable.
	struct GetCurrentWeaponHealthPctFunctor
	{
	public:
		// members
		TESBoundObject*     object{ nullptr };  // 00 - in: the item's object, for the slot's index
		const BGSEquipSlot* slot{ nullptr };    // 08 - in
		float               health{ 0.0F };     // 10 - out: 0 to 1, and 1 for a stack with no health
		std::uint32_t       notFound{ 1 };      // 14 - in 1; out 0 once a stack in the slot was found
	};
	static_assert(sizeof(GetCurrentWeaponHealthPctFunctor) == 0x18);

	namespace BGSInventoryItemUtils
	{
		// What one of the object is worth with this extra data.
		[[nodiscard]] inline std::int32_t GetInventoryValue(const TESBoundObject* a_object, const ExtraDataList& a_extra)
		{
			using func_t = decltype(&GetInventoryValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(23543, 2194127) };  // VR: tested
			return func(a_object, a_extra);
		}
	}

	class __declspec(novtable) ApplyChangesFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::__ApplyChangesFunctor };
		static constexpr auto VTABLE{ VTABLE::__ApplyChangesFunctor };

		// override
		virtual void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override  // 01
		{
			using func_t = decltype(&ApplyChangesFunctor::WriteDataImpl);
			static REL::Relocation<func_t> func{ REL::VariantID(1291190, 2223194, 0xB53B70) };
			return func(this, a_baseObj, a_stack);
		}

		// members
		BGSObjectInstanceExtra*        extra;             // 10
		TESBoundObject*                object;            // 18
		const BGSMod::Attachment::Mod* mod;               // 20
		std::uint8_t                   rank;              // 28
		bool                           remove;            // 29
		bool                           excludeTemporary;  // 2A
		std::int8_t                    favoriteIndex;     // 2B
	};
	static_assert(sizeof(ApplyChangesFunctor) == 0x30);

#ifdef ENABLE_FALLOUT_VR
	namespace PowerArmorHelpers
	{
		/**
		 * VR only: the stack functor that removes a stack's kLevelItem extra data, built on the stack by VR's power
		 * armor code. Its VR vtable has no Address Library ID, so the class has no RTTI/VTABLE statics.
		 */
		class __declspec(novtable) RemoveLeveledExtraFunctor :
			public BGSInventoryItem::StackDataWriteFunctor  // 00
		{
		public:
			// override (StackDataWriteFunctor)
			void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00
		};
		static_assert(sizeof(RemoveLeveledExtraFunctor) == 0x10);
	}
#endif
}
