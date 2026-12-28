#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/TESObjectREFRs.h"

namespace RE
{
	class BGSInventoryItem;

	namespace InventoryInterface
	{
		struct CountChangedEvent
		{
		public:
			// members
			std::uint32_t inventoryOwnerID;  // 00
			std::uint32_t itemID;            // 04
			std::int32_t  newCount;          // 08
			std::int32_t  oldCount;          // 0C
		};
		static_assert(sizeof(CountChangedEvent) == 0x10);

		struct FavoriteChangedEvent
		{
		public:
			~FavoriteChangedEvent() noexcept {}  // intentional

			// members
			BGSInventoryItem* itemAffected;  // 0
		};
		static_assert(sizeof(FavoriteChangedEvent) == 0x8);

		struct Handle
		{
		public:
			~Handle() noexcept {}  // intentional

			/**
			 * Makes this the handle of item a_index of a_owner's inventory list, or -1 for an a_index of -1. The inventory interface
			 * counts who holds an item's handle, under its critical section.
			 */
			void ConstructHandle(const ObjectRefHandle& a_owner, std::uint32_t a_index)
			{
				using func_t = decltype(&Handle::ConstructHandle);
				static REL::Relocation<func_t> func{ REL::RelocationID(948534, 2194008) };  // VR: tested
				return func(this, a_owner, a_index);
			}

			// members
			std::uint32_t id;  // 0
		};
		static_assert(sizeof(Handle) == 0x4);
	}

	// An item stack of an inventory updated.
	namespace BGSInventoryItemEvent
	{
		struct Event
		{
		public:
			// members
			ObjectRefHandle            owner;  // 00
			InventoryInterface::Handle item;   // 04
		};
		static_assert(sizeof(Event) == 0x8);

		[[nodiscard]] inline BSTEventSource<Event>* GetEventSource()
		{
			using func_t = decltype(&BGSInventoryItemEvent::GetEventSource);
			static REL::Relocation<func_t> func{ REL::RelocationID(1364360, 2194144) };  // VR: tested
			return func();
		}

		inline void RegisterSink(BSTEventSink<Event>* a_sink)
		{
			using func_t = decltype(&RegisterSink);
			static REL::Relocation<func_t> func{ REL::RelocationID(89731, 2194129) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterSink(BSTEventSink<Event>* a_sink)
		{
			using func_t = decltype(&UnregisterSink);
			static REL::Relocation<func_t> func{ REL::RelocationID(1405777, 2194130) };  // VR: tested
			return func(a_sink);
		}
	}

	class BGSInventoryInterface :
		BSTSingletonSDM<BGSInventoryInterface>,                   // 00
		BSTEventSource<InventoryInterface::CountChangedEvent>,    // 08
		BSTEventSource<InventoryInterface::FavoriteChangedEvent>  // 60
	{
	public:
		struct Agent
		{
		public:
			// members
			std::uint32_t   handleID;   // 0
			ObjectRefHandle itemOwner;  // 4
			std::uint16_t   listIndex;  // 8
			std::uint16_t   refCount;   // A
		};
		static_assert(sizeof(Agent) == 0xC);

		// A stack as the equip code reads it.
		struct EquippedItemData
		{
		public:
			// members
			BGSObjectInstance item{ nullptr, nullptr };   // 00
			std::uint32_t     count{ 0 };                 // 10
			std::uint32_t     equipSlots{ 0 };            // 14 - the bits of Stack::Flag::kSlotMask
			bool              equipStateLocked{ false };  // 18
			bool              shouldEquip{ false };       // 19
		};
		static_assert(sizeof(EquippedItemData) == 0x20);

		[[nodiscard]] static BGSInventoryInterface* GetSingleton()
		{
			static REL::Relocation<BGSInventoryInterface**> singleton{ REL::RelocationID(501899, 2689299, 501899, 4796586) };
			return *singleton;
		}

		// BGSInventoryItem::MergeStacks of the handle's item. True when it has fewer stacks for it.
		bool ForceMergeStacks(const std::uint32_t& a_handleID)
		{
			using func_t = decltype(&BGSInventoryInterface::ForceMergeStacks);
			static REL::Relocation<func_t> func{ REL::RelocationID(1356509, 2194032) };  // VR: tested
			return func(this, a_handleID);
		}

		// Fills a_data from a stack, equipped or not; leaves it as it is for an unknown handle.
		void GetEquippedItemData(const std::uint32_t& a_handleID, std::uint32_t a_stackID, EquippedItemData& a_data) const
		{
			using func_t = decltype(&BGSInventoryInterface::GetEquippedItemData);
			static REL::Relocation<func_t> func{ REL::RelocationID(786764, 2194025) };  // VR: tested
			return func(this, a_handleID, a_stackID, a_data);
		}

		[[nodiscard]] const BGSInventoryItem* RequestInventoryItem(const std::uint32_t& a_handleID) const
		{
			using func_t = decltype(&BGSInventoryInterface::RequestInventoryItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1200959, 2194009) };
			return func(this, a_handleID);
		}

		/**
		 * Keeps agentArray in step with a removed stack, under the agents' lock: drops the agent of (a_owner,
		 * a_removedIndex) and gives the agent of (a_owner, a_lastIndex) the list index a_removedIndex.
		 */
		void HandleItemRemoval(const ObjectRefHandle& a_owner, std::uint32_t a_removedIndex, std::uint32_t a_lastIndex)
		{
			using func_t = decltype(&BGSInventoryInterface::HandleItemRemoval);
			static REL::Relocation<func_t> func{ REL::RelocationID(199722, 2194034) };  // VR: checked
			return func(this, a_owner, a_removedIndex, a_lastIndex);
		}

		/**
		 * BGSInventoryItem::GetStealValue of the item: what a_count of it are worth to who owns a_container, an actor himself. 0 for a
		 * handle without an item.
		 */
		[[nodiscard]] std::int32_t GetStealValue(const InventoryInterface::Handle& a_handle, std::uint32_t a_stackID, TESObjectREFR* a_container, std::int32_t a_count, bool a_countUnowned)
		{
			using func_t = decltype(&BGSInventoryInterface::GetStealValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(641537, 2194019) };  // VR: checked
			return func(this, a_handle, a_stackID, a_container, a_count, a_countUnowned);
		}

		/**
		 * Marks the stack as one the player had in hand, which takes the mark of a new item from it.
		 */
		void SetPlayerHasTakenStack(const InventoryInterface::Handle& a_handle, std::uint32_t a_stackID)
		{
			using func_t = decltype(&BGSInventoryInterface::SetPlayerHasTakenStack);
			static REL::Relocation<func_t> func{ REL::VariantID(95528, 2194023, 0x1ABAD0) };  // VR: checked
			return func(this, a_handle, a_stackID);
		}

		// members
		BSTArray<Agent> agentArray;  // B8
	};
	static_assert(sizeof(BGSInventoryInterface) == 0xD0);
}
