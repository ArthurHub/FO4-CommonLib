#pragma once

#include "RE/Bethesda/BSInputEventSingleUser.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/Events.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSConstructibleObject;
	class QueuedFile;
	class BGSComponent;
	class TESBoundObject;

	namespace BGSInventoryListEvent
	{
		struct Event;
	}

	namespace FavoriteMgr_Events
	{
		// A component tagged for search, or no longer. FavoritesManager is its source.
		struct ComponentFavoriteEvent
		{
		public:
			// members
			BGSComponent* component;    // 00
			bool          isFavorited;  // 08
		};
		static_assert(sizeof(ComponentFavoriteEvent) == 0x10);
	}

	namespace InventoryInterface
	{
		struct FavoriteChangedEvent;
		struct Handle;
	}

	class __declspec(novtable) FavoritesManager :
		public BSInputEventSingleUser,                                     // 000
		public BSTEventSink<BGSInventoryListEvent::Event>,                 // 020
		public BSTEventSink<InventoryInterface::FavoriteChangedEvent>,     // 028
		public BSTSingletonSDM<FavoritesManager>,                          // 030
		public BSTEventSource<FavoriteMgr_Events::ComponentFavoriteEvent>  // 038
	{
	public:
		static constexpr auto RTTI{ RTTI::FavoritesManager };
		static constexpr auto VTABLE{ VTABLE::FavoritesManager };

		enum class FAVORITE_SLOT
		{
			kLeft3 = 0,
			kLeft2 = 1,
			kLeft1 = 2,
			kRight1 = 3,
			kRight2 = 4,
			kRight3 = 5,
			kUp3 = 6,
			kUp2 = 7,
			kUp1 = 8,
			kDown1 = 9,
			kDown2 = 10,
			kDown3 = 11
		};

		[[nodiscard]] static FavoritesManager* GetSingleton()
		{
			static REL::Relocation<FavoritesManager**> singleton{ REL::RelocationID(198281, 2694399, 198281, 4801690) };
			return *singleton;
		}

		[[nodiscard]] bool IsComponentFavorite(const TESBoundObject* a_component)
		{
			using func_t = decltype(&FavoritesManager::IsComponentFavorite);
			static REL::Relocation<func_t> func{ REL::RelocationID(352046, 2248752) };
			return func(this, a_component);
		}

		// Equips or uses the item of a favorite slot (a FAVORITE_SLOT), as its key does.
		bool UseQuickkeyItem(std::uint32_t a_quickkeyIndex)
		{
			using func_t = decltype(&FavoritesManager::UseQuickkeyItem);
			static REL::Relocation<func_t> func{ REL::VariantID(303130, 2248744, 0x12F1E10) };  // VR: tested
			return func(this, a_quickkeyIndex);
		}

		// Forgets the loaded ammunition kept for the favorite weapon in the player's hands.
		void ClearCurrentAmmoCount()
		{
			using func_t = decltype(&FavoritesManager::ClearCurrentAmmoCount);
			static REL::Relocation<func_t> func{ REL::VariantID(541959, 2248745, 0x12F2060) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether an object can go on a favorite slot.
		 */
		[[nodiscard]] bool CanFavorite(const TESBoundObject* a_object)
		{
			using func_t = decltype(&FavoritesManager::CanFavorite);
			static REL::Relocation<func_t> func{ REL::RelocationID(223895, 2248743) };  // VR: tested
			return func(this, a_object);
		}

		/**
		 * Puts stacks of the player's a_item on a slot (a FAVORITE_SLOT), in place of what is there; slot -2 takes them off
		 * theirs.
		 */
		void SetQuickkeyItem(InventoryInterface::Handle& a_item, BSTArray<std::uint32_t>& a_stackIDs, std::int32_t a_slot)
		{
			using func_t = decltype(&FavoritesManager::SetQuickkeyItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1405302, 2248747) };  // VR: checked
			return func(this, a_item, a_stackIDs, a_slot);
		}

		/**
		 * Tags a component for search, or takes its tag away.
		 */
		void ToggleComponentFavorite(TESBoundObject* a_component)
		{
			using func_t = decltype(&FavoritesManager::ToggleComponentFavorite);
			static REL::Relocation<func_t> func{ REL::RelocationID(1084401, 2248750) };  // VR: tested
			return func(this, a_component);
		}

		/**
		 * Loads the 3D of a quick key's item ahead, 0 to 11, so that it can be equipped without a wait.
		 */
		void QueueBufferedGeometry(std::int32_t a_slot)
		{
			using func_t = decltype(&FavoritesManager::QueueBufferedGeometry);
			static REL::Relocation<func_t> func{ REL::RelocationID(687288, 2248748) };  // VR: tested
			return func(this, a_slot);
		}

		// members
		TESBoundObject*                                  storedFavTypes[12];         // 090
		NiPointer<QueuedFile>                            bufferedFavGeometries[12];  // 0F0
		BSTSet<const BGSConstructibleObject*>            favoriteMods;               // 150
		BSTHashMap<const TESBoundObject*, std::uint32_t> favoritedComponents;        // 180
		BSTSmallArray<std::int32_t, 12>                  weaponLoadedAmmo;           // 1B0
		BSTValueEventSink<QuickContainerStateEvent>      quickContainerMode;         // 1F0
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		BSTValueEventSink<PrimaryHUDRolloverStateEvent> hudRollover;  // VR 2D8
#endif
		bool allowStimpakUse;  // 2C8, VR 320
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool  unk321;  // VR 321
		float unk324;  // VR 324 - a time, when unk321 is set
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(FavoritesManager, allowStimpakUse) == 0x320);
	static_assert(sizeof(FavoritesManager) == 0x328);
#else
	static_assert(sizeof(FavoritesManager) == 0x2D0);
#endif
}
