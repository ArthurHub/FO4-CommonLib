#pragma once

#include "RE/Bethesda/BGSInventoryItem.h"
#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/BSPointerHandle.h"

namespace RE
{
	class AlchemyItem;
	class EnchantmentItem;

	/**
	 * Finds a favorite stack. BGSInventoryItem::ToggleFavorite uses it.
	 */
	class __declspec(novtable) IsFavoriteFunctor :
		public BGSInventoryItem::StackDataCompareFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IsFavoriteFunctor };
		static constexpr auto VTABLE{ VTABLE::IsFavoriteFunctor };

		// override (BGSInventoryItem::StackDataCompareFunctor)
		bool CompareData(const BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		std::uint32_t skip;  // 08 - the stacks to pass over: CompareData counts it down and says no until it is 0
	};
	static_assert(sizeof(IsFavoriteFunctor) == 0x10);

	/**
	 * Copies a stack's equipped flags and its favorite key to another. BGSInventoryItem::RemoveStack uses it.
	 */
	class __declspec(novtable) MatchEquippedAndFavoriteDataFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MatchEquippedAndFavoriteDataFunctor };
		static constexpr auto VTABLE{ VTABLE::MatchEquippedAndFavoriteDataFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		BSTSmartPointer<BGSInventoryItem::Stack> source;  // 10 - its equipped flags and favorite key go to the stack
	};
	static_assert(sizeof(MatchEquippedAndFavoriteDataFunctor) == 0x18);

	/**
	 * Finds the equipped weapon's stack and takes the magic data of a strike from it.
	 * BGSInventoryList::ProcessWeaponStrikeMagic uses it.
	 */
	class __declspec(novtable) ProcessWeaponStrikeMagicFunctor :
		public BGSInventoryItem::StackDataCompareFunctor,  // 00
		public BGSInventoryItem::StackDataWriteFunctor     // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::ProcessWeaponStrikeMagicFunctor };
		static constexpr auto VTABLE{ VTABLE::ProcessWeaponStrikeMagicFunctor };

		// override (BGSInventoryItem::StackDataCompareFunctor)
		bool CompareData(const BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		EnchantmentItem* enchantment;  // 18
		AlchemyItem*     poison;       // 20
	};
	static_assert(sizeof(ProcessWeaponStrikeMagicFunctor) == 0x28);

	/**
	 * Finds the stack whose items came from a given reference (ExtraDataList::GetOriginalReferenceHandle).
	 */
	class __declspec(novtable) RefMatchFunctor :
		public BGSInventoryItem::StackDataCompareFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RefMatchFunctor };
		static constexpr auto VTABLE{ VTABLE::RefMatchFunctor };

		// override (BGSInventoryItem::StackDataCompareFunctor)
		bool CompareData(const BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		ObjectRefHandle reference;  // 08 - matches the stack whose items came from it
	};
	static_assert(sizeof(RefMatchFunctor) == 0x10);

	/**
	 * Removes an extra data from a stack.
	 */
	class __declspec(novtable) RemoveExtraFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RemoveExtraFunctor };
		static constexpr auto VTABLE{ VTABLE::RemoveExtraFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		stl::enumeration<EXTRA_DATA_TYPE, std::uint8_t> type;  // 10 - the extra data to remove
	};
	static_assert(sizeof(RemoveExtraFunctor) == 0x18);

	/**
	 * Clears a stack's favorite mark. It adds no fields.
	 */
	class __declspec(novtable) RemoveFavoriteFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RemoveFavoriteFunctor };
		static constexpr auto VTABLE{ VTABLE::RemoveFavoriteFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00
	};
	static_assert(sizeof(RemoveFavoriteFunctor) == 0x10);

	/**
	 * Takes a quest alias off a stack. BGSInventoryList::RemoveQuestAlias uses it.
	 */
	class __declspec(novtable) RemoveQuestAliasFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RemoveQuestAliasFunctor };
		static constexpr auto VTABLE{ VTABLE::RemoveQuestAliasFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		BGSRefAlias* alias;  // 10 - taken out of the stack's alias data, and its display name with it
	};
	static_assert(sizeof(RemoveQuestAliasFunctor) == 0x18);

	/**
	 * Gives a stack an enchantment. BGSInventoryItem::Enchant uses it.
	 */
	class __declspec(novtable) SetEnchantmentFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SetEnchantmentFunctor };
		static constexpr auto VTABLE{ VTABLE::SetEnchantmentFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		EnchantmentItem* enchantment;  // 10
		std::uint16_t    charge;       // 18 - as SetEnchantmentData takes it: BGSInventoryItem::Enchant passes 0
	};
	static_assert(sizeof(SetEnchantmentFunctor) == 0x20);

	/**
	 * Makes a stack a favorite. BGSInventoryItem::ToggleFavorite and SetQuickkeyIndex use it.
	 */
	class __declspec(novtable) SetFavoriteFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SetFavoriteFunctor };
		static constexpr auto VTABLE{ VTABLE::SetFavoriteFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		std::int8_t quickkeyIndex;  // 10 - -1 for a favorite without a key
	};
	static_assert(sizeof(SetFavoriteFunctor) == 0x18);

	/**
	 * Sets the reference a stack's items came from. BGSInventoryList::SetItemOriginalReference uses it.
	 */
	class __declspec(novtable) SetItemOriginalReferenceFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SetItemOriginalReferenceFunctor };
		static constexpr auto VTABLE{ VTABLE::SetItemOriginalReferenceFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		ObjectRefHandle reference;  // 10
	};
	static_assert(sizeof(SetItemOriginalReferenceFunctor) == 0x18);

	/**
	 * Sets the owner of a stack. BGSInventoryList::SetItemOwnership uses it.
	 */
	class __declspec(novtable) SetItemOwnershipFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SetItemOwnershipFunctor };
		static constexpr auto VTABLE{ VTABLE::SetItemOwnershipFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		TESForm* owner;  // 10 - null clears the ownership
	};
	static_assert(sizeof(SetItemOwnershipFunctor) == 0x18);

	/**
	 * Marks a stack as taken by the player: an extra data flag, 0x20. BGSInventoryInterface::SetPlayerHasTakenStack uses
	 * it. It adds no fields.
	 */
	class __declspec(novtable) SetPlayerHasTakenStackFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SetPlayerHasTakenStackFunctor };
		static constexpr auto VTABLE{ VTABLE::SetPlayerHasTakenStackFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00
	};
	static_assert(sizeof(SetPlayerHasTakenStackFunctor) == 0x10);

	/**
	 * Puts a poison on a stack. BGSInventoryItem::Poison uses it.
	 */
	class __declspec(novtable) SetPoisonFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SetPoisonFunctor };
		static constexpr auto VTABLE{ VTABLE::SetPoisonFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		AlchemyItem*  poison;  // 10
		std::uint32_t count;   // 18 - the doses
	};
	static_assert(sizeof(SetPoisonFunctor) == 0x20);

	/**
	 * Sets the time a stack's light burns on.
	 */
	class __declspec(novtable) SetTimeLeftFunctor :
		public BGSInventoryItem::StackDataWriteFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SetTimeLeftFunctor };
		static constexpr auto VTABLE{ VTABLE::SetTimeLeftFunctor };

		// override (BGSInventoryItem::StackDataWriteFunctor)
		void WriteDataImpl(TESBoundObject& a_baseObj, BGSInventoryItem::Stack& a_stack) override;  // 00

		// members
		float timeLeft;  // 10
	};
	static_assert(sizeof(SetTimeLeftFunctor) == 0x18);

	/**
	 * Adds to the time a stack's light burns on. BGSInventoryList::ModTorchTimer uses it.
	 */
	class __declspec(novtable) ModTimeLeftFunctor :
		public SetTimeLeftFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ModTimeLeftFunctor };
		static constexpr auto VTABLE{ VTABLE::ModTimeLeftFunctor };

		// members
		float delta;  // 18 - added to the stack's time; timeLeft takes the result, which can't go below 0
	};
	static_assert(sizeof(ModTimeLeftFunctor) == 0x20);
}
