#pragma once

#include "RE/Bethesda/Archive2.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSResource/Entry.h"
#include "RE/Bethesda/BSStaticTriShapeDB.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSThread.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSFadeNode;
	class BSGeometry;
	class NiNode;

	class BSTriShape;
	class QueuedFile;
	class TESWorldSpace;
	enum class IO_TASK_PRIORITY;

	namespace BGSCombinedCellGeometryDB
	{
		class LoadTask;

		/**
		 * What was loaded for a cell.
		 */
		struct Data
		{
		public:
			// members
			BSTHashMap<const BSGeometry*, NiPointer<BSFadeNode>> fadeNodes;  // 00 - the node a reference's part of the geometry is shown under
			BSTHashMap<std::uint32_t, NiPointer<NiNode>>         roots;      // 30 - each file's 3D, by the keys of ExtraCombinedRefs
			NiPointer<NiNode>                                    physics;    // 60
		};
		static_assert(sizeof(Data) == 0x68);

		/**
		 * The database's entry of a cell, with its data. Users are counted in its ctrl. The name is ours: the engine's is a BSResource::Entry
		 * whose second argument belongs to the database.
		 */
		struct DataEntry :
			public BSResource::Entry<Data*, void>  // 00
		{};
		static_assert(sizeof(DataEntry) == 0x30);

		/**
		 * One row of the index of precombined data (a plugin's .cdx file), ordered by key, then data: which merged
		 * meshes a cell has and which resources they need.
		 */
		struct CDXInfoKey
		{
		public:
			// The kind of row that names a merged mesh of the cell by the two numbers of its file, the cell's form ID in data's high half:
			// Meshes\PreCombined\<high>_<low>_OC.nif, with the plugin's name in between for one but Fallout4.esm.
			static constexpr std::uint8_t kMergedMesh = 6;
			// Set in the kind of an interior's rows.
			static constexpr std::uint8_t kInterior = 0x80;

			/**
			 * The key of an interior's rows of a kind; with kind 0 the first one.
			 */
			[[nodiscard]] static constexpr CDXInfoKey ForInterior(std::uint32_t a_cellID, std::uint8_t a_kind = 0) noexcept
			{
				return { static_cast<std::uint64_t>(a_cellID) << 32 | kInterior | a_kind, 0 };
			}

			/**
			 * The key of an exterior cell's rows of a kind; with kind 0 the first one.
			 */
			[[nodiscard]] static constexpr CDXInfoKey ForExterior(std::uint32_t a_worldID, std::int32_t a_cellX, std::int32_t a_cellY, std::uint8_t a_kind = 0) noexcept
			{
				return { static_cast<std::uint64_t>(a_worldID) << 32 | static_cast<std::uint64_t>(a_cellX & 0xFFF) << 20 | static_cast<std::uint64_t>(a_cellY & 0xFFF) << 8 | a_kind, 0 };
			}

			[[nodiscard]] constexpr std::uint8_t GetKind() const noexcept { return static_cast<std::uint8_t>(key & 0x7F); }

			// Whether two rows are the same cell's.
			[[nodiscard]] constexpr bool SameCell(const CDXInfoKey& a_other) const noexcept { return ((key ^ a_other.key) & ~0x7Full) == 0; }

			// members
			std::uint64_t key;   // 00
			std::uint64_t data;  // 08
		};
		static_assert(sizeof(CDXInfoKey) == 0x10);

		/**
		 * A page of the index, a B+ tree: rows in a leaf, else the greatest key under each child but the last.
		 */
		struct CDXNode
		{
		public:
			static constexpr std::uint32_t MAX_ROWS = 254;
			static constexpr std::uint32_t MAX_KEYS = 170;

			[[nodiscard]] bool          IsLeaf() const noexcept { return (count & 0x80000000) != 0; }
			[[nodiscard]] std::uint32_t GetCount() const noexcept { return count & 0x7FFFFFFF; }

			// The children of a node that isn't a leaf, GetCount() + 1 of them.
			[[nodiscard]] CDXNode* const* GetChildren() const noexcept { return reinterpret_cast<CDXNode* const*>(reinterpret_cast<const std::byte*>(this) + 0xAA0); }

			// members
			CDXInfoKey    rows[MAX_ROWS];  // 000
			std::uint8_t  padFE0[0x1C];    // FE0
			std::uint32_t count;           // FFC - the high bit marks a leaf
		};
		static_assert(sizeof(CDXNode) == 0x1000);

		/**
		 * The index's tree, and a place in it.
		 */
		struct CDXTree
		{
		public:
			// The engine's cursor holds no more than three levels: the index can't grow past them.
			static constexpr std::uint32_t MAX_DEPTH = 3;

			struct Cursor
			{
			public:
				struct Page
				{
				public:
					// members
					const CDXNode* node;   // 00
					std::uint64_t  index;  // 08
				};

				// members
				Page          pages[MAX_DEPTH];      // 00
				std::uint32_t positions[MAX_DEPTH];  // 30
				std::uint32_t depth;                 // 3C - the tree's when it stands on a row
			};
			static_assert(sizeof(Cursor) == 0x40);

			/**
			 * Moves a_cursor to the first row at or after a_key. True when that row has the key itself. Hold the index's
			 * lock.
			 */
			[[nodiscard]] bool CursorGoto(Cursor& a_cursor, const CDXInfoKey& a_key) const
			{
				using func_t = decltype(&CDXTree::CursorGoto);
				static REL::Relocation<func_t> func{ REL::RelocationID(939871, 0) };  // VR: checked
				return func(this, a_cursor, a_key);
			}

			// members
			void*         pager;      // 00
			CDXNode*      root;       // 08
			std::uint64_t rootIndex;  // 10
			std::uint32_t rowCount;   // 18
			std::uint32_t depth;      // 1C
		};
		static_assert(sizeof(CDXTree) == 0x20);
		/**
		 * A BSTEventSink of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) CDX :
			public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,  // 00
			public BSTSingletonSDM<BGSCombinedCellGeometryDB::CDX>          // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCombinedCellGeometryDB__CDX };
			static constexpr auto VTABLE{ VTABLE::BGSCombinedCellGeometryDB__CDX };

			class PsgBatchIter;

			/**
			 * The index, or null before the game's data loads.
			 */
			[[nodiscard]] static CDX* GetSingleton()
			{
				static REL::Relocation<CDX**> data{ REL::RelocationID(89311, 2690693, 89311, 4797982) };  // VR: tested
				return *data;
			}

			/**
			 * The index's lock, for reading GetTree. Register takes it for writing.
			 */
			[[nodiscard]] BSReadWriteLock& GetLock() noexcept { return REL::RelocateMember<BSReadWriteLock>(this, 0x0C); }

			/**
			 * The rows of every registered file.
			 */
			[[nodiscard]] CDXTree& GetTree() noexcept { return REL::RelocateMember<CDXTree>(this, 0x18); }

			/**
			 * Adds the rows of a .cdx file. a_pluginIndex replaces the high byte of the form IDs of its rows' cells where that isn't 0.
			 * The game does it for each plugin while the data loads.
			 */
			void Register(const char* a_file, std::uint64_t a_pluginIndex)
			{
				using func_t = decltype(&CDX::Register);
				static REL::Relocation<func_t> func{ REL::RelocationID(1255135, 2199424) };  // VR: checked
				return func(this, a_file, a_pluginIndex);
			}

			/**
			 * Queues the meshes, textures and materials a cell's rows name for a load task and gives it the cell's references. False
			 * when the index has nothing for the cell.
			 */
			[[nodiscard]] bool BatchRequest(const CDXInfoKey& a_key, IO_TASK_PRIORITY a_priority, LoadTask* a_task)
			{
				using func_t = decltype(&CDX::BatchRequest);
				static REL::Relocation<func_t> func{ REL::RelocationID(321633, 2199283) };  // VR: checked
				return func(this, a_key, a_priority, a_task);
			}

			/**
			 * BatchRequest for the cells of a grid around a cell, without load tasks: only the shared resources.
			 */
			void PreloadGrid(std::uint32_t a_worldID, std::int32_t a_cellX, std::int32_t a_cellY, TESWorldSpace* a_world, IO_TASK_PRIORITY a_priority)
			{
				using func_t = decltype(&CDX::PreloadGrid);
				static REL::Relocation<func_t> func{ REL::RelocationID(733297, 2199284) };  // VR: checked
				return func(this, a_worldID, a_cellX, a_cellY, a_world, a_priority);
			}

			/**
			 * Whether the index has rows for a cell; if so a_cursor stands on the first at or after a_key. It takes the lock itself.
			 * a_cursor has to be zeroed.
			 */
			[[nodiscard]] bool GetHasDataForCell(const CDXInfoKey& a_key, CDXTree::Cursor& a_cursor)
			{
				using func_t = decltype(&CDX::GetHasDataForCell);
				static REL::Relocation<func_t> func{ REL::RelocationID(478254, 2199380) };  // VR: verified
				return func(this, a_key, a_cursor);
			}

			// members
			std::uint8_t unk09[0x2F];  // 09
		};
		static_assert(sizeof(CDX) == 0x38);

		/**
		 * Queues the load of a cell's combined meshes and gives its task in a_task: by the cell's form ID in an interior, by
		 * a_world and the cell's coordinates in an exterior.
		 */
		inline void RequestPreload(std::uint32_t a_cellID, std::int32_t a_cellX, std::int32_t a_cellY, TESWorldSpace* a_world, NiPointer<QueuedFile>& a_task, IO_TASK_PRIORITY a_priority)
		{
			using func_t = decltype(&RequestPreload);
			static REL::Relocation<func_t> func{ REL::RelocationID(870294, 2199269) };  // VR: tested
			return func(a_cellID, a_cellX, a_cellY, a_world, a_task, a_priority);
		}
	}

	namespace BGSCombinedCellGeometryDB
	{
		/**
		 * Goes over the geometry of one combined cell, for its loading.
		 */
		class __declspec(novtable) CDX::PsgBatchIter :
			public BSStaticTriShapeDB::IBatchRequestIter  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCombinedCellGeometryDB__CDX__PsgBatchIter };
			static constexpr auto VTABLE{ VTABLE::BGSCombinedCellGeometryDB__CDX__PsgBatchIter };

			// override (BSStaticTriShapeDB::IBatchRequestIter)
			bool Next(BSResource::ID& a_id) override;  // 00

			// members
			std::uint8_t firstKey[0x10];    // 08 - a CDXInfoKey
			std::uint8_t currentKey[0x10];  // 18 - a CDXInfoKey
			void*        tree;              // 28
			void*        cursor;            // 30
			bool         prefetchSignal;    // 38
		};
		static_assert(sizeof(CDX::PsgBatchIter) == 0x40);
	}

	namespace BGSCombinedCellGeometryDB::Unpacker
	{
		/**
		 * A BSThread of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Thread :
			public BSThread  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCombinedCellGeometryDB__Unpacker__Thread };
			static constexpr auto VTABLE{ VTABLE::BGSCombinedCellGeometryDB__Unpacker__Thread };

			// override (BSThread)
			~Thread() override;                   // 00
			std::uint32_t ThreadProc() override;  // 01

			// members
			std::uint8_t unk50[0x8];  // 50
		};
		static_assert(sizeof(Thread) == 0x58);
	}
}
