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
