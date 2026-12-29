#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/FormComponents.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTMap.h"

namespace RE
{
	class BGSTerrainManager;
	class BSMultiBoundNode;
	class BSPortalGraph;
	class NiNode;
	class QueuedPromoteLargeReferencesTask;

	struct WORLD_MAP_DATA
	{
	public:
		// members
		std::uint32_t usableWidth;   // 00
		std::uint32_t usableHeight;  // 04
		std::int16_t  nwCellX;       // 08
		std::int16_t  nwCellY;       // 0A
		std::int16_t  seCellX;       // 0C
		std::int16_t  seCellY;       // 0E
	};
	static_assert(sizeof(WORLD_MAP_DATA) == 0x10);

	struct WORLD_MAP_OFFSET_DATA
	{
	public:
		// members
		float mapScale;    // 00
		float mapOffsetX;  // 04
		float mapOffsetY;  // 08
		float mapOffsetZ;  // 0C
	};
	static_assert(sizeof(WORLD_MAP_OFFSET_DATA) == 0x10);

	class BGSLargeRefData
	{
	public:
		struct REF_CELL_DATA
		{
		public:
			// members
			std::uint32_t refID;          // 0
			std::uint32_t parentCellKey;  // 4
		};
		static_assert(sizeof(REF_CELL_DATA) == 0x8);

		/**
		 * Frees the lists of overlapping large references and empties the map that holds them.
		 */
		void ClearAllOverlapData()
		{
			using func_t = decltype(&BGSLargeRefData::ClearAllOverlapData);
			static REL::Relocation<func_t> func{ REL::RelocationID(798592, 2199503) };  // VR: tested
			return func(this);
		}

		// members
		BSTHashMap<std::uint32_t, BSTArray<REF_CELL_DATA>*>                    cellOverlappingRefMap;  // 00
		BSTHashMap<std::uint32_t, NiPointer<QueuedPromoteLargeReferencesTask>> cellPromoteTaskMap;     // 30
	};
	static_assert(sizeof(BGSLargeRefData) == 0x60);

	// A place in a cell or a worldspace, as a plugin's records have it.
	struct WORLD_LOCATION
	{
	public:
		// members
		TESForm* locationForm;  // 00
		NiPoint3 locPt;         // 08
		float    zRot;          // 14
	};
	static_assert(sizeof(WORLD_LOCATION) == 0x18);

	class __declspec(novtable) TESWorldSpace :
		public TESForm,      // 000
		public TESFullName,  // 020
		public TESTexture    // 030
	{
	public:
		static constexpr auto RTTI{ RTTI::TESWorldSpace };
		static constexpr auto VTABLE{ VTABLE::TESWorldSpace };
		static constexpr auto FORM_ID{ ENUM_FORM_ID::kWRLD };

		enum class PARENT_USE_FLAG
		{
			kLand = 1u << 0,
			kLOD = 1u << 1,
			kMap = 1u << 2,
			kWater = 1u << 3,
			kClimate = 1u << 4,

			kSkyCell = 1u << 6
		};

		struct ShortPoint
		{
		public:
			// members
			std::int16_t x;  // 0
			std::int16_t y;  // 2
		};
		static_assert(sizeof(ShortPoint) == 0x4);

		struct OFFSET_DATA
		{
		public:
			// members
			std::uint32_t* cellFileOffsets;  // 00
			std::uint32_t* cellFileSizes;    // 08
			NiPoint2       offsetMinCoords;  // 10
			NiPoint2       offsetMaxCoords;  // 18
			std::uint32_t  fileOffset;       // 20
		};
		static_assert(sizeof(OFFSET_DATA) == 0x28);

		[[nodiscard]] TESWorldSpace* GetParentWorld(PARENT_USE_FLAG a_flags) const noexcept
		{
			return parentUseFlags.all(a_flags) ? parentWorld : nullptr;
		}

		[[nodiscard]] TESWaterForm* GetWaterType() const noexcept
		{
			auto root = this;
			for (auto iter = root; iter; iter = iter->GetParentWorld(PARENT_USE_FLAG::kWater)) {
				root = iter;
			}

			if (root->worldWater) {
				return root->worldWater;
			} else {
				static REL::Relocation<TESWaterForm**> defaultWater{ REL::RelocationID(289864, 2691845, 289864, 4799138) };
				return *defaultWater;
			}
		}

		// Turns a place in the world into one on its map, by the world's map scale and offsets, or back when a_toWorld.
		void AdjustMapMarkerCoord(NiPoint3& a_coord, bool a_toWorld)
		{
			using func_t = decltype(&TESWorldSpace::AdjustMapMarkerCoord);
			static REL::Relocation<func_t> func{ REL::RelocationID(896772, 2202880) };  // VR: tested
			return func(this, a_coord, a_toWorld);
		}

		// The cell of what flies above the world: its parent's when it shares that, made on the first call.
		[[nodiscard]] TESObjectCELL* GetSkyCell()
		{
			using func_t = decltype(&TESWorldSpace::GetSkyCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(903020, 2202924) };  // VR: verified
			return func(this);
		}

		/**
		 * The plugin's cell offset data of this world, made empty (bounds inverted) and kept in offsetDataMap when it has none.
		 * A file is looked up by its thread-safe parent, as GetOffsetData does.
		 */
		OFFSET_DATA* CreateOffsetData(TESFile* a_file)
		{
			using func_t = decltype(&TESWorldSpace::CreateOffsetData);
			static REL::Relocation<func_t> func{ REL::RelocationID(320570, 2202942) };  // VR: tested
			return func(this, a_file);
		}

		/**
		 * Puts a_file's read position on the cell at (a_x, a_y), in cells: by the offset data when the file has it, else by
		 * searching its groups. TESFile::SetOffset opens the file when it is closed. False when the file has no such cell.
		 */
		bool FindCellInFile(TESFile* a_file, std::int32_t a_x, std::int32_t a_y)
		{
			using func_t = decltype(&TESWorldSpace::FindCellInFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(1012650, 2202847) };  // VR: tested
			return func(this, a_file, a_x, a_y);
		}

		/**
		 * The index of the cell at (a_x, a_y) in the file's cellFileOffsets: (x - minX) + (y - minY) * width, the bounds in cells.
		 * -1 when the file has no offset data or the cell is outside it.
		 */
		[[nodiscard]] std::int32_t GetIndexForCellCoord(TESFile* a_file, std::int32_t a_x, std::int32_t a_y)
		{
			using func_t = decltype(&TESWorldSpace::GetIndexForCellCoord);
			static REL::Relocation<func_t> func{ REL::RelocationID(266861, 2202849) };  // VR: tested
			return func(this, a_file, a_x, a_y);
		}

		// The plugin's cell offset data of this world in offsetDataMap, null when it has none.
		[[nodiscard]] OFFSET_DATA* GetOffsetData(TESFile* a_file)
		{
			using func_t = decltype(&TESWorldSpace::GetOffsetData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1384464, 2202941) };  // VR: tested
			return func(this, a_file);
		}

