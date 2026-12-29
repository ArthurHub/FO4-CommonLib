#pragma once

#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/GameScript.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	struct hknpBodyId;

	struct PrimaryPickRefUpdateEvent;

	class BGSLocation;
	class TESObjectREFR;

	template <class, class>
	class BSPointerHandleManagerInterface;

	template <class>
	class BSPointerHandleSmartPointer;

	class BGSConstructibleObject;
	class BGSDefaultObject;
	class BGSKeyword;
	class bhkWorld;
	class TESBoundObject;
	class TESForm;
	class TESObjectCELL;
	class TESObjectSTAT;
	class TESWorldSpace;

	struct PickRefUpdateEvent;

	template <class, class>
	struct BSTTuple;

	namespace PowerUtils
	{
		class PowerGrid;
	}

	namespace Workshop
	{
		enum class PlacementStatusValue : std::int8_t
		{
			kNoEditItem = 0,
			kValidPlacement = 1,
			kFloating = 2,
			kIntersecting = 3,
			kTerrainOnly = 4,
			kWaterRestriction = 5,
			kSplineTooLong = 6,
			kOutsideBuildArea = 7,
			kRedundantSpline = 8,
			kAttachedSplineInvalid = 9,
			kUnsupported = 10,
			kMustSnap = 11,
			kRadiusOverlap = 12,
			kTimer = 13,

			kReasonCount = 14
		};

		// In workshop mode: the player leaves the buildable area, or comes back into it.
		struct BuildableAreaEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<BuildableAreaEvent>* GetEventSource()
			{
				using func_t = decltype(&BuildableAreaEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::RelocationID(922238, 2195285) };  // VR: checked
				return func();
			}

			// members
			bool exit;  // 00
		};
		static_assert(sizeof(BuildableAreaEvent) == 0x1);

		struct PlacementStatusEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<PlacementStatusEvent>* GetEventSource()
			{
				using func_t = decltype(&PlacementStatusEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::VariantID(1213076, 2195293, 0x239FB0) };  // VR: checked
				return func();
			}

			// members
			PlacementStatusValue value;  // 00
		};
		static_assert(sizeof(PlacementStatusEvent) == 0x1);

		// Whether the workshop nearby can be entered, and if not, why
		enum class StartWorkshopStatus : std::uint8_t
		{
			kOk = 0,
			kNoNearbyWorkshop = 1,
			kAlreadyInWorkshopMode = 2,
			kActivationBlocked = 3
		};

		struct ContextData
		{
		public:
			ContextData(Actor* a_actor)
			{
				// lookDir.y = 1.0f;
				zAngle = a_actor->data.angle.z;
				parentCell = a_actor->parentCell;
				worldSpace = a_actor->GetWorldSpace();
				a_actor->GetEyeVector(lookPos, lookDir, false);
			}

			// members
			NiPoint3       lookPos;     // 00
			NiPoint3       lookDir;     // 0C
			float          zAngle;      // 18
			TESObjectCELL* parentCell;  // 20
			TESWorldSpace* worldSpace;  // 28
		};
		static_assert(sizeof(ContextData) == 0x30);

		struct DeletedItemInfo
		{
		public:
			~DeletedItemInfo() noexcept {}  // NOLINT(modernize-use-equals-default)

			// members
			TESFormID     formID;  // 0
			std::uint32_t count;   // 4
		};
		static_assert(sizeof(DeletedItemInfo) == 0x8);

		class __declspec(novtable) ExtraData :
			public BSExtraData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__ExtraData };
			static constexpr auto VTABLE{ VTABLE::Workshop__ExtraData };
			static constexpr auto TYPE{ EXTRA_DATA_TYPE::kWorkshop };

			/**
			 * Writes the workshop's data into a save (ExtraDataList::SaveGame calls it, after the extra's type byte).
			 */
			void SaveGame(BGSSaveFormBuffer* a_buffer)
			{
				using func_t = decltype(&ExtraData::SaveGame);
				static REL::Relocation<func_t> func{ REL::RelocationID(1460918, 2195010) };  // VR: tested
				return func(this, a_buffer);
			}

			/**
			 * Connects a_item1 and a_item2 in the workshop's power grids, through a_wire when it isn't null (a wire's
			 * two ends), else directly (a snapped connection). f4sevr's LinkPower_Internal.
			 */
			void AddConnection(TESObjectREFR& a_item1, TESObjectREFR& a_item2, TESObjectREFR* a_wire)
			{
				using func_t = decltype(&ExtraData::AddConnection);
				static REL::Relocation<func_t> func{ REL::RelocationID(523652, 2194998) };  // VR: tested
				return func(this, a_item1, a_item2, a_wire);
			}

			/**
			 * Adds a_item to the workshop's power grids: its wireless connection, and when it is a power radiator, a
			 * connection to each item in its range. f4sevr's LinkPower3_Internal.
			 */
			void AddItem(TESObjectREFR& a_item)
			{
				using func_t = decltype(&ExtraData::AddItem);
				static REL::Relocation<func_t> func{ REL::VariantID(1030944, 2194996, 0x2061A0) };  // VR: tested
				return func(this, a_item);
			}

			/**
			 * Takes a_item, with its connections, out of the workshop's power grids.
			 */
			void RemoveItem(TESObjectREFR& a_item)
			{
				using func_t = decltype(&ExtraData::RemoveItem);
				static REL::Relocation<func_t> func{ REL::RelocationID(1456203, 2194997) };  // VR: tested
				return func(this, a_item);
			}

			/**
			 * Whether a wire connects a_item1 and a_item2, or a snap when both pass power by snapping. A radiator's
			 * connection doesn't count.
			 */
			[[nodiscard]] bool AreDirectlyConnected(TESObjectREFR& a_item1, TESObjectREFR& a_item2)
			{
				using func_t = decltype(&ExtraData::AreDirectlyConnected);
				static REL::Relocation<func_t> func{ REL::RelocationID(492898, 2195000) };  // VR: tested
				return func(this, a_item1, a_item2);
			}

			/**
			 * Deletes the power grids without items.
			 */
			void CleanUpEmptyPowerGrids()
			{
				using func_t = decltype(&ExtraData::CleanUpEmptyPowerGrids);
				static REL::Relocation<func_t> func{ REL::RelocationID(327965, 2195016) };  // VR: tested
				return func(this);
			}

			/**
			 * Connects a_item to a power radiator in its range, and says whether it did. Nothing for an item that has power already or
			 * takes none.
			 */
			bool UpdateWirelessConnection(TESObjectREFR& a_item)
			{
				using func_t = decltype(&ExtraData::UpdateWirelessConnection);
				static REL::Relocation<func_t> func{ REL::RelocationID(811213, 2195004) };  // VR: checked
				return func(this, a_item);
			}

			/**
			 * Takes one of a_item's kind out of the stored items; false when none is stored.
			 */
			bool UseDeletedItem(TESObjectREFR& a_item)
			{
				using func_t = decltype(&ExtraData::UseDeletedItem);
				static REL::Relocation<func_t> func{ REL::VariantID(237835, 2195009, 0x207760) };  // VR: checked
				return func(this, a_item);
			}

			/**
			 * Whether an item has power: it makes its own, or its grid lists it as powered.
			 */
			[[nodiscard]] bool IsPowered(TESObjectREFR& a_item)
			{
				using func_t = decltype(&ExtraData::IsPowered);
				static REL::Relocation<func_t> func{ REL::RelocationID(399664, 2195001) };  // VR: tested
				return func(this, a_item);
			}

			/**
			 * The power grid a workshop object belongs to, null without one.
			 */
			[[nodiscard]] PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR& a_ref)
			{
				using func_t = decltype(&ExtraData::GetPowerGrid);
				static REL::Relocation<func_t> func{ REL::RelocationID(1529707, 2195002) };  // VR: checked
				return func(this, a_ref);
			}

			// members
			PowerUtils::PowerGrid*               currentPowerGrid;  // 18
			BSTArray<PowerUtils::PowerGrid*>     powerGrid;         // 20
			BSTArray<Workshop::DeletedItemInfo*> deletedItems;      // 38
			std::int32_t                         powerRating;       // 50
			bool                                 offGridItems;      // 54
		};
		static_assert(sizeof(ExtraData) == 0x58);

		struct ItemDestroyedEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<ItemDestroyedEvent>* GetEventSource()
			{
				using func_t = decltype(&ItemDestroyedEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::RelocationID(563220, 2195286) };  // VR: tested
				return func();
			}

			// members
			NiPointer<TESObjectREFR> workshop;         // 00
			NiPointer<TESObjectREFR> objectDestroyed;  // 08
		};
		static_assert(sizeof(ItemDestroyedEvent) == 0x10);

		struct ItemMovedEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<ItemMovedEvent>* GetEventSource()
			{
				using func_t = decltype(&ItemMovedEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::RelocationID(1426604, 2195288) };  // VR: tested
				return func();
			}

			// members
			NiPointer<TESObjectREFR> workshop;   // 00
			NiPointer<TESObjectREFR> movedItem;  // 08
		};
		static_assert(sizeof(ItemMovedEvent) == 0x10);

		struct ItemPlacedEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<ItemPlacedEvent>* GetEventSource()
			{
				using func_t = decltype(&ItemPlacedEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::VariantID(1067439, 2195289, 0x239D30) };  // VR: tested
				return func();
			}

			// members
			NiPointer<TESObjectREFR> workshop;    // 00
			NiPointer<TESObjectREFR> placedItem;  // 08
		};
		static_assert(sizeof(ItemPlacedEvent) == 0x10);

		struct ItemGrabbedEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<ItemGrabbedEvent>* GetEventSource()
			{
				using func_t = decltype(&ItemGrabbedEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::VariantID(203989, 2195287, 0x239BF0) };  // VR: tested
				return func();
			}

			// members
			NiPointer<TESObjectREFR> workshop;  // 00
			NiPointer<TESObjectREFR> item;      // 08
		};
		static_assert(sizeof(ItemGrabbedEvent) == 0x10);

		struct ItemRepairedEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<ItemRepairedEvent>* GetEventSource()
			{
				using func_t = decltype(&ItemRepairedEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::RelocationID(708832, 2195290) };  // VR: tested
				return func();
			}

			// members
			NiPointer<TESObjectREFR> workshop;  // 00
			NiPointer<TESObjectREFR> item;      // 08
		};
		static_assert(sizeof(ItemRepairedEvent) == 0x10);

		struct PowerOffEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<PowerOffEvent>* GetEventSource()
			{
				using func_t = decltype(&PowerOffEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::RelocationID(853526, 2195294) };  // VR: tested
				return func();
			}

			// members
			NiPointer<TESObjectREFR> ref;  // 00
		};
		static_assert(sizeof(PowerOffEvent) == 0x8);

		struct PowerOnEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<PowerOnEvent>* GetEventSource()
			{
				using func_t = decltype(&PowerOnEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::RelocationID(494172, 2195295) };  // VR: tested
				return func();
			}

			// members
			NiPointer<TESObjectREFR> ref;          // 00
			NiPointer<TESObjectREFR> powerSource;  // 08
		};
		static_assert(sizeof(PowerOnEvent) == 0x10);

		class alignas(0x10) PlacementItemData
		{
		public:
			void Set(TESObjectREFR& a_refr)
			{
				using func_t = decltype(&PlacementItemData::Set);
				static REL::Relocation<func_t> func{ REL::RelocationID(1460935, 2195643) };
				return func(this, a_refr);
			}

			/**
			 * Lets go of the thing that is being placed.
			 */
			void Clear()
			{
				using func_t = decltype(&PlacementItemData::Clear);
				static REL::Relocation<func_t> func{ REL::RelocationID(1395813, 2195555) };  // VR: checked
				return func(this);
			}

			// members
			ObjectRefHandle                 placementItem;             // 00
			BSTArray<hknpShape*>            dropProxy;                 // 08
			BSTArray<bhkNPCollisionObject*> body;                      // 20
			std::byte                       pad38[0x80 - 0x38];        // 38 - TODO
			float                           sinkDepth;                 // 80
			float                           zOffset;                   // 84
			float                           intersectTolerance;        // 88
			float                           snapPointQueryRadius;      // 8C
			float                           forwardCastZRot;           // 90
			float                           xyBoundOverride;           // 94
			float                           xBoundMinOverride;         // 98
			float                           xBoundMaxOverride;         // 9C
			float                           yBoundMinOverride;         // A0
			float                           yBoundMaxOverride;         // A4
			float                           zBoundMinOverride;         // A8
			float                           zBoundMaxOverride;         // AC
			std::uint32_t                   dropProxyIndex;            // B0
			bool                            anythingIsGround;          // B4
			bool                            clampUp;                   // B5
			bool                            forwardCast;               // B6
			bool                            recenter;                  // B7
			bool                            ignoreSimpleIntersection;  // B8
			bool                            allowUnsupportedStacking;  // B9
			bool                            isSet;                     // BA
			bool                            mustSnap;                  // BB
			bool                            stacksWhenSnapped;         // BC
		};
		static_assert(sizeof(PlacementItemData) == 0xC0);

		class WorkshopMenuNode
		{
		public:
			~WorkshopMenuNode() { Clear(); }

			void Clear()
			{
				filterKeyword = nullptr;
				parent = nullptr;
				recipe = nullptr;
				row = 0;
				column = 0;
				selected = false;
				children.clear();
			}

			bool FindAndSetSelectedNode(std::uint16_t a_row, std::uint32_t a_crc, std::uint16_t& a_outRow)
			{
				using func_t = decltype(&WorkshopMenuNode::FindAndSetSelectedNode);
				static REL::Relocation<func_t> func{ REL::RelocationID(1309368, 2195022) };
				return func(this, a_row, a_crc, a_outRow);
			}

			/**
			 * How many of the node's item can be built at the current workshop: what its recipe's components allow plus
			 * the copies of its form the workshop holds, which also go to a_storedCount. 999, with a_storedCount left
			 * alone, in god mode, for the menu's root node and (flat only) under FreeBuild().
			 */
			[[nodiscard]] std::uint32_t GetBuildCount(std::uint32_t& a_storedCount) const
			{
				using func_t = decltype(&WorkshopMenuNode::GetBuildCount);
				static REL::Relocation<func_t> func{ REL::VariantID(1457076, 2195115, 0x216590) };  // VR: tested
				return func(this, a_storedCount);
			}

			F4_HEAP_REDEFINE_NEW(WorkshopMenuNode);

			// members
			BGSKeyword*                                  filterKeyword{ nullptr };                    // 00
			WorkshopMenuNode*                            parent{ nullptr };                           // 08
			BSTArray<msvc::unique_ptr<WorkshopMenuNode>> children;                                    // 10
			BGSConstructibleObject*                      recipe{ nullptr };                           // 28
			BGSConstructibleObject*                      sourceFormListRecipe{ nullptr };             // 30
			TESForm*                                     form{ nullptr };                             // 38
			std::uint32_t                                uniqueID{ static_cast<std::uint32_t>(-1) };  // 40
			std::uint16_t                                row{ 0 };                                    // 44
			std::uint16_t                                column{ 0 };                                 // 46
			bool                                         selected{ false };                           // 48
		};
		static_assert(sizeof(WorkshopMenuNode) == 0x50);

		struct WorkshopModeEvent
		{
		public:
			[[nodiscard]] static BSTEventSource<WorkshopModeEvent>* GetEventSource()
			{
				using func_t = decltype(&WorkshopModeEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::VariantID(135059, 2195296, 0x23A230) };  // VR: tested
				return func();
			}

			// members
			NiPointer<TESObjectREFR> workshop;  // 00
			bool                     start;     // 08
		};
		static_assert(sizeof(WorkshopModeEvent) == 0x10);

		/**
		 * Adds to a_rewards the items, with their counts, that scrapping a_ref gives. On flat it adds nothing under
		 * FreeBuild().
		 */
		inline void CollectScrapRewards(TESObjectREFR& a_ref, BSScrapArray<BSTTuple<TESBoundObject*, std::uint32_t>>& a_rewards)
		{
			using func_t = decltype(&Workshop::CollectScrapRewards);
			static REL::Relocation<func_t> func{ REL::VariantID(1583041, 2194960, 0x2044C0) };  // VR: tested
			return func(a_ref, a_rewards);
		}

		// The workshop the player is in the build area of, null without one; a_status says whether it can be entered.
		[[nodiscard]] inline TESObjectREFR* FindNearbyWorkshop(StartWorkshopStatus& a_status)
		{
			using func_t = decltype(&Workshop::FindNearbyWorkshop);
			static REL::Relocation<func_t> func{ REL::RelocationID(592127, 2194879) };  // VR: tested
			return func(a_status);
		}

		// Enters the workshop FindNearbyWorkshop finds, if it can be, and returns it.
		inline TESObjectREFR* StartNearbyWorkshop(StartWorkshopStatus& a_status)
		{
			using func_t = decltype(&Workshop::StartNearbyWorkshop);
			static REL::Relocation<func_t> func{ REL::RelocationID(937340, 2194880) };  // VR: tested
			return func(a_status);
		}

		[[nodiscard]] inline TESObjectREFR* FindNearestValidWorkshop(const TESObjectREFR& a_refr)
		{
			using func_t = decltype(&Workshop::FindNearestValidWorkshop);
			static REL::Relocation<func_t> func{ REL::RelocationID(905705, 2194970) };  // VR: tested
			return func(a_refr);
		}

		/**
		 * Whether the current workshop builds for free (its WorkshopAllowFreeBuild_DO keyword). VR has no such default
		 * object and its callers never ask: false there.
		 */
		[[nodiscard]] inline bool FreeBuild()
		{
			if (REL::Module::IsVR()) {
				return false;
			}
			using func_t = decltype(&Workshop::FreeBuild);
			static REL::Relocation<func_t> func{ REL::RelocationID(1583365, 2194924) };  // VR: broken (VR has no WorkshopAllowFreeBuild_DO, its callers skip the check: the false above stands in)
			return func();
		}

		[[nodiscard]] inline WorkshopMenuNode* GetSelectedWorkshopMenuNode(std::uint32_t a_row, std::uint32_t& a_column)
		{
			using func_t = decltype(&Workshop::GetSelectedWorkshopMenuNode);
			static REL::Relocation<func_t> func{ REL::RelocationID(763948, 2195024) };
			return func(a_row, a_column);
		}

		inline void InitializePlacementReference(const ContextData& a_context, TESBoundObject& a_object)
		{
			using func_t = decltype(&Workshop::InitializePlacementReference);
			static REL::Relocation<func_t> func{ REL::VariantID(1577199, 2195201, 0x224A20) };  // VR: tested
			return func(a_context, a_object);
		}

		[[nodiscard]] inline bool IsLocationWithinBuildableArea(const TESObjectREFR& a_workshop, const NiPoint3& a_location)
		{
			using func_t = decltype(&Workshop::IsLocationWithinBuildableArea);
			static REL::Relocation<func_t> func{ REL::RelocationID(990965, 2194956) };
			return func(a_workshop, a_location);
		}

		inline bool IsWorkshopItem(const TESObjectREFR* a_refr)
		{
			using func_t = decltype(&IsWorkshopItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1386903, 2194912) };
			return func(a_refr);
		}

		inline bool PlaceCurrentReference(const ContextData& a_context)
		{
			using func_t = decltype(&Workshop::PlaceCurrentReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(1058211, 2195155) };
			return func(a_context);
		}

		inline void RegisterForItemDestroyed(BSTEventSink<ItemDestroyedEvent>* a_sink)
		{
			using func_t = decltype(&Workshop::RegisterForItemDestroyed);
			static REL::Relocation<func_t> func{ REL::RelocationID(1367004, 2194930) };
			return func(a_sink);
		}

		inline void RegisterForItemMoved(BSTEventSink<ItemMovedEvent>* a_sink)
		{
			using func_t = decltype(&Workshop::RegisterForItemMoved);
			static REL::Relocation<func_t> func{ REL::VariantID(835323, 2194932, 0x203790) };
			return func(a_sink);
		}

		inline void RegisterForItemPlaced(BSTEventSink<ItemPlacedEvent>* a_sink)
		{
			using func_t = decltype(&Workshop::RegisterForItemPlaced);
			static REL::Relocation<func_t> func{ REL::RelocationID(849008, 2194926) };
			return func(a_sink);
		}

		inline void RegisterForWorkshopModeEvent(BSTEventSink<WorkshopModeEvent>* a_sink)
		{
			using func_t = decltype(&Workshop::RegisterForWorkshopModeEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(275798, 2194946, 0x203AC0) };
			return func(a_sink);
		}

		inline void RequestExitWorkshop(bool a_allowReEntry)
		{
			using func_t = decltype(&Workshop::RequestExitWorkshop);
			static REL::Relocation<func_t> func{ REL::VariantID(209891, 2195135, 0x21A180) };
			return func(a_allowReEntry);
		}

		inline void ScrapReference(const ContextData& a_context, BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>>& a_scrapRef, BSTArray<BSTTuple<TESBoundObject*, std::uint32_t>>* a_rewards)
		{
			using func_t = decltype(&Workshop::ScrapReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(636327, 2195125) };
			return func(a_context, a_scrapRef, a_rewards);
		}

		/**
		 * Makes a_refr the selected edit item (the placement item) and keeps its position and angle for a cancel. The
		 * engine reads the handle through the address it is given.
		 */
		inline void SetSelectedEditItem(const ObjectRefHandle& a_refr)
		{
			using func_t = decltype(&Workshop::SetSelectedEditItem);
			static REL::Relocation<func_t> func{ REL::VariantID(2562, 2195119, 0x2170A0) };  // VR: checked
			return func(a_refr);
		}

		inline void StartWorkshop(TESObjectREFR* a_workshopRef)
		{
			using func_t = decltype(&Workshop::StartWorkshop);
			static REL::Relocation<func_t> func{ REL::RelocationID(171771, 2195134) };
			return func(a_workshopRef);
		}

		inline void ToggleEditMode(const ContextData& a_context)
		{
			using func_t = decltype(&Workshop::ToggleEditMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1243386, 2195138) };  // VR: checked
			return func(a_context);
		}

		inline void UnregisterForItemDestroyed(BSTEventSink<ItemDestroyedEvent>* a_sink)
		{
			using func_t = decltype(&Workshop::UnregisterForItemDestroyed);
			static REL::Relocation<func_t> func{ REL::RelocationID(1101379, 2194931) };
			return func(a_sink);
		}

		inline void UnregisterForItemMoved(BSTEventSink<ItemMovedEvent>* a_sink)
		{
			using func_t = decltype(&Workshop::UnregisterForItemMoved);
			static REL::Relocation<func_t> func{ REL::VariantID(569432, 2194933, 0x2037C0) };
			return func(a_sink);
		}

		inline void UnregisterForItemPlaced(BSTEventSink<ItemPlacedEvent>* a_sink)
		{
			using func_t = decltype(&Workshop::UnregisterForItemPlaced);
			static REL::Relocation<func_t> func{ REL::RelocationID(583255, 2194927) };
			return func(a_sink);
		}

		inline void UnregisterForWorkshopModeEvent(BSTEventSink<WorkshopModeEvent>* a_sink)
		{
			using func_t = decltype(&Workshop::UnregisterForWorkshopModeEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(9236, 2194947) };
			return func(a_sink);
		}

		// Each pair below adds a sink to the workshop's source of its event and removes it again. The PickRefUpdateEvent
		// source is the workshop's own, not the player's; ItemScrappedEvent has no fields.
		struct ItemScrappedEvent
		{
		public:
			/**
			 * The workshop's source of its scrap event, which has no fields: it says only that something was scrapped.
			 */
			[[nodiscard]] static BSTEventSource<ItemScrappedEvent>* GetEventSource()
			{
				using func_t = decltype(&ItemScrappedEvent::GetEventSource);
				static REL::Relocation<func_t> func{ REL::VariantID(348916, 2195291, 0x239E70) };  // VR: tested
				return func();
			}
		};
		static_assert(std::is_empty_v<ItemScrappedEvent>);

		inline void RegisterForItemRepaired(BSTEventSink<ItemRepairedEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForItemRepaired);
			static REL::Relocation<func_t> func{ REL::VariantID(317013, 2194928, 0x2036D0) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterForItemRepaired(BSTEventSink<ItemRepairedEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForItemRepaired);
			static REL::Relocation<func_t> func{ REL::VariantID(50963, 2194929, 0x203700) };  // VR: tested
			return func(a_sink);
		}

		inline void RegisterForItemGrabbed(BSTEventSink<ItemGrabbedEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForItemGrabbed);
			static REL::Relocation<func_t> func{ REL::VariantID(303180, 2194934, 0x2037F0) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterForItemGrabbed(BSTEventSink<ItemGrabbedEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForItemGrabbed);
			static REL::Relocation<func_t> func{ REL::VariantID(37072, 2194935, 0x203820) };  // VR: tested
			return func(a_sink);
		}

		inline void RegisterForPowerOn(BSTEventSink<PowerOnEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForPowerOn);
			static REL::Relocation<func_t> func{ REL::VariantID(1353375, 2194936, 0x203850) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterForPowerOn(BSTEventSink<PowerOnEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForPowerOn);
			static REL::Relocation<func_t> func{ REL::VariantID(1087506, 2194937, 0x203880) };  // VR: tested
			return func(a_sink);
		}

		inline void RegisterForPowerOff(BSTEventSink<PowerOffEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForPowerOff);
			static REL::Relocation<func_t> func{ REL::VariantID(821591, 2194938, 0x2038B0) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterForPowerOff(BSTEventSink<PowerOffEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForPowerOff);
			static REL::Relocation<func_t> func{ REL::VariantID(555723, 2194939, 0x2038E0) };  // VR: tested
			return func(a_sink);
		}

		inline void RegisterForBuildableAreaEvent(BSTEventSink<BuildableAreaEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForBuildableAreaEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(289340, 2194940, 0x203910) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterForBuildableAreaEvent(BSTEventSink<BuildableAreaEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForBuildableAreaEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(23079, 2194941, 0x203940) };  // VR: tested
			return func(a_sink);
		}

		inline void RegisterForPickRefChangeEvent(BSTEventSink<PickRefUpdateEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForPickRefChangeEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(1339553, 2194942, 0x203A00) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterForPickRefChangeEvent(BSTEventSink<PickRefUpdateEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForPickRefChangeEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(1073743, 2194943, 0x203A30) };  // VR: tested
			return func(a_sink);
		}

		inline void RegisterForItemScrappedEvent(BSTEventSink<ItemScrappedEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForItemScrappedEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(807964, 2194944) };  // VR: tested
			return func(a_sink);
		}

		inline void UnregisterForItemScrappedEvent(BSTEventSink<ItemScrappedEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForItemScrappedEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(542012, 2194945) };  // VR: tested
			return func(a_sink);
		}

		inline void RegisterForPlacementStatusEvent(BSTEventSink<PlacementStatusEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForPlacementStatusEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(1325826, 2194948, 0x203B20) };  // VR: verified
			return func(a_sink);
		}

		inline void UnregisterForPlacementStatusEvent(BSTEventSink<PlacementStatusEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForPlacementStatusEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(1059956, 2194949, 0x203B50) };  // VR: tested
			return func(a_sink);
		}

		/**
		 * Moves the held item by a_amount (a_away: away from the player, else nearer), as the push and pull input does.
		 */
		inline void UpdateItemHoldDistance(const ContextData& a_context, bool a_away, float a_amount)
		{
			using func_t = decltype(&Workshop::UpdateItemHoldDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(604282, 2195139) };  // VR: tested
			return func(a_context, a_away, a_amount);
		}

		/**
		 * Moves the held item sideways by a_amount (the sign by a_positive), as the move mode's stick does.
		 */
		inline void UpdateItemPanDistance(const ContextData& a_context, bool a_positive, float a_amount)
		{
			using func_t = decltype(&Workshop::UpdateItemPanDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(949689, 2195140) };  // VR: tested
			return func(a_context, a_positive, a_amount);
		}

		inline void UpdateActiveEdit(const ContextData& a_context, bool a_multiselect = false)
		{
			using func_t = decltype(&Workshop::UpdateActiveEdit);
			static REL::Relocation<func_t> func{ REL::VariantID(69261, 2195152, 0x21B430) };  // VR: checked
			return func(a_context, a_multiselect);
		}

		[[nodiscard]] inline bool WorkshopCanShowRecipe(BGSConstructibleObject* a_recipe, BGSKeyword* a_filter)
		{
			using func_t = decltype(&Workshop::WorkshopCanShowRecipe);
			static REL::Relocation<func_t> func{ REL::RelocationID(239190, 2194978) };
			return func(a_recipe, a_filter);
		}

		// Has the workshop object of PlacementItem repaired, if it needs it and has a recipe; returns whether both hold.
		inline bool RequestRepairItem(const ContextData& a_context)
		{
			using func_t = decltype(&Workshop::RequestRepairItem);
			static REL::Relocation<func_t> func{ REL::VariantID(974466, 2195196, 0x223360) };  // VR: tested
			return func(a_context);
		}

		/**
		 * The workshop item whose connect point is at a_point, near a_ref, found in a_world; null without one. a_distance
		 * is passed on to the engine's search (f4sevr's GetObjectAtConnectPoint passes 8). 1.10.163 and VR only:
		 * 1.10.984 and later take one argument more (GetSnappedReferenceAE).
		 */
		[[nodiscard]] inline TESObjectREFR* GetSnappedReference(TESObjectREFR& a_ref, NiPoint3& a_point, bhkWorld& a_world, float a_distance)
		{
			using func_t = decltype(&Workshop::GetSnappedReference);
			static REL::Relocation<func_t> func{ REL::RelocationID(828312, 0) };  // VR: tested
			return func(a_ref, a_point, a_world, a_distance);
		}

		/**
		 * The workshop a_ref belongs to: its linked reference by the WorkshopItemKeyword default object, none when it
		 * has no such link.
		 */
		[[nodiscard]] inline TESObjectREFR* GetWorkshop(const TESObjectREFR& a_ref)
		{
			using func_t = decltype(&Workshop::GetWorkshop);
			static REL::Relocation<func_t> func{ REL::RelocationID(266741, 2194973) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * The handle of the workshop's selected item, the one Workshop::SetSelectedEditItem keeps.
		 */
		[[nodiscard]] inline ObjectRefHandle GetWorkshopPickRef()
		{
			using func_t = decltype(&Workshop::GetWorkshopPickRef);
			static REL::Relocation<func_t> func{ REL::VariantID(690365, 2194923, 0x203510) };  // VR: tested
			return func();
		}

		/**
		 * The workshop recipe that makes the form with ID a_formID, from the map the engine fills at load (one recipe
		 * per form); none when no workshop recipe makes it.
		 */
		[[nodiscard]] inline BGSConstructibleObject* GetRecipe(std::uint32_t a_formID)
		{
			using func_t = BGSConstructibleObject* (*)(std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(571109, 2194981) };  // VR: tested
			return func(a_formID);
		}

		/**
		 * The workshop recipe that makes a_ref's base object (an actor's original base), as GetRecipe(std::uint32_t).
		 */
		[[nodiscard]] inline BGSConstructibleObject* GetRecipe(const TESObjectREFR& a_ref)
		{
			using func_t = BGSConstructibleObject* (*)(const TESObjectREFR&);
			static REL::Relocation<func_t> func{ REL::VariantID(398065, 2194980, 0x2054B0) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * The name the workshop menu shows for a_recipe: its created item's full name, sWireDisplayName for the wire.
		 */
		[[nodiscard]] inline const char* GetRecipeDisplayName(const BGSConstructibleObject& a_recipe)
		{
			using func_t = decltype(&Workshop::GetRecipeDisplayName);
			static REL::Relocation<func_t> func{ REL::VariantID(1102942, 2194979, 0x205490) };  // VR: tested
			return func(a_recipe);
		}

		/**
		 * Whether a_ref's base object (an actor's original base) carries the flag the engine sets on the forms a
		 * workshop recipe makes.
		 */
		[[nodiscard]] inline bool HasRecipe(const TESObjectREFR& a_ref)
		{
			using func_t = decltype(&Workshop::HasRecipe);
			static REL::Relocation<func_t> func{ REL::RelocationID(818601, 2194955) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * Whether a_ref is a workshop item the power grid of its workshop powers; false for one linked to no workshop.
		 */
		[[nodiscard]] inline bool IsPowered(const TESObjectREFR& a_ref)
		{
			using func_t = decltype(&Workshop::IsPowered);
			static REL::Relocation<func_t> func{ REL::RelocationID(1546240, 2194916) };  // VR: verified
			return func(a_ref);
		}

		/**
		 * Whether a_ref stands in a_workshop's buildable area: in its worldspace (or the same interior cell) and
		 * inside the area, as IsLocationWithinBuildableArea at a_ref's position.
		 */
		[[nodiscard]] inline bool IsReferenceWithinBuildableArea(const TESObjectREFR& a_workshop, const TESObjectREFR& a_ref)
		{
			using func_t = decltype(&Workshop::IsReferenceWithinBuildableArea);
			static REL::Relocation<func_t> func{ REL::RelocationID(1322808, 2194957) };  // VR: tested
			return func(a_workshop, a_ref);
		}

		/**
		 * Whether a_ref has the keyword the engine's scrap-blocking default object holds, which keeps it from being
		 * scrapped in workshop mode.
		 */
		[[nodiscard]] inline bool IsScrappingBlocked(const TESObjectREFR& a_ref)
		{
			using func_t = decltype(&Workshop::IsScrappingBlocked);
			static REL::Relocation<func_t> func{ REL::VariantID(152128, 2194961, 0x2044E0) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * Whether a_ref is the workshop's selected item (GetWorkshopPickRef's).
		 */
		[[nodiscard]] inline bool IsSelectedWorkshopItem(const TESObjectREFR& a_ref)
		{
			using func_t = decltype(&Workshop::IsSelectedWorkshopItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(229967, 2194915) };  // VR: tested
			return func(a_ref);
		}

		inline REL::Relocation<PlacementItemData*> CurrentPlacementItemData{ REL::RelocationID(1279207, 2689973, 1279207, 4797261) };
		inline REL::Relocation<std::uint16_t*>     CurrentRow{ REL::RelocationID(833923, 2689868, 833923, 4797160) };
		inline REL::Relocation<ObjectRefHandle*>   PlacementItem{ REL::RelocationID(526727, 2689906, 526727, 4797235) };

		/**
		 * The workshop of the current (or last) workshop mode: StartWorkshop sets it to the workbench it is given.
		 */
		inline REL::Relocation<ObjectRefHandle*> CurrentWorkshop{ REL::RelocationID(737927, 2689952, 737927, 4797241) };  // VR: tested

		/**
		 * A copy of CurrentWorkshop that StartWorkshop takes once the menu is built; ExtraData::Revert clears it.
		 * The name is ours (Buffout 4 calls it the last workshop handle).
		 */
		inline REL::Relocation<ObjectRefHandle*> LastWorkshop{ REL::RelocationID(56095, 2689953, 56095, 4797242) };  // VR: tested

		/**
		 * The root of the workshop menu's node tree, which BuildWorkShopMenuNodeTree (StartWorkshop calls it) clears
		 * and fills from the WorkshopMenuRootFormList_DO form list.
		 */
		inline REL::Relocation<WorkshopMenuNode*> MenuRootNode{ REL::RelocationID(1421138, 2690077, 1421138, 4797365) };  // VR: tested

		/**
		 * The menu node of the workshop's wire: BuildWorkShopMenuNodeTree gives it the recipe the workbench has for the
		 * static SplineEndpointMarker, and that static as its form.
		 */
		inline REL::Relocation<WorkshopMenuNode*> WireNode{ REL::RelocationID(450339, 2690085, 450339, 4797373) };  // VR: tested

		/**
		 * The default object WorkshopAlwaysShowIcon: the keyword that shows a recipe's icon even when its conditions fail.
		 */
		inline REL::Relocation<BGSDefaultObject*> WorkshopAlwaysShowIcon{ REL::VariantID(1581182, 2689892, 0x59416C0, 4797182) };  // VR: tested

		/**
		 * The default object WorkshopMenuRootFormList_DO: the form list of keywords and lists the menu's tree is built from.
		 */
		inline REL::Relocation<BGSDefaultObject*> WorkshopMenuRootFormList{ REL::VariantID(1514918, 2690073, 0x5942700, 4797363) };  // VR: tested

		/**
		 * The default object WorkshopSplineObject: the bendable spline a workshop wire is made of.
		 */
		inline REL::Relocation<BGSDefaultObject*> WorkshopSplineObject{ REL::VariantID(678816, 2690037, 0x5942378, 4797325) };  // VR: tested

		/**
		 * The static with form ID 0xC2, which the data handler looks up at start (or makes when the data lacks it); the
		 * wire code compares a reference's base with it. The name is ours (Buffout 4 calls it the spline endpoint marker).
		 */
		inline REL::Relocation<TESObjectSTAT**> SplineEndpointMarker{ REL::RelocationID(1116891, 2690913, 1116891, 4798206) };  // VR: tested

		/**
		 * The handles of the workbenches of all workshops, the player's or not. The engine's own array: read it on the main
		 * thread and don't change it.
		 */
		[[nodiscard]] inline BSTArray<ObjectRefHandle>* QAllWorkshopsArray()
		{
			using func_t = decltype(&QAllWorkshopsArray);
			static REL::Relocation<func_t> func{ REL::RelocationID(1151810, 2194992) };  // VR: tested
			return func();
		}

		/**
		 * How many of the menu item at a_row and a_column the current workshop can build, to a_count: 999 for the wire. False, with
		 * a_count as it was, without a recipe or a column there.
		 */
		[[nodiscard]] inline bool GetAvailableCount(std::uint32_t& a_count, std::uint32_t a_row, std::uint32_t a_column)
		{
			using func_t = decltype(&GetAvailableCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1583245, 2195156) };  // VR: checked
			return func(a_count, a_row, a_column);
		}

		/**
		 * The power the workshop's generators make.
		 */
		[[nodiscard]] inline std::int32_t GetGeneratedPower(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetGeneratedPower);
			static REL::Relocation<func_t> func{ REL::RelocationID(751157, 2194882) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * The food the workshop makes.
		 */
		[[nodiscard]] inline std::int32_t GetFood(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetFood);
			static REL::Relocation<func_t> func{ REL::RelocationID(923535, 2194883) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * The water the workshop makes.
		 */
		[[nodiscard]] inline std::int32_t GetWater(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(1096455, 2194884) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * The workshop's beds.
		 */
		[[nodiscard]] inline std::int32_t GetBeds(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetBeds);
			static REL::Relocation<func_t> func{ REL::RelocationID(1269199, 2194885) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * The workshop's defense.
		 */
		[[nodiscard]] inline std::int32_t GetSafety(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetSafety);
			static REL::Relocation<func_t> func{ REL::RelocationID(1441850, 2194886) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * The settlers of the workshop.
		 */
		[[nodiscard]] inline std::int32_t GetPopulation(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetPopulation);
			static REL::Relocation<func_t> func{ REL::RelocationID(32011, 2194887) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * The workshop's happiness.
		 */
		[[nodiscard]] inline std::int32_t GetHappiness(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetHappiness);
			static REL::Relocation<func_t> func{ REL::RelocationID(205300, 2194888) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * Where the workshop's happiness is heading: its target less the happiness now, not the target itself.
		 */
		[[nodiscard]] inline std::int32_t GetHappinessTarget(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetHappinessTarget);
			static REL::Relocation<func_t> func{ REL::RelocationID(550908, 2194890) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * Writes its ExtraData's offGridItems and powerRating: the grids' capacity less their load, summed up to the first grid
		 * that leaves the sum at 0 or below.
		 */
		inline void CalculatePowerRating(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&CalculatePowerRating);
			static REL::Relocation<func_t> func{ REL::RelocationID(63358, 2194985) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * Counts the workshop's resources again.
		 */
		inline void RecalculateResources(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&RecalculateResources);
			static REL::Relocation<func_t> func{ REL::RelocationID(730242, 2194984) };  // VR: checked
			return func(a_workshop);
		}

		/**
		 * Whether the workshop item a_item can make its resource now.
		 */
		[[nodiscard]] inline bool CanProduce(TESObjectREFR& a_item)
		{
			using func_t = decltype(&CanProduce);
			static REL::Relocation<func_t> func{ REL::RelocationID(49501, 2194986) };  // VR: tested
			return func(a_item);
		}

		/**
		 * Whether a_item, which workshop mode can select, is destroyed or a turret without health.
		 */
		[[nodiscard]] inline bool ItemNeedsRepair(TESObjectREFR* a_item)
		{
			using func_t = decltype(&ItemNeedsRepair);
			static REL::Relocation<func_t> func{ REL::RelocationID(773277, 2195056) };  // VR: tested
			return func(a_item);
		}

		/**
		 * Whether workshop mode can scrap a_ref.
		 */
		[[nodiscard]] inline bool WorkshopCanScrapRef(TESObjectREFR& a_ref, bool a_ignoreInventory)
		{
			using func_t = decltype(&WorkshopCanScrapRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(431436, 2194959) };  // VR: tested
			return func(a_ref, a_ignoreInventory);
		}

		/**
		 * Whether workshop mode can put a_ref into the workshop's storage.
		 */
		[[nodiscard]] inline bool CanStoreRef(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&CanStoreRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(829383, 2195195) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * CanStoreRef for the selected item (PlacementItem).
		 */
		[[nodiscard]] inline bool CanStorePlacementItem()
		{
			using func_t = decltype(&CanStorePlacementItem);
			static REL::Relocation<func_t> func{ REL::VariantID(1188514, 2194963, 0x204660) };  // VR: tested
			return func();
		}

		/**
		 * Whether PlacementItem can be picked up to be moved.
		 */
		[[nodiscard]] inline bool CanSelectPlacementRef()
		{
			using func_t = decltype(&CanSelectPlacementRef);
			static REL::Relocation<func_t> func{ REL::VariantID(1534132, 2194964, 0x2046E0) };  // VR: tested
			return func();
		}

		/**
		 * Asks with a message box whether to store PlacementItem, and stores it then.
		 */
		inline void RequestStorePlacementItem(const ContextData& a_context)
		{
			using func_t = decltype(&RequestStorePlacementItem);
			static REL::Relocation<func_t> func{ REL::VariantID(494312, 2194967, 0x204CD0, 4477212) };  // VR: checked
			return func(a_context);
		}

		/**
		 * Asks with a message box whether to scrap a_ref, and scraps it then.
		 */
		inline void RequestScrapRef(TESObjectREFR& a_ref, const ContextData& a_context)
		{
			using func_t = decltype(&RequestScrapRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1402505, 2195194) };  // VR: checked
			return func(a_ref, a_context);
		}

		/**
		 * Deletes the workshop item a_item, which may be null.
		 */
		inline void DeleteWorkshopItem(TESObjectREFR* a_item)
		{
			using func_t = decltype(&DeleteWorkshopItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(853152, 2195121) };  // VR: tested
			return func(a_item);
		}

		/**
		 * Puts a_ref into the cell it stands in and its 3D into that cell's physics world, where it keeps still. An actor stays in
		 * his cell: he is processed again, is no ghost, and picks his package anew.
		 */
		inline void MakeReferenceStatic(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&MakeReferenceStatic);
			static REL::Relocation<func_t> func{ REL::RelocationID(641794, 2195055) };  // VR: checked
			return func(a_ref);
		}

		/**
		 * Whether a_ref has the keyword that keeps workshop mode off it (a default object's).
		 */
		[[nodiscard]] inline bool IsInteractionBlocked(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&IsInteractionBlocked);
			static REL::Relocation<func_t> func{ REL::RelocationID(518905, 2195179) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * Marks every marker of a_furniture as used by the player, or free again.
		 */
		inline void SetFurnitureUsed(TESObjectREFR& a_furniture, bool a_used)
		{
			using func_t = decltype(&SetFurnitureUsed);
			static REL::Relocation<func_t> func{ REL::RelocationID(1093518, 2195158) };  // VR: tested
			return func(a_furniture, a_used);
		}

		/**
		 * Links a_ref to a_workshop as its item, the link GetWorkshop reads, or takes the link away.
		 */
		inline void SetIsWorkshopItem(TESObjectREFR& a_ref, bool a_isItem, TESObjectREFR* a_workshop)
		{
			using func_t = decltype(&SetIsWorkshopItem);
			static REL::Relocation<func_t> func{ REL::VariantID(1064601, 2194972, 0x205080) };  // VR: tested
			return func(a_ref, a_isItem, a_workshop);
		}

		/**
		 * Whether an item is held to be placed or moved.
		 */
		[[nodiscard]] inline bool HasActiveEditItem()
		{
			using func_t = decltype(&HasActiveEditItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(549397, 2195149) };  // VR: tested
			return func();
		}

		/**
		 * Lets go of the held item without placing it.
		 */
		inline void CancelActiveEdit(const ContextData& a_context)
		{
			using func_t = decltype(&CancelActiveEdit);
			static REL::Relocation<func_t> func{ REL::RelocationID(1160715, 2195151) };  // VR: checked
			return func(a_context);
		}

		/**
		 * Whether workshop mode places new items from the menu, not items picked up to be moved.
		 */
		[[nodiscard]] inline bool QNewItemMode()
		{
			using func_t = decltype(&QNewItemMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1206052, 2195218) };  // VR: tested
			return func();
		}

		/**
		 * How many of a_form are stored in the current workshop (CurrentWorkshop): its ExtraData's deletedItems.
		 */
		[[nodiscard]] inline std::uint32_t GetStoredItemCount(TESForm& a_form)
		{
			using func_t = decltype(&GetStoredItemCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(7829, 2194993) };  // VR: tested
			return func(a_form);
		}

		/**
		 * Adds the workbenches the current workshop shares its storage with to a_containers.
		 */
		inline void CollectLinkedWorkshopContainers(BSScrapArray<NiPointer<TESObjectREFR>>& a_containers, bool a_skipPlayer)
		{
			using func_t = decltype(&CollectLinkedWorkshopContainers);
			static REL::Relocation<func_t> func{ REL::RelocationID(911327, 2195116) };  // VR: tested
			return func(a_containers, a_skipPlayer);
		}

		/**
		 * The map marker of the workshop's settlement, an empty handle without one.
		 */
		[[nodiscard]] inline ObjectRefHandle GetMapMarkerFromWorkshop(const TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetMapMarkerFromWorkshop);
			static REL::Relocation<func_t> func{ REL::VariantID(1316810, 2194975, 0x205170) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * Adds the workbenches of the settlements a supply line joins to a_location, and the player unless a_skipPlayer: whose items
		 * building there may use.
		 */
		inline void AddOtherContainers(BSScrapArray<NiPointer<TESObjectREFR>>& a_containers, BGSLocation* a_location, bool a_skipPlayer)
		{
			using func_t = decltype(&AddOtherContainers);
			static REL::Relocation<func_t> func{ REL::RelocationID(190731, 2195029) };  // VR: tested
			return func(a_containers, a_location, a_skipPlayer);
		}

		/**
		 * Tells a workshop that one of its items changed (opened, closed, switched): counts the capacity, the load and what is powered of
		 * its grids at once, and queues the workshop for its resources. The game's thread calls it; a_open isn't read.
		 */
		inline void HandleReferenceEvent(TESObjectREFR& a_workshop, TESObjectREFR& a_item, bool a_open)
		{
			using func_t = decltype(&HandleReferenceEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(939220, 2194951) };  // VR: checked
			return func(a_workshop, a_item, a_open);
		}

		/**
		 * -1 when the settlement has less food than it needs, for the warning color of the workshop's bar; else 0.
		 */
		[[nodiscard]] inline std::int32_t GetFoodRating(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetFoodRating);
			static REL::Relocation<func_t> func{ REL::RelocationID(1414180, 2194893) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * GetFoodRating for water.
		 */
		[[nodiscard]] inline std::int32_t GetWaterRating(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetWaterRating);
			static REL::Relocation<func_t> func{ REL::RelocationID(882323, 2194894) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * GetFoodRating for safety.
		 */
		[[nodiscard]] inline std::int32_t GetSafetyRating(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetSafetyRating);
			static REL::Relocation<func_t> func{ REL::RelocationID(350226, 2194895) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * GetFoodRating for beds: -1 with fewer beds than settlers, the robots among them not counted.
		 */
		[[nodiscard]] inline std::int32_t GetBedsRating(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetBedsRating);
			static REL::Relocation<func_t> func{ REL::RelocationID(1400493, 2194896) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * ExtraData::powerRating, under the lock of the workshop's extra data; 0 without one.
		 */
		[[nodiscard]] inline std::int32_t GetPowerRating(TESObjectREFR& a_workshop)
		{
			using func_t = decltype(&GetPowerRating);
			static REL::Relocation<func_t> func{ REL::VariantID(364026, 2194892, 0x1FE1E0) };  // VR: tested
			return func(a_workshop);
		}

		/**
		 * Opens a_workshop's build mode (StartWorkshop), or asks an open one to close. a_context isn't read.
		 */
		inline void ToggleWorkshopMode(const ContextData& a_context, TESObjectREFR* a_workshop)
		{
			using func_t = decltype(&ToggleWorkshopMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1331715, 2194903) };  // VR: tested
			return func(a_context, a_workshop);
		}

		/**
		 * The console's ScrapAll: scraps what can be in the open workshop or the one the player is in, puts what can only be stored into
		 * the workshop, and counts both. It can't be taken back.
		 */
		inline void ScrapAll(std::uint32_t& a_scrapped, std::uint32_t& a_stored)
		{
			using func_t = decltype(&ScrapAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(301279, 2194876) };  // VR: tested
			return func(a_scrapped, a_stored);
		}

		/**
		 * Fills the hidden container that stands for the open workshop and those linked to it, which building draws from, anew.
		 */
		inline void RefillSharedWorkshopContainer()
		{
			using func_t = decltype(&RefillSharedWorkshopContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(957664, 2194977) };  // VR: verified
			return func();
		}

		/**
		 * Has the wires tied to a_item follow it after a move; false when one would become too long.
		 */
		inline bool UpdateAttachedSplines(ContextData& a_context, TESObjectREFR* a_item)
		{
			using func_t = decltype(&UpdateAttachedSplines);
			static REL::Relocation<func_t> func{ REL::RelocationID(43126, 2195157) };  // VR: tested
			return func(a_context, a_item);
		}

		/**
		 * Turns two of the player's look and move controls off while a held item is turned, and on again.
		 */
		inline void SetWorkshopAdjustInputMode(bool a_adjust)
		{
			using func_t = decltype(&SetWorkshopAdjustInputMode);
			static REL::Relocation<func_t> func{ REL::VariantID(1065788, 2194904, 0x1FE930) };  // VR: tested
			return func(a_adjust);
		}

		/**
		 * Whether what is being placed is a wire.
		 */
		[[nodiscard]] inline bool IsPlacementItemWire()
		{
			using func_t = decltype(&IsPlacementItemWire);
			static REL::Relocation<func_t> func{ REL::VariantID(1285369, 2195221, 0x22AAD0) };  // VR: tested
			return func();
		}

		/**
		 * Whether the workshop offers to repair a_item: no actor but a turret, and not one with the keyword that forbids it.
		 */
		[[nodiscard]] inline bool ItemCanBeRepaired(TESObjectREFR* a_item)
		{
			using func_t = decltype(&ItemCanBeRepaired);
			static REL::Relocation<func_t> func{ REL::VariantID(1305012, 2225019, 0xC0A0B0) };  // VR: tested
			return func(a_item);
		}

		/**
		 * Whether the held item may be put where it is without snapping; casts at the ground and what is around it.
		 */
		[[nodiscard]] inline bool CheckFreeMovePosition(ContextData& a_context)
		{
			using func_t = decltype(&CheckFreeMovePosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1340163, 2195217) };  // VR: tested
			return func(a_context);
		}

		// How much of the size limit the open workshop has used: its drawn triangles and textures.
		namespace Budget
		{
			/**
			 * Counts a_item's 3D in. An actor counts only when it can't move, and a mannequin doesn't.
			 */
			inline void AddObject(TESObjectREFR& a_item)
			{
				using func_t = decltype(&AddObject);
				static REL::Relocation<func_t> func{ REL::VariantID(1002706, 2195107, 0x214A00) };  // VR: verified
				return func(a_item);
			}

			/**
			 * Takes what AddObject counted for a_item back out.
			 */
			inline void RemoveObject(TESObjectREFR& a_item)
			{
				using func_t = decltype(&RemoveObject);
				static REL::Relocation<func_t> func{ REL::RelocationID(1161918, 2195108) };  // VR: tested
				return func(a_item);
			}

			/**
			 * Reads the limits and what is used from a_workshop's actor values, as opening it does.
			 */
			inline void Initialize(TESObjectREFR& a_workshop)
			{
				using func_t = decltype(&Initialize);
				static REL::Relocation<func_t> func{ REL::VariantID(923255, 2195106, 0x214950) };  // VR: tested
				return func(a_workshop);
			}
		}

		/**
		 * Whether the item in hand can be placed where it is, and why not: PlaceCurrentReference places it for kValidPlacement only.
		 * PlacementStatusEvent tells its changes.
		 */
		inline REL::Relocation<PlacementStatusValue*> CurrentPlacementStatus{ REL::RelocationID(365920, 2689854, 365920, 4797146) };  // VR: checked

		/**
		 * The reference the item in hand rests on; PlaceCurrentReference links the item to it, and it moves along from then on.
		 */
		inline REL::Relocation<ObjectRefHandle*> PlacementSupport{ REL::VariantID(980093, 2689947, 0x5941CC4, 4797236) };  // VR: checked

		/**
		 * The reference under the crosshair a wire could go to, or start from.
		 */
		inline REL::Relocation<ObjectRefHandle*> CurrentPowerConnection{ REL::RelocationID(518280, 2689950, 518280, 4797239) };  // VR: checked

		/**
		 * The reference the wire in hand starts from; empty while none is strung.
		 */
		inline REL::Relocation<ObjectRefHandle*> FirstPowerConnection{ REL::RelocationID(1418848, 2689951, 1418848, 4797240) };  // VR: checked

		/**
		 * Repairs an item of a workshop: clears its destruction, wakes a turret, sends ItemRepairedEvent and has it powered as when
		 * placed. TaskQueueInterface::QueueWorkshopItemRepair's work, for the main thread.
		 */
		inline void RepairItem(TESObjectREFR& a_item)
		{
			using func_t = decltype(&RepairItem);
			static REL::Relocation<func_t> func{ REL::VariantID(243380, 2194899, 0x1FE490) };  // VR: tested
			return func(a_item);
		}

		/**
		 * Moves the 3D of the items that were moved, and of what stands on them, to their references' places. The game calls it once
		 * a frame in workshop mode.
		 */
		inline void UpdateItemPositions()
		{
			using func_t = decltype(&UpdateItemPositions);
			static REL::Relocation<func_t> func{ REL::VariantID(920562, 2194901, 0x1FE6B0) };  // VR: checked
			return func();
		}

		/**
		 * How much of the settlement's build budget is used, from 0 to 1: the larger of its triangles' and its draw calls'.
		 */
		[[nodiscard]] inline float GetBudgetFraction()
		{
			using func_t = decltype(&GetBudgetFraction);
			static REL::Relocation<func_t> func{ REL::RelocationID(1282871, 2194881) };  // VR: tested
			return func();
		}

		/**
		 * Whether an item that is held, or stands where the workshop can build, can be scrapped or stored now. With a_notSelectable true
		 * only for one the player can't select.
		 */
		[[nodiscard]] inline bool CanScrapPlacementRef(TESObjectREFR* a_workshop, TESObjectREFR* a_item, bool a_notSelectable)
		{
			using func_t = decltype(&CanScrapPlacementRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(552874, 2195191) };  // VR: checked
			return func(a_workshop, a_item, a_notSelectable);
		}

		/**
		 * Whether the item that is placed snaps to another one. The snap sound plays when it becomes true.
		 */
		[[nodiscard]] inline bool& GetPlacementSnapped()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(1237814, 2689869, 0x59414C1, 4797129) };  // VR: checked
			return *data;
		}

		/**
		 * Whether the item that is placed is moved by itself while the player stands still (CheckFreeMovePosition keeps it
		 * in reach).
		 */
		[[nodiscard]] inline bool& GetFreeMove()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(1504022, 2689845, 0x59414E4, 4797137) };  // VR: checked
			return *data;
		}

		/**
		 * The status this frame's placement checks found. Update copies it to CurrentPlacementStatus and tells the menu
		 * when they differ.
		 */
		[[nodiscard]] inline PlacementStatusValue& GetNextPlacementStatus()
		{
			static REL::Relocation<PlacementStatusValue*> data{ REL::VariantID(140777, 2689853, 0x59414F1, 4797145) };  // VR: checked
			return *data;
		}

		/**
		 * The item's turn about the vertical against the player's view, in radians.
		 */
		[[nodiscard]] inline float& GetPlacementAngle()
		{
			static REL::Relocation<float*> data{ REL::VariantID(348358, 2689864, 0x5941508, 4797155) };  // VR: checked
			return *data;
		}

		/**
		 * How far in front of the player the item is held, in game units.
		 */
		[[nodiscard]] inline float& GetPlacementDistance()
		{
			static REL::Relocation<float*> data{ REL::VariantID(1302358, 2689966, 0x5941D24, 4797254) };  // VR: checked
			return *data;
		}

		/**
		 * What tells the workshop's sinks in FO4VR which reference the primary wand points at. The game makes it when it
		 * is first used: register with RegisterForPrimaryPickRefChangeEventVR.
		 */
		[[nodiscard]] inline BSTEventSource<PrimaryPickRefUpdateEvent>& GetPrimaryPickRefEventSourceVR()
		{
			static REL::Relocation<BSTEventSource<PrimaryPickRefUpdateEvent>*> data{ REL::VariantID(0, 0, 0x5942BD0) };  // VR: checked
			return *data;
		}

		/**
		 * How far from the player the workshop finds an item to edit, 600 units. The game sets it when it first looks for
		 * one, and never again. On FO4VR it is 1200 when a flag of the game is set at that time.
		 */
		[[nodiscard]] inline float& GetEditItemReach()
		{
			static REL::Relocation<float*> data{ REL::VariantID(437786, 2690271, 0x5942E8C, 4797560) };  // VR: checked
			return *data;
		}

		/**
		 * The same for the power generator the player looks at, 600 units.
		 */
		[[nodiscard]] inline float& GetPowerGeneratorReach()
		{
			static REL::Relocation<float*> data{ REL::VariantID(195638, 2690276, 0x5942EA0, 4797565) };  // VR: checked
			return *data;
		}

		/**
		 * What the workshop knows of the ground below an item. Its size isn't known, so don't make one.
		 */
		struct GroundInfo
		{
		public:
			/**
			 * Puts a_position onto the ground when it is close to it, or always with a_force. True when it was moved down.
			 */
			[[nodiscard]] bool ClampToGround(const PlacementItemData& a_item, NiPoint3& a_position, bool a_force)
			{
				using func_t = decltype(&GroundInfo::ClampToGround);
				static REL::Relocation<func_t> func{ REL::VariantID(1215825, 2195553, 0x250DD0) };  // VR: tested
				return func(this, a_item, a_position, a_force);
			}

			// members
			BSTArray<TESObjectREFR*> supportingRefs;         // 00
			NiPoint3                 forwardClampPosition;   // 18
			TESObjectREFR*           settledRef;             // 28 - what the item would stand on
			TESObjectREFR*           ceilingRef;             // 30
			float                    groundHeight;           // 38
			float                    groundHeightAtCenter;   // 3C
			float                    ceilingHeight;          // 40
			float                    depthSunk;              // 44
			float                    boundHeight;            // 48
			float                    boundMaxZ;              // 4C
			std::uint32_t            settledBody;            // 50 - an hknpBodyId
			std::uint32_t            ceilingBody;            // 54
			bool                     offsetClampingBlocked;  // 58
			bool                     isGround;               // 59
			bool                     unsupported;            // 5A
			bool                     intersects;             // 5B
		};

		/**
		 * Counts how often a recipe can be built from what a workshop holds. The name is ours.
		 */
		struct RecipeBuildCount
		{
		public:
			/**
			 * Takes one component of the recipe, a_count of it for each piece.
			 */
			[[nodiscard]] bool Count(TESForm* a_component, std::uint32_t a_count) const
			{
				using func_t = decltype(&RecipeBuildCount::Count);
				static REL::Relocation<func_t> func{ REL::VariantID(438214, 0, 0x20F6C0) };  // VR: checked
				return func(this, a_component, a_count);
			}

			// members
			bool*           useScaledCount;  // 00 - the counts are multiplied by the setting for scrap
			TESObjectREFR** container;       // 08 - what holds the components
			bool*           hasMaterials;    // 10 - cleared when one is missing
			std::uint32_t*  buildLimit;      // 18 - lowered to what the component allows
		};
		static_assert(sizeof(RecipeBuildCount) == 0x20);

		/**
		 * Picks the power source a wire would tie to, out of the references under the crosshair. Its fields are not
		 * mapped.
		 */
		class FindCurrentPowerGenerator
		{
		public:
		};

		/**
		 * Picks the thing the player could move, out of the references under the crosshair. Its fields are not mapped.
		 */
		class FindWorkshopEditItem
		{
		public:
		};

		/**
		 * What GetSnappedReferenceAE finds next to a connect point.
		 */
		enum class SnapResult : std::uint32_t
		{
			kNothing = 0,
			kItem = 1,          // an item, with no connect point of its own to join
			kConnectPoint = 2,  // an item whose connect point joins
			kStatic = 3         // something that stands there for good
		};

		/**
		 * Moves what the player places in workshop mode up or down: a_step times the speed setting, unless it can't go
		 * there. The first argument isn't read.
		 */
		inline void UpdateItemVerticalDistance(void* a_unused, bool a_up, float a_step)
		{
			using func_t = decltype(&UpdateItemVerticalDistance);
			static REL::Relocation<func_t> func{ REL::VariantID(417500, 2195141, 0x21AD40) };  // VR: checked
			return func(a_unused, a_up, a_step);
		}

		/**
		 * Looks for the item the player points at in workshop mode, and for the generator it belongs to. Update calls
		 * it.
		 */
		inline void UpdateForegroundReferenceJob(const ContextData& a_context)
		{
			using func_t = decltype(&UpdateForegroundReferenceJob);
			static REL::Relocation<func_t> func{ REL::VariantID(882546, 2194909, 0x202550) };  // VR: checked
			return func(a_context);
		}

		/**
		 * Switches the workshop between moving the item the player holds and adjusting it, and moves the item to where
		 * that puts it.
		 */
		inline void SetAdjustmentMode(const ContextData& a_context, bool a_adjust)
		{
			using func_t = decltype(&SetAdjustmentMode);
			static REL::Relocation<func_t> func{ REL::VariantID(58338, 2195143, 0x21ADE0) };  // VR: checked
			return func(a_context, a_adjust);
		}

		/**
		 * Turns the item the player holds in workshop mode; a_amount from 0 to 1 is how fast. With several places to
		 * snap to it goes to the next one instead, when a_step is set.
		 */
		inline void UpdateItemZRot(bool a_positive, float a_amount, bool a_step)
		{
			using func_t = decltype(&UpdateItemZRot);
			static REL::Relocation<func_t> func{ REL::VariantID(1144472, 2195211, 0x227CD0) };  // VR: checked
			return func(a_positive, a_amount, a_step);
		}

		/**
		 * GetSnappedReference of 1.10.984 and later, which says in a_result what it met within a_distance of the
		 * point.
		 */
		[[nodiscard]] inline TESObjectREFR* GetSnappedReferenceAE(TESObjectREFR* a_ref, const NiPoint3& a_point, bhkWorld* a_world, SnapResult& a_result, float a_distance)
		{
			using func_t = decltype(&GetSnappedReferenceAE);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2195571, 0) };  // VR: broken (VR has GetSnappedReference)
			return func(a_ref, a_point, a_world, a_result, a_distance);
		}

		/**
		 * How often a recipe can be built from what a container holds, in a_count: 0 for a recipe without components.
		 * a_scaled multiplies the components by the setting for scrap. False when a component is missing. 1.10.163 and
		 * FO4VR have it inlined around RecipeBuildCount. The name is ours.
		 */
		[[nodiscard]] inline bool GetRecipeBuildCount(const BGSConstructibleObject* a_recipe, TESObjectREFR* const& a_container, bool a_scaled, std::uint32_t& a_count)
		{
			using func_t = decltype(&GetRecipeBuildCount);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2195563, 0) };  // VR: broken (VR has none)
			return func(a_recipe, a_container, a_scaled, a_count);
		}

		/**
		 * FO4VR's RegisterForPickRefChangeEvent for what the primary wand points at.
		 */
		inline void RegisterForPrimaryPickRefChangeEventVR(BSTEventSink<PrimaryPickRefUpdateEvent>* a_sink)
		{
			using func_t = decltype(&RegisterForPrimaryPickRefChangeEventVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x203970) };  // VR: checked
			return func(a_sink);
		}

		/**
		 * Undoes RegisterForPrimaryPickRefChangeEventVR.
		 */
		inline void UnregisterForPrimaryPickRefChangeEventVR(BSTEventSink<PrimaryPickRefUpdateEvent>* a_sink)
		{
			using func_t = decltype(&UnregisterForPrimaryPickRefChangeEventVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2039A0) };  // VR: checked
			return func(a_sink);
		}

		/**
		 * Builds the workshop menu's tree of categories from the recipes. 1.10.984 and later have it inlined.
		 */
		inline void BuildWorkShopMenuNodeTree()
		{
			using func_t = decltype(&BuildWorkShopMenuNodeTree);
			static REL::Relocation<func_t> func{ REL::RelocationID(1515994, 0) };  // VR: checked
			return func();
		}

		/**
		 * Ties a placed thing to the power of the things it has snapped to.
		 */
		inline void CheckSnappedPowerConnections(ContextData& a_context, TESObjectREFR& a_ref, PlacementItemData& a_item)
		{
			using func_t = decltype(&CheckSnappedPowerConnections);
			static REL::Relocation<func_t> func{ REL::RelocationID(1169064, 2195213) };  // VR: checked
			return func(a_context, a_ref, a_item);
		}

		/**
		 * Gives the player the holotape out of a terminal that is scrapped or stored.
		 */
		inline void FindAndRemoveHolotapeFromTerminal(TESObjectREFR& a_terminal)
		{
			using func_t = decltype(&FindAndRemoveHolotapeFromTerminal);
			static REL::Relocation<func_t> func{ REL::RelocationID(1271194, 2195190) };  // VR: tested
			return func(a_terminal);
		}

		/**
		 * Takes a scrapped or stored thing out of the workshop: its wires, its links and its place in the workshop's list. a_attachedWire: it is
		 * a wire that goes with the thing it hangs on, so the workshop's connections are left alone.
		 */
		inline void FinishDestroyItem(ContextData& a_context, NiPointer<TESObjectREFR>& a_ref, bool a_attachedWire)
		{
			using func_t = decltype(&FinishDestroyItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(798394, 2195123) };  // VR: checked
			return func(a_context, a_ref, a_attachedWire);
		}

		/**
		 * Collects the workshop's recipes by the thing each makes.
		 */
		inline void InitItemRecipeMaps()
		{
			using func_t = decltype(&InitItemRecipeMaps);
			static REL::Relocation<func_t> func{ REL::RelocationID(1115139, 2195188) };  // VR: checked
			return func();
		}

		/**
		 * Asks for the selected thing to be scrapped. False when it can't be.
		 */
		[[nodiscard]] inline bool RequestScrapPlacementItem(ContextData& a_context)
		{
			using func_t = decltype(&RequestScrapPlacementItem);
			static REL::Relocation<func_t> func{ REL::VariantID(1292439, 2194966, 0x204C40) };  // VR: checked
			return func(a_context);
		}

		/**
		 * Looks for the power source under the crosshair and highlights it. The engine's is a template,
		 * UpdateForegroundReference<FindCurrentPowerGenerator>; this name is ours.
		 */
		inline void UpdateForegroundPowerGenerator(FindCurrentPowerGenerator& a_finder, ContextData& a_context, bool a_lineOfSight)
		{
			using func_t = decltype(&UpdateForegroundPowerGenerator);
			static REL::Relocation<func_t> func{ REL::RelocationID(326169, 2195312) };  // VR: checked
			return func(a_finder, a_context, a_lineOfSight);
		}

		/**
		 * Looks for the thing under the crosshair that could be moved and highlights it. The engine's is a template,
		 * UpdateForegroundReference<FindWorkshopEditItem>; this name is ours.
		 */
		inline void UpdateForegroundEditItem(FindWorkshopEditItem& a_finder, ContextData& a_context, bool a_lineOfSight)
		{
			using func_t = decltype(&UpdateForegroundEditItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1411424, 2195314) };  // VR: checked
			return func(a_finder, a_context, a_lineOfSight);
		}

		/**
		 * Moves the thing that is being placed.
		 */
		inline void UpdatePlacementItemTransl(NiPoint3& a_position, ContextData& a_context)
		{
			using func_t = decltype(&UpdatePlacementItemTransl);
			static REL::Relocation<func_t> func{ REL::RelocationID(1087215, 2195136) };  // VR: checked
			return func(a_position, a_context);
		}

		/**
		 * Which add-on a category or an item of the workshop menu came with, for the mark beside it: 0 for the base
		 * game, another number when the node's items come from several.
		 */
		[[nodiscard]] inline std::uint32_t GetWorkshopMenuNodeOriginFileIndex(const WorkshopMenuNode& a_node)
		{
			using func_t = decltype(&GetWorkshopMenuNodeOriginFileIndex);
			static REL::Relocation<func_t> func{ REL::VariantID(454847, 2225018, 0xC09E80) };  // VR: checked
			return func(a_node);
		}

		/**
		 * Whether a settlement counts a reference as a resource: a bed, a settler, or anything with a value the workshop adds up.
		 */
		[[nodiscard]] inline bool IsResourceObject(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&IsResourceObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(1186896, 2194917) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * Whether two references of a settlement are on the same power grid.
		 */
		[[nodiscard]] inline bool HaveSharedPowerGrid(TESObjectREFR& a_first, TESObjectREFR& a_second)
		{
			using func_t = decltype(&HaveSharedPowerGrid);
			static REL::Relocation<func_t> func{ REL::RelocationID(423908, 2194925) };  // VR: tested
			return func(a_first, a_second);
		}

		/**
		 * Whether workshop mode could pick up a reference: it can be scrapped or built. 1.10.984 and later have it inlined where they
		 * ask: a hook on it sees nothing there.
		 */
		[[nodiscard]] inline bool ItemCanBeMoved(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&ItemCanBeMoved);
			static REL::Relocation<func_t> func{ REL::RelocationID(956033, 2195165) };  // VR: tested
			return func(a_ref);
		}
	}

	namespace SplineUtils
	{
		/**
		 * The slack of a wire whose ends are sqrt(a_squaredLength) apart: fWorkshopSplineMinSlack, rising linearly to
		 * fWorkshopSplineMaxSlack at fWorkshopWireMaxLength. The argument is squared (the code compares it with the
		 * setting squared); its name is ours.
		 */
		[[nodiscard]] inline float GetSplineSlack(float a_squaredLength)
		{
			using func_t = decltype(&SplineUtils::GetSplineSlack);
			static REL::Relocation<func_t> func{ REL::RelocationID(770387, 2195065) };  // VR: tested
			return func(a_squaredLength);
		}

		/**
		 * Shapes a_wire as the spline between a_endpoint1 and a_endpoint2 (each with its link type, 0 for a wire) in
		 * the workshop of a_context; false when it can't. f4sevr's FinalizeWireLink.
		 */
		inline bool UpdateSpline(Workshop::ContextData* a_context, TESObjectREFR& a_wire, TESObjectREFR& a_endpoint1, std::uint32_t a_linkType1, TESObjectREFR& a_endpoint2, std::uint32_t a_linkType2)
		{
			using func_t = decltype(&SplineUtils::UpdateSpline);
			static REL::Relocation<func_t> func{ REL::RelocationID(1150803, 2195071) };  // VR: tested
			return func(a_context, a_wire, a_endpoint1, a_linkType1, a_endpoint2, a_linkType2);
		}
	}

	namespace TerminalUtils
	{
		/**
		 * Links a_ref to the terminals it is wired to, so they can control it. f4sevr's LinkPower4_Internal.
		 */
		inline void EstablishTerminalLinks(TESObjectREFR& a_ref)
		{
			using func_t = decltype(&TerminalUtils::EstablishTerminalLinks);
			static REL::Relocation<func_t> func{ REL::RelocationID(608512, 2195102) };  // VR: tested
			return func(a_ref);
		}
	}
}
