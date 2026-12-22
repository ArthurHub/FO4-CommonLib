#pragma once

#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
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
			static REL::Relocation<func_t> func{ REL::RelocationID(903020, 2202924) };  // VR: checked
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
		 * Adds a_cell to the world's cell map by its grid place; false when it can't (a persistent cell, or the place
		 * is taken).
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
			static REL::Relocation<func_t> func{ REL::RelocationID(736662, 2202911) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * Moves a_ref into the world's sky cell, as for a large reference seen from everywhere.
		 */
		void AddToSky(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::AddToSky);
			static REL::Relocation<func_t> func{ REL::RelocationID(1023611, 2202922) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * Takes the world's portal graph out of the scene and frees the references' multibounds.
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1089454, 2202923) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * Takes a_ref out of the world's persistent cell.
		 */
		void RemovePersistentRef(TESObjectREFR* a_ref)
		{
			using func_t = decltype(&TESWorldSpace::RemovePersistentRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(204472, 2202912) };  // VR: checked
			return func(this, a_ref);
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
}