		/**
		 * The loaded cell of a cellMap key ((x << 16) | (y & 0xFFFF)), or null. 1.10.984 and later have no function of the
		 * key: theirs (2192445) takes the cell's x and y and makes the key itself.
		 */
		[[nodiscard]] TESObjectCELL* GetCellFromKey(std::uint32_t a_key)
		{
			if (REL::Module::IsNG()) {
				using place_t = TESObjectCELL* (*)(TESWorldSpace*, std::int32_t, std::int16_t);
				static REL::Relocation<place_t> byPlace{ REL::RelocationID(62736, 2192445) };
				return byPlace(this, static_cast<std::int16_t>(a_key >> 16), static_cast<std::int16_t>(a_key & 0xFFFF));
			}
			using func_t = decltype(&TESWorldSpace::GetCellFromKey);
			static REL::Relocation<func_t> func{ REL::RelocationID(62736, 2192445) };  // VR: tested
			return func(this, a_key);
		}

		/**
		 * The cell at (a_x, a_y), in cells, its data and temporary references read from the plugins on the calling thread; null
		 * when neither the world nor a plugin has one there. A cell whose data is loaded is returned as it is. To load a cell
		 * away from the player, call it between TES::CancelMasterFileLoads and ResumeMasterFileLoads, as the console's cow
		 * does.
		 */
		TESObjectCELL* LoadCell(std::int32_t a_x, std::int32_t a_y)
		{
			using func_t = decltype(&TESWorldSpace::LoadCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(318817, 2202852) };  // VR: tested
			return func(this, a_x, a_y);
		}

		/**
		 * The cellMap key of the cell that holds a point.
		 */
		[[nodiscard]] static std::uint32_t GetKeyForWorldCoord(const NiPoint3& a_point)
		{
			using func_t = decltype(&TESWorldSpace::GetKeyForWorldCoord);
			static REL::Relocation<func_t> func{ REL::RelocationID(375444, 2202887) };  // VR: tested
			return func(a_point);
		}

		/**
		 * The loaded cell that holds a point, or null.
		 */
		[[nodiscard]] TESObjectCELL* GetCellFromWorldCoord(const NiPoint3& a_point)
		{
			using func_t = decltype(&TESWorldSpace::GetCellFromWorldCoord);
			static REL::Relocation<func_t> func{ REL::RelocationID(282116, 2202888) };  // VR: tested
			return func(this, a_point);
		}

