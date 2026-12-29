#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/GridCellArray.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/Bethesda/TESWorldSpace.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class CellLoaderTask;

	enum class IO_TASK_PRIORITY;

	class BGSLocation;

	namespace BSResource
	{
		namespace Archive2
		{
			class StreamOpenedEvent;
		}
	}

	class BSCullingProcess;
	class GridDistantArray;
	class ImageSpaceModifierInstance;
	class LoadedAreaBound;
	class NavMeshInfoMap;
	class NiAVObject;
	class NiDirectionalLight;
	class NiFogProperty;
	class NiNode;
	class NiTexture;
	class QueuedFile;
	class Sky;
	class TESActorBase;
	class TESLandTexture;
	class TESRegion;
	class bhkWorld;

	namespace BSJobs
	{
		class JobList;
	}

	struct PositionPlayerEvent;

	// The game's world manager: the cells around the player and the world they are in.
	/**
	 * Loads the exterior cells around the player, on its own thread.
	 */
	class ExteriorCellLoader
	{
	public:
		/**
		 * A cell to load. An interior has pCell only, an exterior its world and its place in the grid.
		 */
		struct CELL_LOAD_DATA
		{
		public:
			// members
			TESWorldSpace* world;     // 00
			TESObjectCELL* cell;      // 08
			std::int32_t   x;         // 10
			std::int32_t   y;         // 14
			std::uint32_t  state;     // 18
			bool           full3D;    // 1C
			bool           interior;  // 1D
			bool           preload;   // 1E
		};
		static_assert(sizeof(CELL_LOAD_DATA) == 0x20);

		/**
		 * Finds or makes the cell and loads its records, its land and its 3D.
		 */
		static void LoadCellData(CELL_LOAD_DATA& a_data)
		{
			using func_t = decltype(&ExteriorCellLoader::LoadCellData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1133249, 2199881) };  // VR: checked
			return func(a_data);
		}

		/**
		 * The one object, which ExteriorCellLoader::Initialize makes.
		 */
		[[nodiscard]] static ExteriorCellLoader* GetSingleton()
		{
			static REL::Relocation<ExteriorCellLoader**> singleton{ REL::RelocationID(1227199, 2690786, 1227199, 4798075) };  // VR: tested
			return *singleton;
		}

		// members
		BSReadWriteLock                                      mapLock;      // 00
		BSTHashMap<std::uint32_t, NiPointer<CellLoaderTask>> queuedCells;  // 08 - by the cell's place in the grid
	};

	class __declspec(novtable) TES :
		public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>,  // 000
		public BSTEventSink<PositionPlayerEvent>                       // 008
	{
	public:
		static constexpr auto RTTI{ RTTI::TES };
		static constexpr auto VTABLE{ VTABLE::TES };

		using TACCallbackFunc_t = void(TESObjectCELL*, void*, void*);

		enum class PICKWORLD_NODE
		{
			kActors = 1 << 0,
			kMarkers = 1 << 1,
			kLand = 1 << 2,
			kStatic = 1 << 3,
			kActive = 1 << 4,
			kAll = kActors | kMarkers | kLand | kStatic | kActive
		};

		// Which cells a test of all cells goes through
		enum class TACMode
		{
			kAll = 0,
			kMainWorldOnly = 1,
			kOtherWorldsOnly = 2,
			kInteriorsOnly = 3,
			kSpecifiedWorldOnly = 4
		};

		enum class TAC_CONTROL : std::uint32_t
		{
			kStop = static_cast<std::underlying_type_t<TAC_CONTROL>>(-1),
			kContinue = 0,
			kAllStandard = 1,
			kInteriorsStandard = 2,
			kStartInCurrentCell = 3,
			kAllSaves = 4,
			kAllSavesAfterChangingObjects = 5,
			kAllRenderTest = 6,
			kInteriorsRenderTest = 7,
			kRegionFilter = 8,
			kAllFileUsage = 9,
			kAllGraphicsTest = 10,
			kAllGraphicsTestLimited = 11
		};

		// The particle objects kept to be used again, by the model they are copies of
		struct ParticleObjectCache
		{
		public:
			// members
			NiPointer<NiAVObject>  model;   // 00
			NiPointer<NiAVObject>* clones;  // 08 - three of them
			ParticleObjectCache*   next;    // 10
		};
		static_assert(sizeof(ParticleObjectCache) == 0x18);

		virtual ~TES();  // 00

		// override (BSTEventSink<BSResource::Archive2::StreamOpenedEvent>)
		BSEventNotifyControl ProcessEvent(const BSResource::Archive2::StreamOpenedEvent& a_event, BSTEventSource<BSResource::Archive2::StreamOpenedEvent>* a_source) override;  // 01

		// override (BSTEventSink<PositionPlayerEvent>)
		BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& a_event, BSTEventSource<PositionPlayerEvent>* a_source) override;  // 01

		// Address Library ID of TES's constructor, which FalloutVRESL hooks (VR 0xF4740). It runs once, at start.
		static constexpr REL::RelocationID CtorID{ 1227, 2192014 };

		[[nodiscard]] static TES* GetSingleton()
		{
			static REL::Relocation<TES**> singleton{ REL::RelocationID(1194835, 2698044) };  // VR: tested
			return *singleton;
		}

		// Whether the player's collision is off, as the console's tcl leaves it with no reference selected.
		// The game keeps it across a load until it quits.
		[[nodiscard]] static bool IsCollisionDisabled()
		{
			static REL::Relocation<bool*> collisionDisabled{ REL::RelocationID(1206662, 2689031, 1206662, 4796317) };  // VR: tested
			return *collisionDisabled;
		}

		// Flips the player's collision and applies it to the current cell's or worldspace's physics world,
		// as the console's tcl does with no reference selected.
		void ToggleCollision()
		{
			using func_t = decltype(&TES::ToggleCollision);
			static REL::Relocation<func_t> func{ REL::RelocationID(551325, 2192101) };  // VR: tested
			return func(this);
		}

		// Culls the rooms and multibounds the camera of a_cullingProcess can't see into.
		void UpdateMultiBoundVisibility(BSCullingProcess* a_cullingProcess)
		{
			using func_t = decltype(&TES::UpdateMultiBoundVisibility);
			static REL::Relocation<func_t> func{ REL::VariantID(1281872, 2192134, 0xFE100) };  // VR: checked
			return func(this, a_cullingProcess);
		}

		// Calls a_callback on each reference of the loaded world, as the engine walks them: the interior cell's, or those of
		// the attached cells around the player and then of the world's sky cell. kStop ends the walk and is returned. The
		// cell's references are locked meanwhile: don't wait for another thread in the callback.
		BSContainer::ForEachResult ForEachReference(const std::function<BSContainer::ForEachResult(TESObjectREFR*)>& a_callback)
		{
			return ForEachLoadedCell([&](TESObjectCELL& a_cell) {
				return a_cell.ForEachReference(a_callback);
			});
		}

		// The same for the references within a_radius of a_origin; with no radius above 0, for all of them.
		BSContainer::ForEachResult ForEachReferenceInRange(const NiPoint3& a_origin, float a_radius, const std::function<BSContainer::ForEachResult(TESObjectREFR*)>& a_callback)
		{
			if (a_radius <= 0.0f) {
				return ForEachReference(a_callback);
			}
			return ForEachLoadedCell([&](TESObjectCELL& a_cell) {
				// a cell of the grid holds only references inside its square; the sky cell's and an interior's are anywhere
				const auto* corner = &a_cell == interiorCell || (worldSpace && &a_cell == worldSpace->skyCell) ? nullptr : a_cell.GetCoordinates();
				if (corner && (a_origin.x + a_radius < corner->worldX || a_origin.x - a_radius > corner->worldX + CELL_SIZE || a_origin.y + a_radius < corner->worldY || a_origin.y - a_radius > corner->worldY + CELL_SIZE)) {
					return BSContainer::ForEachResult::kContinue;
				}
				return a_cell.ForEachReferenceInRange(a_origin, a_radius, a_callback);
			});
		}

		// The same around a reference, which is one of them.
		BSContainer::ForEachResult ForEachReferenceInRange(const TESObjectREFR* a_ref, float a_radius, const std::function<BSContainer::ForEachResult(TESObjectREFR*)>& a_callback)
		{
			return ForEachReferenceInRange(a_ref->GetPosition(), a_radius, a_callback);
		}

		/**
		 * Whether a cell is loaded: attaching or attached, or with a_attachedOnly false also loading, loaded or detaching.
		 */
		[[nodiscard]] bool IsCellLoaded(const TESObjectCELL* a_cell, bool a_attachedOnly) const
		{
			using func_t = decltype(&TES::IsCellLoaded);
			static REL::Relocation<func_t> func{ REL::RelocationID(1566182, 2192040) };  // VR: tested
			return func(this, a_cell, a_attachedOnly);
		}

		/**
		 * How many exterior cells the engine keeps: the INI setting uExterior Cell Buffer:General.
		 */
		[[nodiscard]] static std::uint32_t GetExteriorBufferSize()
		{
			using func_t = decltype(&TES::GetExteriorBufferSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(185983, 2192113) };  // VR: checked
			return func();
		}

		/**
		 * Frees what the memory manager can of the released objects and the compacting store, as between cell loads.
		 */
		void PurgeBufferedCells()
		{
			using func_t = decltype(&TES::PurgeBufferedCells);
			static REL::Relocation<func_t> func{ REL::RelocationID(1075115, 2192036) };  // VR: checked
			return func(this);
		}

		/**
		 * Cancels the exterior cells queued to load in the background and pauses the BGSDynamicPersistenceManager, for loading
		 * cells on the calling thread (TESWorldSpace::LoadCell). The pause is counted: each call needs one
		 * ResumeMasterFileLoads, on every way out. this isn't read.
		 */
		void CancelMasterFileLoads()
		{
			using func_t = decltype(&TES::CancelMasterFileLoads);
			static REL::Relocation<func_t> func{ REL::RelocationID(303135, 2192061) };  // VR: verified
			return func(this);
		}

		/**
		 * Ends one CancelMasterFileLoads. The last one queues the persistence manager's waiting tasks; the canceled cell
		 * loads aren't queued again here. this isn't read.
		 */
		void ResumeMasterFileLoads()
		{
			using func_t = decltype(&TES::ResumeMasterFileLoads);
			static REL::Relocation<func_t> func{ REL::RelocationID(37029, 2192062) };  // VR: verified
			return func(this);
		}

		/**
		 * Makes a_world the loaded world: unloads the old one's cells, makes the new one's portal graph and attaches
		 * its sky cell.
		 */
		void SetWorldSpace(TESWorldSpace* a_world, bool a_initPositionVars)
		{
			using func_t = decltype(&TES::SetWorldSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(1217659, 2192046) };  // VR: tested
			return func(this, a_world, a_initPositionVars);
		}

		/**
		 * The world the loaded cells are in (worldSpace), null in an interior.
		 */
		[[nodiscard]] TESWorldSpace* GetWorldSpace() const
		{
			using func_t = decltype(&TES::GetWorldSpace);
			static REL::Relocation<func_t> func{ REL::RelocationID(778800, 2192045) };  // VR: tested
			return func(this);
		}

		/**
		 * How many interior cells the engine keeps: the INI setting uInterior Cell Buffer:General.
		 */
		[[nodiscard]] static std::uint32_t GetInteriorBufferSize()
		{
			using func_t = decltype(&TES::GetInteriorBufferSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(624672, 2192114) };  // VR: checked
			return func();
		}

		/**
		 * The engine's static array of transition cells, whose references QueueReferencesForAttachedCells queues as well.
		 */
		[[nodiscard]] static BSTArray<TESObjectCELL*>* QTransitionCellA()
		{
			using func_t = decltype(&TES::QTransitionCellA);
			static REL::Relocation<func_t> func{ REL::VariantID(1063195, 2192115, 0xFCEF0) };  // VR: checked
			return func();
		}

		/**
		 * Unloads the buffered cell that was used longest ago; false when none can go.
		 */
		bool ClearOldestBufferedCell()
		{
			using func_t = decltype(&TES::ClearOldestBufferedCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(13727, 2192031) };  // VR: tested
			return func(this);
		}

		/**
		 * Detaches the cells of the grid (gridCells), with the queues of cells to attach and detach off meanwhile.
		 */
		void DetachGridCells()
		{
			using func_t = decltype(&TES::DetachGridCells);
			static REL::Relocation<func_t> func{ REL::VariantID(98738, 2192160, 0x100110) };  // VR: checked
			return func(this);
		}

		/**
		 * Puts the references of the attached cells (the interior, or the grid's and the world's sky cell) and of the
		 * transition cells (QTransitionCellA) on the load queue.
		 */
		void QueueReferencesForAttachedCells()
		{
			using func_t = decltype(&TES::QueueReferencesForAttachedCells);
			static REL::Relocation<func_t> func{ REL::RelocationID(358322, 2192116) };  // VR: checked
			return func(this);
		}

		/**
		 * One pass of BSTextureDB::PurgeUnusedTextures(false) when a_force or TES's byte at 0xCA is set; else nothing.
		 */
		void CleanUpUnusedTextures(bool a_force)
		{
			using func_t = decltype(&TES::CleanUpUnusedTextures);
			static REL::Relocation<func_t> func{ REL::RelocationID(1185243, 2192028) };  // VR: tested
			return func(this, a_force);
		}

		/**
		 * The frame's update of the attached cells' managed nodes: the interior's, else the grid's
		 * (GridCellArray::UpdateManagedNodes), on a_jobs when given. BSJobs::JobList isn't declared.
		 */
		void UpdateCellAnimations(BSJobs::JobList* a_jobs)
		{
			using func_t = decltype(&TES::UpdateCellAnimations);
			static REL::Relocation<func_t> func{ REL::VariantID(480366, 2192029, 0xF6860) };  // VR: checked
			return func(this, a_jobs);
		}

		/**
		 * Closes the open menus and shows the loading screen for a_location, which may be null. HideLoadingMenu ends it.
		 */
		void ShowLoadingMenu(BGSLocation* a_location, bool a_loadingToInterior, bool a_simpleView)
		{
			using func_t = decltype(&TES::ShowLoadingMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(370540, 2192090) };  // VR: tested
			return func(this, a_location, a_loadingToInterior, a_simpleView);
		}

		/**
		 * Ends the loading screen ShowLoadingMenu shows.
		 */
		void HideLoadingMenu(BGSLocation* a_location, bool a_skipAutoFadeUp, float a_fadeDuration, bool a_forceCloseFader)
		{
			using func_t = decltype(&TES::HideLoadingMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(874976, 2192091) };  // VR: tested
			return func(this, a_location, a_skipAutoFadeUp, a_fadeDuration, a_forceCloseFader);
		}

		/**
		 * The land texture at a position in the loaded cells; null without land.
		 */
		[[nodiscard]] TESLandTexture* GetLandTexture(const NiPoint3& a_position)
		{
			using func_t = decltype(&TES::GetLandTexture);
			static REL::Relocation<func_t> func{ REL::RelocationID(549652, 2192076) };  // VR: verified
			return func(this, a_position);
		}

		/**
		 * The material ID of the ground at a position; 0 for none.
		 */
		[[nodiscard]] std::uint32_t GetMaterialType(const NiPoint3& a_position)
		{
			using func_t = decltype(&TES::GetMaterialType);
			static REL::Relocation<func_t> func{ REL::RelocationID(480596, 2192081) };  // VR: tested
			return func(this, a_position);
		}

		/**
		 * The cell the loaded area is around: the interior, else the grid's middle cell; null while none is loaded.
		 */
		[[nodiscard]] TESObjectCELL* GetCurrentCell() const
		{
			using func_t = decltype(&TES::GetCurrentCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1260112, 2192017) };  // VR: tested
			return func(this);
		}

		/**
		 * The exterior cell at cell coordinates (world units / 4096, rounded down) in the loaded world: from the grid,
		 * else TESDataHandler::GetCellFromCellCoord, which doesn't create one. Null in an interior or without a cell there.
		 */
		[[nodiscard]] TESObjectCELL* GetGridCellCell(std::int32_t a_cellX, std::int32_t a_cellY) const
		{
			using func_t = decltype(&TES::GetGridCellCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1383837, 2192050) };  // VR: tested
			return func(this, a_cellX, a_cellY);
		}

		/**
		 * The land's height under a_position in the loaded exterior: false, and a_height -2048, where the cell or its
		 * land isn't loaded.
		 */
		[[nodiscard]] bool GetLandHeight(const NiPoint3& a_position, float& a_height) const
		{
			using func_t = decltype(&TES::GetLandHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(58595, 2192072) };  // VR: verified
			return func(this, a_position, a_height);
		}

		/**
		 * The priority the engine queues a_cell's models at (ModelLoader::QueueReference): 1 for an interior, by distance
		 * from the grid's middle or a_position's cell for an exterior, 5 for a null cell or one of the other kind than loaded.
		 */
		[[nodiscard]] IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* a_cell, const NiPoint3* a_position) const
		{
			using func_t = decltype(&TES::GetCellPriority);
			static REL::Relocation<func_t> func{ REL::RelocationID(665767, 2192052) };  // VR: tested
			return func(this, a_cell, a_position);
		}

		/**
		 * Leaves the loaded area and loads the interior a_cell around a_position. PlayerCharacter's cell changes call it:
		 * it doesn't move the player.
		 */
		void LoadInterior(TESObjectCELL* a_cell, const NiPoint3* a_position)
		{
			using func_t = decltype(&TES::LoadInterior);
			static REL::Relocation<func_t> func{ REL::RelocationID(1096651, 2192047) };  // VR: tested
			return func(this, a_cell, a_position);
		}

		/**
		 * Leaves the loaded interior for worldSpace's cells around a_position, as LoadInterior: it doesn't move the player.
		 */
		void LeaveInterior(const NiPoint3* a_position)
		{
			using func_t = decltype(&TES::LeaveInterior);
			static REL::Relocation<func_t> func{ REL::RelocationID(1386854, 2192048) };  // VR: tested
			return func(this, a_position);
		}

		/**
		 * Whether the loading screen is open: ShowLoadingMenu sets it, HideLoadingMenu clears it. Read only.
		 */
		[[nodiscard]] static bool IsLoadingMenuOpen()
		{
			static REL::Relocation<bool*> data{ REL::VariantID(299698, 2689033, 0x5932343, 4796319) };  // VR: tested
			return *data;
		}

		/**
		 * Moves the grid of loaded cells to where the player is, when a shift waits for it.
		 */
		void HandleQueuedLoadedAreaShift()
		{
			using func_t = decltype(&TES::HandleQueuedLoadedAreaShift);
			static REL::Relocation<func_t> func{ REL::VariantID(431181, 2192025, 0xF5DE0) };  // VR: tested
			return func(this);
		}

		/**
		 * The water's height at a position, from its cell or one of the eight around it. The worldspace's distant water where that cell isn't
		 * loaded, the lowest float without water.
		 */
		[[nodiscard]] float GetWaterHeight(const NiPoint3& a_position)
		{
			using func_t = decltype(&TES::GetWaterHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(850586, 2192088) };  // VR: checked
			return func(this, a_position);
		}

		/**
		 * Whether a position is in the grid of loaded cells. Always true in an interior.
		 */
		[[nodiscard]] bool IsCoordInLoadedArea(const NiPoint3& a_position)
		{
			using func_t = decltype(&TES::IsCoordInLoadedArea);
			static REL::Relocation<func_t> func{ REL::RelocationID(1234257, 2192038) };  // VR: tested
			return func(this, a_position);
		}

		/**
		 * Whether a cell is the interior the player is in or in the grid of loaded cells.
		 */
		[[nodiscard]] bool IsCellInLoadedArea(TESObjectCELL* a_cell, bool a_includeQueued)
		{
			using func_t = decltype(&TES::IsCellInLoadedArea);
			static REL::Relocation<func_t> func{ REL::RelocationID(1313551, 2192039) };  // VR: tested
			return func(this, a_cell, a_includeQueued);
		}

		/**
		 * Whether a reference may get its 3D now: neither deleted nor disabled, and no actor whose skeleton is about to be reset.
		 */
		[[nodiscard]] bool CanAttach3D(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TES::CanAttach3D);
			static REL::Relocation<func_t> func{ REL::RelocationID(639872, 2192083) };  // VR: tested
			return func(this, a_ref);
		}

		// members
		GridDistantArray*                                   gridDistant;                    // 010
		GridCellArray*                                      gridCells;                      // 018
		NiNode*                                             objRoot;                        // 020
		NiNode*                                             lodLandRoot;                    // 028
		NiNode*                                             objLODWaterRoot;                // 030
		NiDirectionalLight*                                 objLight;                       // 038
		NiFogProperty*                                      objFog;                         // 040
		std::int32_t                                        currentGridX;                   // 048
		std::int32_t                                        currentGridY;                   // 04C
		std::int32_t                                        currentQueuedX;                 // 050
		std::int32_t                                        currentQueuedY;                 // 054
		TESObjectCELL*                                      interiorCell;                   // 058 - null in an exterior
		TESObjectCELL**                                     interiorBuffer;                 // 060
		TESObjectCELL**                                     exteriorBuffer;                 // 068
		std::uint32_t                                       tempInteriorBufferSize;         // 070
		std::uint32_t                                       tempExteriorBufferSize;         // 074
		std::int32_t                                        saveGridX;                      // 078
		std::int32_t                                        saveGridY;                      // 07C
		TACCallbackFunc_t*                                  tacCallbackFunc;                // 080
		void*                                               tacCallbackData;                // 088
		TESRegion*                                          tacRegionFilter;                // 090
		Sky*                                                sky;                            // 098
		BSSimpleList<NiPointer<ImageSpaceModifierInstance>> activeImageSpaceModifiers;      // 0A0
		std::uint32_t                                       totalToLoad;                    // 0B0
		std::uint32_t                                       loaded;                         // 0B4
		std::uint64_t                                       cellCaptureStartTime;           // 0B8
		bool                                                disablePercentageUpdate;        // 0C0
		bool                                                showLANDborders;                // 0C1
		bool                                                fadeWhenLoading;                // 0C2
		bool                                                forceUpdateMultiBoundExterior;  // 0C3
		bool                                                collisionBoxes;                 // 0C4
		bool                                                runningCellTests;               // 0C5
		bool                                                runningCellTests2;              // 0C6
		bool                                                runningGraphicsTests;           // 0C7
		bool                                                runningCellListGraphicsTests;   // 0C8
		bool                                                runningSubmergedObjectTest;     // 0C9
		bool                                                allowUnusedPurge;               // 0CA
		float                                               cellDeltaX;                     // 0CC
		float                                               cellDeltaY;                     // 0D0
		TESWorldSpace*                                      worldSpace;                     // 0D8
		BSTArray<BSTTuple<TESActorBase*, std::uint16_t>>    deadCount;                      // 0E0
		NiPointer<QueuedFile>                               preloadedAddonNodes;            // 0F8
		NiPointer<NiTexture>                                bloodDecalPreload1;             // 100
		NiPointer<QueuedFile>                               preloadedForms;                 // 108
		NiPointer<QueuedFile>                               preloadedDefaultModels;         // 110
		ParticleObjectCache*                                particleCacheHead;              // 118
		std::uint32_t                                       placeableWaterCount;            // 120
		NavMeshInfoMap*                                     navMeshInfoMap;                 // 128
		NiPointer<LoadedAreaBound>                          loadedAreaBound;                // 130

	private:
		// the side of an exterior cell, in game units
		static constexpr float CELL_SIZE = 4096.0f;

		// The cells whose references are in the loaded world, in the engine's order
		template <class F>
		BSContainer::ForEachResult ForEachLoadedCell(F a_visit)
		{
			using enum BSContainer::ForEachResult;
			if (interiorCell) {
				return a_visit(*interiorCell);
			}
			const auto length = gridCells ? gridCells->dimension : 0;
			for (std::uint32_t x = 0; x < length; ++x) {
				for (std::uint32_t y = 0; y < length; ++y) {
					if (auto* cell = gridCells->GetCell(x, y); cell && cell->IsAttached() && a_visit(*cell) == kStop) {
						return kStop;
					}
				}
			}
			auto* skyCell = worldSpace ? worldSpace->GetSkyCell() : nullptr;
			return skyCell && skyCell->IsAttached() ? a_visit(*skyCell) : kContinue;
		}
	};
	static_assert(sizeof(TES) == 0x138);

	// The physics world the exterior cells share; an interior cell has its own (TESObjectCELL::GetbhkWorld finds either).
	class ExteriorCellSingleton :
		public BSTSingletonExplicit<ExteriorCellSingleton>
	{
	public:
		[[nodiscard]] static ExteriorCellSingleton* GetSingleton()
		{
			static REL::Relocation<ExteriorCellSingleton**> singleton{ REL::RelocationID(128691, 2689084, 128691, 4796370) };  // VR: tested
			return *singleton;
		}

		// members
		NiPointer<bhkWorld> exteriorWorld;  // 00
	};
	static_assert(sizeof(ExteriorCellSingleton) == 0x8);

	// What the engine walks a cell's references with to cull their markers.
	struct SetCullMarkersFunctor
	{
	public:
		// members
		bool cull;  // 00
	};
	static_assert(sizeof(SetCullMarkersFunctor) == 0x1);
}