		/**
		 * The height of the water at a_point, into a_height, from the loaded cell that holds it
		 * (TESObjectCELL::GetWaterHeight). False, a_height untouched, where no cell is loaded there.
		 */
		bool GetWaterHeight(const NiPoint3& a_point, float& a_height)
		{
			using func_t = decltype(&TESWorldSpace::GetWaterHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(924104, 2202874) };  // VR: verified
			return func(this, a_point, a_height);
		}

		/**
		 * The location of the cell that holds a point, or null.
		 */
		[[nodiscard]] BGSLocation* GetLocationForWorldCoord(const NiPoint3& a_point)
		{
			using func_t = decltype(&TESWorldSpace::GetLocationForWorldCoord);
			static REL::Relocation<func_t> func{ REL::RelocationID(439526, 2202920) };  // VR: tested
			return func(this, a_point);
		}

		/**
		 * The default land height (defaultLandHeight), the parent world's while the world uses its parent's land data.
		 */
		[[nodiscard]] float GetDefaultLandHeight() const
		{
			using func_t = decltype(&TESWorldSpace::GetDefaultLandHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(1110738, 2202871) };  // VR: tested
			return func(this);
		}

		/**
		 * The default water height of the world's cells.
		 */
		[[nodiscard]] float GetDefaultWaterHeight() const
		{
			using func_t = decltype(&TESWorldSpace::GetDefaultWaterHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(139930, 2202872) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool CantTravelFrom() const
		{
			using func_t = decltype(&TESWorldSpace::CantTravelFrom);
			static REL::Relocation<func_t> func{ REL::RelocationID(699981, 2202862) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool PlayerFollowersCantWarpHere() const
		{
			using func_t = decltype(&TESWorldSpace::PlayerFollowersCantWarpHere);
			static REL::Relocation<func_t> func{ REL::RelocationID(606355, 2202864) };  // VR: tested
			return func(this);
		}

		[[nodiscard]] bool GetHasBorderRegion() const
		{
			using func_t = decltype(&TESWorldSpace::GetHasBorderRegion);
			static REL::Relocation<func_t> func{ REL::RelocationID(340181, 2202865) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds a_cell to the world's cell map by its grid place, or makes it the world's persistent cell when it is one; false
		 * when the place is taken.
		 */
		bool AddCell(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&TESWorldSpace::AddCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(707641, 2202891) };  // VR: checked
			return func(this, a_cell);
		}

		/**
		 * Moves a persistent reference into the world's persistent cell, which it makes when there is none.
		 */
		void AddPersistentRef(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::AddPersistentRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(736662, 2202911) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Moves a_ref into the world's sky cell, as for a large reference seen from everywhere.
		 */
		void AddToSky(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::AddToSky);
			static REL::Relocation<func_t> func{ REL::RelocationID(1023611, 2202922) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Takes the world's portal graph out of the scene and frees the references' multibounds. Nothing while something else
		 * holds the graph, too.
		 */
		void ClearPortalGraph()
		{
			using func_t = decltype(&TESWorldSpace::ClearPortalGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(621725, 2202900) };  // VR: checked
			return func(this);
		}

		/**
		 * Makes the world's portal graph and its root node.
		 */
		void CreatePortalGraph()
		{
			using func_t = decltype(&TESWorldSpace::CreatePortalGraph);
			static REL::Relocation<func_t> func{ REL::RelocationID(1367344, 2202899) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether the world has no sky (flags bit 5).
		 */
		[[nodiscard]] bool GetNoSky() const
		{
			using func_t = decltype(&TESWorldSpace::GetNoSky);
			static REL::Relocation<func_t> func{ REL::RelocationID(765446, 2202869) };  // VR: tested
			return func(this);
		}

		/**
		 * The world map data: the parent world's where the world uses its parent's map, else its own.
		 */
		[[nodiscard]] WORLD_MAP_DATA* GetWorldMapData()
		{
			using func_t = decltype(&TESWorldSpace::GetWorldMapData);
			static REL::Relocation<func_t> func{ REL::RelocationID(378446, 2202877) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether a_ref's base object is of a type that stays where it is placed (a static, a tree, furniture, ...).
		 */
		[[nodiscard]] static bool IsFixedRef(const TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::IsFixedRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(660127, 2202904) };  // VR: tested
			return func(a_ref);
		}

		/**
		 * Takes a_cell out of the world's cell map.
		 */
		void ReleaseCell(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&TESWorldSpace::ReleaseCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(773166, 2202892) };  // VR: checked
			return func(this, a_cell);
		}

		/**
		 * Moves a_ref out of the world's sky cell, into the cell at its place.
		 */
		void RemoveFromSky(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::RemoveFromSky);
			static REL::Relocation<func_t> func{ REL::RelocationID(1089454, 2202923) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Takes a_ref out of the world's persistent cell.
		 */
		void RemovePersistentRef(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::RemovePersistentRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(204472, 2202912) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Whether the world has no land (flags bit 4).
		 */
		[[nodiscard]] bool GetNoLand() const
		{
			using func_t = decltype(&TESWorldSpace::GetNoLand);
			static REL::Relocation<func_t> func{ REL::RelocationID(592693, 2202868) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the world has no grass (flags bit 7).
		 */
		[[nodiscard]] bool GetNoGrass() const
		{
			using func_t = decltype(&TESWorldSpace::GetNoGrass);
			static REL::Relocation<func_t> func{ REL::VariantID(937904, 2202870, 0x47C4B0) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the world has no LOD water (flags bit 3).
		 */
		[[nodiscard]] bool GetNoLODWater() const
		{
			using func_t = decltype(&TESWorldSpace::GetNoLODWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(419577, 2202867) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the player can't wait in the world (its form flag 0x80000).
		 */
		[[nodiscard]] bool GetCantWaitHere() const
		{
			using func_t = decltype(&TESWorldSpace::GetCantWaitHere);
			static REL::Relocation<func_t> func{ REL::RelocationID(872094, 2202863) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets or clears the world's has-border-region flag (flags bit 2, GetHasBorderRegion).
		 */
		void SetHasBorderRegion(bool a_set)
		{
			using func_t = decltype(&TESWorldSpace::SetHasBorderRegion);
			static REL::Relocation<func_t> func{ REL::RelocationID(1218032, 2202866) };  // VR: tested
			return func(this, a_set);
		}

		// The engine's setters of the flags below have no Address Library ID on any runtime; these write the same bits.

		/**
		 * Sets or clears the world's can't-travel-from flag (flags bit 1, CantTravelFrom).
		 */
		void SetCantTravelFrom(bool a_set) noexcept { flags = static_cast<std::int8_t>(a_set ? (flags | (1 << 1)) : (flags & ~(1 << 1))); }

		/**
		 * Sets or clears the world's no-LOD-water flag (flags bit 3, GetNoLODWater).
		 */
		void SetNoLODWater(bool a_set) noexcept { flags = static_cast<std::int8_t>(a_set ? (flags | (1 << 3)) : (flags & ~(1 << 3))); }

		/**
		 * Sets or clears the world's no-land flag (flags bit 4, GetNoLand).
		 */
		void SetNoLand(bool a_set) noexcept { flags = static_cast<std::int8_t>(a_set ? (flags | (1 << 4)) : (flags & ~(1 << 4))); }

		/**
		 * Sets or clears the world's no-sky flag (flags bit 5, GetNoSky).
		 */
		void SetNoSky(bool a_set) noexcept { flags = static_cast<std::int8_t>(a_set ? (flags | (1 << 5)) : (flags & ~(1 << 5))); }

		/**
		 * Sets or clears the world's no-grass flag (flags bit 7, GetNoGrass).
		 */
		void SetNoGrass(bool a_set) noexcept { flags = static_cast<std::int8_t>(a_set ? (flags | (1 << 7)) : (flags & ~(1 << 7))); }

		/**
		 * Sets or clears the world's flag that followers can't warp to the player in it (worldFlags bit 0,
		 * PlayerFollowersCantWarpHere).
		 */
		void SetPlayerFollowersCantWarpHere(bool a_set) noexcept { worldFlags = static_cast<std::int8_t>(a_set ? (worldFlags | 1) : (worldFlags & ~1)); }

		/**
		 * Sets or clears the world's can't-wait-here flag (form flag 0x80000, GetCantWaitHere).
		 */
		void SetCantWaitHere(bool a_set) noexcept { formFlags = a_set ? (formFlags | 0x80000u) : (formFlags & ~0x80000u); }

		/**
		 * Sets the world's own default land height (defaultLandHeight).
		 */
		void SetDefaultLandHeight(float a_height) noexcept { defaultLandHeight = a_height; }

		/**
		 * Whether the world's map hides the map markers: its map offsets are all 0 and its map scale the default.
		 */
		[[nodiscard]] bool GetHideMapMarkers() const
		{
			using func_t = decltype(&TESWorldSpace::GetHideMapMarkers);
			static REL::Relocation<func_t> func{ REL::RelocationID(551491, 2202878) };  // VR: tested
			return func(this);
		}

		/**
		 * The world's encounter zone (encounterZone), else its location's, with the location's parents.
		 */
		[[nodiscard]] BGSEncounterZone* GetEncounterZone()
		{
			using func_t = decltype(&TESWorldSpace::GetEncounterZone);
			static REL::Relocation<func_t> func{ REL::RelocationID(751723, 2202873) };  // VR: tested
			return func(this);
		}

		/**
		 * The world's location (location), else its encounter zone's.
		 */
		[[nodiscard]] BGSLocation* GetLocation()
		{
			using func_t = decltype(&TESWorldSpace::GetLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(523769, 2202882) };  // VR: tested
			return func(this);
		}

		/**
		 * The world's music type (musicType).
		 */
		[[nodiscard]] BGSMusicType* GetMusicType() const
		{
			using func_t = decltype(&TESWorldSpace::GetMusicType);
			static REL::Relocation<func_t> func{ REL::RelocationID(1387255, 2202885) };  // VR: tested
			return func(this);
		}

		/**
		 * The water of the world's LOD: lodWater of the world, or of its parent while it uses its parent's LOD, else the
		 * default water.
		 */
		[[nodiscard]] TESWaterForm* GetLODWaterType()
		{
			using func_t = decltype(&TESWorldSpace::GetLODWaterType);
			static REL::Relocation<func_t> func{ REL::RelocationID(337183, 2202884) };  // VR: tested
			return func(this);
		}

		/**
		 * The texture path of the world's map, the parent world's while it uses its parent's map.
		 */
		[[nodiscard]] const char* GetWorldMapTextureName()
		{
			using func_t = decltype(&TESWorldSpace::GetWorldMapTextureName);
			static REL::Relocation<func_t> func{ REL::RelocationID(724327, 2202879) };  // VR: tested
			return func(this);
		}

		/**
		 * The name the map gives a point of the world: that of the map region holding it, else the world's own name. The
		 * result is the engine's static string, which the next call changes.
		 */
		[[nodiscard]] const BGSLocalizedString& GetMapNameForLocation(const NiPoint3& a_point)
		{
			using func_t = decltype(&TESWorldSpace::GetMapNameForLocation);
			static REL::Relocation<func_t> func{ REL::RelocationID(683097, 2202886) };  // VR: checked
			return func(this, a_point);
		}

		/**
		 * The number of cells in the world's cell map.
		 */
		[[nodiscard]] std::uint32_t GetCellCount() const
		{
			using func_t = decltype(&TESWorldSpace::GetCellCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(268536, 2202890) };  // VR: tested
			return func(this);
		}

		/**
		 * Empties the world's cell map and destroys each cell in it (its deleting destructor, OG 1370412), so no
		 * pointer to one of them stays valid. Does nothing for a world with form flag 0x4000.
		 */
		void ClearCellMap()
		{
			using func_t = decltype(&TESWorldSpace::ClearCellMap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1370412, 2202893) };  // VR: tested
			return func(this);
		}

		/**
		 * Resets the data the world may share with its parent: no climate or water forms, water heights 0, land height
		 * -2048, an empty texture name and zero worldMapData. worldMapOffsetData stays.
		 */
		void ClearSharableData()
		{
			using func_t = decltype(&TESWorldSpace::ClearSharableData);
			static REL::Relocation<func_t> func{ REL::RelocationID(882907, 2202881) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the world's persistent cell, adds it to the world and returns it (persistentCell).
		 */
		TESObjectCELL* CreatePersistentCell()
		{
			using func_t = decltype(&TESWorldSpace::CreatePersistentCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1520805, 2202914) };  // VR: tested
			return func(this);
		}

		/**
		 * Records a persistent reference in the world's persistent reference data: a fixed one under the key of the cell at
		 * its place (fixedPersistentRefMap), any other in mobilePersistentRefs.
		 */
		void AddToPersistentRefData(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::AddToPersistentRefData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1005175, 2202905) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * Takes a reference out of the world's persistent reference data (AddToPersistentRefData's lists).
		 */
		void RemoveFromPersistentRefData(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::RemoveFromPersistentRefData);
			static REL::Relocation<func_t> func{ REL::RelocationID(539297, 2202906) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * Frees the world's persistent reference data: the fixed references' lists and mobilePersistentRefs.
		 */
		void ClearPersistentRefData()
		{
			using func_t = decltype(&TESWorldSpace::ClearPersistentRefData);
			static REL::Relocation<func_t> func{ REL::RelocationID(857072, 2202907) };  // VR: tested
			return func(this);
		}

		/**
		 * Adds to a_cell (TESObjectCELL::AddReference) the persistent references of its place that aren't in it: the fixed ones
		 * recorded for it and the mobile ones that stand there, except full-LOD ones and those whose parent cell has form flag 0x2000.
		 */
		void AssignPersistentRefsToCell(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&TESWorldSpace::AssignPersistentRefsToCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(190856, 2202915) };  // VR: checked
			return func(this, a_cell);
		}

		/**
		 * Adds the world's multibound node and portal shared node to the scene.
		 */
		void AttachPortalGraph()
		{
			using func_t = decltype(&TESWorldSpace::AttachPortalGraph);
			static REL::Relocation<func_t> func{ REL::VariantID(594338, 2202901, 0x47E0D0) };  // VR: tested
			return func(this);
		}

		/**
		 * Takes the world's multibound node and portal shared node out of the scene.
		 */
		void DetachPortalGraph()
		{
			using func_t = decltype(&TESWorldSpace::DetachPortalGraph);
			static REL::Relocation<func_t> func{ REL::VariantID(62076, 2202902, 0x47E130) };  // VR: tested
			return func(this);
		}

		/**
		 * Attaches under the world's multibound node each multibound of its references that has no parent yet.
		 */
		void AttachMultiBoundNodes()
		{
			using func_t = decltype(&TESWorldSpace::AttachMultiBoundNodes);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112348, 2202903) };  // VR: checked
			return func(this);
		}

		/**
		 * Lists a multibound or room marker (base form 0x15 or 0x1F) in overlappedMultiboundMap for each cell its
		 * primitive's box reaches, its own cell left out; one without a primitive counts as a 100-unit cube. Other
		 * references add nothing.
		 */
		void AddMultiBoundRef(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::AddMultiBoundRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(292696, 2202896) };  // VR: tested
			return func(this, a_ref);
		}

		/**
		 * The multibound references that overlap a_cell (overlappedMultiboundMap), null when none does.
		 */
		[[nodiscard]] BSSimpleList<TESObjectREFR*>* GetOverlappedMultiBoundRefs(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&TESWorldSpace::GetOverlappedMultiBoundRefs);
			static REL::Relocation<func_t> func{ REL::RelocationID(918102, 2202895) };  // VR: tested
			return func(this, a_cell);
		}

		/**
		 * Frees the world's lists of multibound references that overlap cells, and empties their map.
		 */
		void ClearMultiBoundRefs()
		{
			using func_t = decltype(&TESWorldSpace::ClearMultiBoundRefs);
			static REL::Relocation<func_t> func{ REL::RelocationID(237958, 2202897) };  // VR: tested
			return func(this);
		}

		/**
		 * Rebuilds the world's large reference data: clears the overlap data, then goes through the cells' references.
		 */
		void UpdateLargeRefData()
		{
			using func_t = decltype(&TESWorldSpace::UpdateLargeRefData);
			static REL::Relocation<func_t> func{ REL::VariantID(306585, 2202894, 0x47D460) };  // VR: tested
			return func(this);
		}

		/**
		 * Reads the world's low-resolution max height data (maxHeightData) from its plugin.
		 */
		void LoadLowResMaxHeightData()
		{
			using func_t = decltype(&TESWorldSpace::LoadLowResMaxHeightData);
			static REL::Relocation<func_t> func{ REL::VariantID(181666, 2202929, 0x480290) };  // VR: checked
			return func(this);
		}

		/**
		 * Frees the world's low-resolution max height data and nulls maxHeightData.
		 */
		void ReleaseLowResMaxHeightData()
		{
			using func_t = decltype(&TESWorldSpace::ReleaseLowResMaxHeightData);
			static REL::Relocation<func_t> func{ REL::VariantID(1484325, 2202930, 0x4803E0) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets the location of the cell with a cellMap key (locationMap); a null a_location takes the key's entry out.
		 */
		void SetLocationForCellKey(std::uint32_t a_cellKey, BGSLocation* a_location)
		{
			using func_t = decltype(&TESWorldSpace::SetLocationForCellKey);
			static REL::Relocation<func_t> func{ REL::RelocationID(692337, 2202921) };  // VR: tested
			return func(this, a_cellKey, a_location);
		}

		/**
		 * Adds the handles of the map markers of the world's persistent cell to a_markers; with a_includeLoaded also
		 * those of the loaded cells.
		 */
		void BuildMapMarkerList(BSScrapArray<ObjectRefHandle>& a_markers, bool a_includeLoaded)
		{
			using func_t = decltype(&TESWorldSpace::BuildMapMarkerList);
			static REL::Relocation<func_t> func{ REL::RelocationID(1158315, 2202919) };  // VR: tested
			return func(this, a_markers, a_includeLoaded);
		}

		/**
		 * Adds the world's teleport doors (teleportDoorCache) to a_doors.
		 */
		void BuildTeleportDoorList(BSTObjectArena<TESObjectREFR*>& a_doors)
		{
			using func_t = decltype(&TESWorldSpace::BuildTeleportDoorList);
			static REL::Relocation<func_t> func{ REL::VariantID(401362, 2202916, 0x47F090) };  // VR: tested
			return func(this, a_doors);
		}

		/**
		 * Adds to a_doors the world's teleport doors within a_radius of a_point.
		 */
		void FindTeleportDoorsForLocation(const NiPoint3& a_point, float a_radius, BSTObjectArena<TESObjectREFR*>& a_doors)
		{
			using func_t = decltype(&TESWorldSpace::FindTeleportDoorsForLocation);
			static REL::Relocation<func_t> func{ REL::VariantID(1531460, 2202917, 0x47F1A0) };  // VR: tested
			return func(this, a_point, a_radius, a_doors);
		}

		/**
		 * The closest landing zone markers to a_point of the two kinds the engine keeps among the world's persistent
		 * references, each null when there is none.
		 */
		void FindClosestLandingZones(const NiPoint3& a_point, TESObjectREFR*& a_first, TESObjectREFR*& a_second)
		{
			using func_t = decltype(&TESWorldSpace::FindClosestLandingZones);
			static REL::Relocation<func_t> func{ REL::RelocationID(922706, 2202909) };  // VR: tested
			return func(this, a_point, a_first, a_second);
		}

		/**
		 * FindClosestLandingZones' first (a_first only), second (a_second only), or nearer of the two (both); with
		 * neither, the first.
		 */
		[[nodiscard]] TESObjectREFR* FindClosestLandingZone(const NiPoint3& a_point, bool a_first, bool a_second)
		{
			using func_t = decltype(&TESWorldSpace::FindClosestLandingZone);
			static REL::Relocation<func_t> func{ REL::RelocationID(843364, 2202908) };  // VR: tested
			return func(this, a_point, a_first, a_second);
		}

		/**
		 * The closest perch marker to a_point among the world's persistent references, null when there is none.
		 */
		[[nodiscard]] TESObjectREFR* FindClosestPerch(const NiPoint3& a_point)
		{
			using func_t = decltype(&TESWorldSpace::FindClosestPerch);
			static REL::Relocation<func_t> func{ REL::VariantID(1268398, 2202910, 0x47EA60) };  // VR: checked
			return func(this, a_point);
		}

		/**
		 * The highest thing at a_position from the cell's or the world's max height data. Outside the world's data it answers
		 * true and leaves a_height as it was: set it before the call. False in a world without data.
		 */
		[[nodiscard]] bool GetMaxHeightAtPoint(const NiPoint3& a_position, float& a_height)
		{
			using func_t = decltype(&TESWorldSpace::GetMaxHeightAtPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(247237, 2202932) };  // VR: tested
			return func(this, a_position, a_height);
		}

		/**
		 * Reads a cell's records ahead out of each plugin that has them, by its place in the grid.
		 */
		void PrefetchCellData(std::int32_t a_x, std::int32_t a_y, std::uint32_t a_priority)
		{
			using func_t = decltype(&TESWorldSpace::PrefetchCellData);
			static REL::Relocation<func_t> func{ REL::RelocationID(719753, 2202848) };  // VR: checked
			return func(this, a_x, a_y, a_priority);
		}

		using EnumCallback_t = bool(TESObjectREFR* a_ref, std::int64_t a_data);

		/**
		 * Calls a_callback for the references of the loaded cells that are near both positions, from the first one's cell outward. The
		 * callback returns whether to stop.
		 */
		void EnumReferencesCloseToPoint(const NiPoint3& a_position1, float a_radius1, const NiPoint3& a_position2, float a_radius2, EnumCallback_t* a_callback, std::int64_t a_data)
		{
			using func_t = decltype(&TESWorldSpace::EnumReferencesCloseToPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(1028290, 2202936) };  // VR: tested
			return func(this, a_position1, a_radius1, a_position2, a_radius2, a_callback, a_data);
		}

		// members
		BSTHashMap<std::int32_t, TESObjectCELL*>                       cellMap;                  // 040
		TESObjectCELL*                                                 persistentCell;           // 070
		BGSTerrainManager*                                             terrainManager;           // 078
		TESClimate*                                                    climate;                  // 080
		std::int8_t                                                    flags;                    // 088
		REX::EnumSet<PARENT_USE_FLAG, std::uint16_t>                   parentUseFlags;           // 08A
		std::int8_t                                                    worldFlags;               // 08C
		ShortPoint                                                     fixedCenter;              // 08E
		BSTHashMap<std::uint32_t, BSTArray<NiPointer<TESObjectREFR>>*> fixedPersistentRefMap;    // 098
		BSTArray<NiPointer<TESObjectREFR>>                             mobilePersistentRefs;     // 0C8
		BSTHashMap<std::uint32_t, BSSimpleList<TESObjectREFR*>*>       overlappedMultiboundMap;  // 0E0
		TESObjectCELL*                                                 skyCell;                  // 110
		BSTHashMap<std::uint32_t, BGSLocation*>                        locationMap;              // 118
		BSTArray<TESObjectREFR*>                                       teleportDoorCache;        // 148
		NiPointer<BSPortalGraph>                                       portalGraph;              // 160
		BSTHashMap<ObjectRefHandle, NiPointer<BSMultiBoundNode>>*      multiboundRefMap;         // 168
		BSTHashMap<BSMultiBoundNode*, ObjectRefHandle>*                refMultiboundMap;         // 170
		NiPointer<NiNode>                                              multiboundNode;           // 178
		NiPointer<NiNode>                                              portalSharedNode;         // 180
		TESWorldSpace*                                                 parentWorld;              // 188
		BGSLightingTemplate*                                           lightingTemplate;         // 190
		TESWaterForm*                                                  worldWater;               // 198
		TESWaterForm*                                                  lodWater;                 // 1A0
		float                                                          lodWaterHeight;           // 1A8
		WORLD_MAP_DATA                                                 worldMapData;             // 1AC
		WORLD_MAP_OFFSET_DATA                                          worldMapOffsetData;       // 1BC
		BGSMusicType*                                                  musicType;                // 1D0
		NiPoint2                                                       minimumCoords;            // 1D8
		NiPoint2                                                       maximumCoords;            // 1E0
		NiTMap<TESFile*, TESWorldSpace::OFFSET_DATA*>                  offsetDataMap;            // 1E8
		BSStringT<char>                                                editorID;                 // 208
		float                                                          defaultLandHeight;        // 218
		float                                                          defaultWaterHeight;       // 21C
		float                                                          distantLODMult;           // 220
		BGSEncounterZone*                                              encounterZone;            // 228
		BGSLocation*                                                   location;                 // 230
		TESTexture                                                     canopyShadowTexture;      // 238
		TESTexture                                                     waterEnvMap;              // 248
		BGSLargeRefData                                                largeRefData;             // 258
		float                                                          northRotation;            // 2B8
		std::int8_t                                                    lvlDataCellStartX;        // 2BC
		std::int8_t                                                    lvlDataCellStartY;        // 2BD
		std::int8_t                                                    lvlDataCellWidthX;        // 2BE
		std::int8_t                                                    lvlDataCellWidthY;        // 2BF
		std::int8_t*                                                   lvlDataCellA;             // 2C0
		std::int8_t*                                                   maxHeightData;            // 2C8
	};
	static_assert(sizeof(TESWorldSpace) == 0x2D0);

	/**
	 * The world map's camera mode. Only what a mod can call without the open map is declared.
	 */
	class WorldCameraMode
	{
	public:
		/**
		 * The worldspace the world map shows: the player's last one or the current one, up to its topmost parent; the Commonwealth
		 * when there is none or it has no map terrain.
		 */
		[[nodiscard]] static TESWorldSpace* DetermineMapWorld()
		{
			using func_t = decltype(&WorldCameraMode::DetermineMapWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(392016, 2214960) };  // VR: tested
			return func();
		}

		/**
		 * Shows the world of the map as distant land from one frame to the next, without the map's sky. UndoImmediateTransition goes back.
		 * Main thread, as all of these.
		 */
		static void DoImmediateTransition()
		{
			using func_t = decltype(&WorldCameraMode::DoImmediateTransition);
			static REL::Relocation<func_t> func{ REL::VariantID(727257, 2214954, 0x831C20) };  // VR: checked
			return func();
		}

		/**
		 * Ends what DoImmediateTransition began, and DoCameraMoveTransition when that came after it.
		 */
		static void UndoImmediateTransition()
		{
			using func_t = decltype(&WorldCameraMode::UndoImmediateTransition);
			static REL::Relocation<func_t> func{ REL::VariantID(1058505, 2214955, 0x831DC0) };  // VR: checked
			return func();
		}

		/**
		 * Goes on to the map's own look: its weather, its water, its image space and its colour lookup textures.
		 */
		static void DoCameraMoveTransition()
		{
			using func_t = decltype(&WorldCameraMode::DoCameraMoveTransition);
			static REL::Relocation<func_t> func{ REL::VariantID(526713, 2214956, 0x831E20) };  // VR: checked
			return func();
		}

		/**
		 * Takes DoCameraMoveTransition back.
		 */
		static void UndoCameraMoveTransition()
		{
			using func_t = decltype(&WorldCameraMode::UndoCameraMoveTransition);
			static REL::Relocation<func_t> func{ REL::RelocationID(1390126, 2214957) };  // VR: checked
			return func();
		}

		/**
		 * The map's clock and the updates that wait for it, once a frame while the map shows.
		 */
		static void Update()
		{
			using func_t = decltype(&WorldCameraMode::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(1110611, 2214958) };  // VR: checked
			return func();
		}

		/**
		 * Draws the map's worldspace as distant land everywhere, without the loaded cells.
		 */
		static void SwitchWorldToLOD()
		{
			using func_t = decltype(&WorldCameraMode::SwitchWorldToLOD);
			static REL::Relocation<func_t> func{ REL::RelocationID(32493, 2214961) };  // VR: checked
			return func();
		}

		/**
		 * Brings the loaded cells back and keeps the distant land outside them.
		 */
		static void ReturnWorldToNormal()
		{
			using func_t = decltype(&WorldCameraMode::ReturnWorldToNormal);
			static REL::Relocation<func_t> func{ REL::RelocationID(84907, 2214962) };  // VR: checked
			return func();
		}
	};
}
