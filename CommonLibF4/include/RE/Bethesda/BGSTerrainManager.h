#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSTerrainChunk;
	class TESObjectCELL;
	class NiNode;
	class NiTexture;
	class BGSTerrainNode;
	class NiCamera;
	class TESWorldSpace;

	// The distant land, objects and trees of a worldspace.
	class BGSTerrainManager
	{
	public:
		struct CullState
		{
		public:
			// members
			bool cullRoot;       // 0
			bool cullLand;       // 1
			bool cullTrees;      // 2
			bool cullObjects;    // 3
			bool cullInstanced;  // 4
		};
		static_assert(sizeof(CullState) == 0x5);

		struct QuickCullData
		{
		public:
			// members
			NiPoint2 frustNearLeft;   // 00
			NiPoint2 frustFarLeft;    // 08
			NiPoint2 frustNearRight;  // 10
			NiPoint2 frustFarRight;   // 18
		};
		static_assert(sizeof(QuickCullData) == 0x20);

		// Computes cullData, the view of a_camera from above.
		void RecomputeQuickCullData(const NiCamera* a_camera)
		{
			using func_t = decltype(&BGSTerrainManager::RecomputeQuickCullData);
			static REL::Relocation<func_t> func{ REL::VariantID(1483119, 2213622, 0x7B10F0) };  // VR: tested
			return func(this, a_camera);
		}

		/**
		 * Switches the distant land between what the map shows and what the world does.
		 */
		void SetMapMode(bool a_mapMode)
		{
			using func_t = decltype(&BGSTerrainManager::SetMapMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(6961, 2213618) };  // VR: tested
			return func(this, a_mapMode);
		}

		/**
		 * The scene node of the distant land.
		 */
		[[nodiscard]] static NiNode* GetLandNode()
		{
			static REL::Relocation<NiNode**> data{ REL::RelocationID(1389619, 2693295, 1389619, 4800587) };  // VR: tested
			return *data;
		}

		/**
		 * The scene node of the distant objects.
		 */
		[[nodiscard]] static NiNode* GetObjectsNode()
		{
			static REL::Relocation<NiNode**> data{ REL::RelocationID(26566, 2693296, 26566, 4800588) };  // VR: tested
			return *data;
		}

		/**
		 * The scene node of the distant trees.
		 */
		[[nodiscard]] static NiNode* GetTreesNode()
		{
			static REL::Relocation<NiNode**> data{ REL::RelocationID(732104, 2693292, 732104, 4800584) };  // VR: tested
			return *data;
		}

		/**
		 * The scene node of the distant water.
		 */
		[[nodiscard]] static NiNode* GetWaterNode()
		{
			static REL::Relocation<NiNode**> data{ REL::RelocationID(1021890, 2698037) };  // VR: tested
			return *data;
		}

		/**
		 * Loads, fades and drops blocks for a viewer at a_position. a_type 2 is a jump to a new place, 3 a full update; the game's
		 * frame update passes others. For the main thread.
		 */
		void Update(const NiPoint3& a_position, const std::uint32_t& a_type, bool a_exteriorPreload)
		{
			using func_t = decltype(&BGSTerrainManager::Update);
			static REL::Relocation<func_t> func{ REL::RelocationID(1011681, 2213602) };  // VR: checked
			return func(this, a_position, a_type, a_exteriorPreload);
		}

		/**
		 * The block of distant land that shows a point, null outside the worldspace's. a_allowMapChunk takes the map's block too.
		 */
		[[nodiscard]] BGSTerrainChunk* GetChunkForPoint(const NiPoint3& a_point, bool a_allowMapChunk)
		{
			using func_t = decltype(&BGSTerrainManager::GetChunkForPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(1419817, 2213608) };  // VR: tested
			return func(this, a_point, a_allowMapChunk);
		}

		/**
		 * Queues the blocks over a cell for the next Update.
		 */
		void SetNeedsImmediateUpdate(const std::int32_t& a_cellX, const std::int32_t& a_cellY)
		{
			using func_t = decltype(&BGSTerrainManager::SetNeedsImmediateUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(915544, 2213605) };  // VR: checked
			return func(this, a_cellX, a_cellY);
		}

		/**
		 * Drops every block; the next Update loads them again.
		 */
		void UnloadAll(bool a_unloadStaticData, bool a_shutdown)
		{
			using func_t = decltype(&BGSTerrainManager::UnloadAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(594795, 2213612) };  // VR: tested
			return func(this, a_unloadStaticData, a_shutdown);
		}

		/**
		 * Makes savedCullState the active one and puts it on the scene nodes: cullRoot culls them all.
		 */
		void RestoreCullState()
		{
			using func_t = decltype(&BGSTerrainManager::RestoreCullState);
			static REL::Relocation<func_t> func{ REL::RelocationID(45609, 2213624) };  // VR: verified
			return func(this);
		}

		/**
		 * Culls the nodes of the distant land and the distant objects and hides the trees and the instanced objects, until Show.
		 */
		static void Hide()
		{
			using func_t = decltype(&BGSTerrainManager::Hide);
			static REL::Relocation<func_t> func{ REL::RelocationID(567173, 2213614) };  // VR: tested
			return func();
		}

		/**
		 * Shows what Hide hid, but for what activeCullState culls.
		 */
		static void Show()
		{
			using func_t = decltype(&BGSTerrainManager::Show);
			static REL::Relocation<func_t> func{ REL::VariantID(394191, 2213613, 0x7B0C80) };  // VR: tested
			return func();
		}

		/**
		 * The scene node of one level of distant land: a_level is 4, 8, 16 or 32 cells, null for another.
		 */
		[[nodiscard]] static NiNode* GetLODLandRootForLevel(std::uint32_t a_level)
		{
			using func_t = decltype(&BGSTerrainManager::GetLODLandRootForLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(570224, 2213603) };  // VR: tested
			return func(a_level);
		}

		/**
		 * The scene node of one level of distant objects: a_level is 4, 8, 16 or 32 cells, null for another.
		 */
		[[nodiscard]] static NiNode* GetLODObjectRootForLevel(std::uint32_t a_level)
		{
			using func_t = decltype(&BGSTerrainManager::GetLODObjectRootForLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(743090, 2213604) };  // VR: tested
			return func(a_level);
		}

		/**
		 * The worldspace whose distant land a cell shows, null for a cell without one.
		 */
		[[nodiscard]] static TESWorldSpace* GetLODWorld(const TESObjectCELL* a_cell)
		{
			using func_t = decltype(&BGSTerrainManager::GetLODWorld);
			static REL::Relocation<func_t> func{ REL::RelocationID(391158, 2213626) };  // VR: checked
			return func(a_cell);
		}

		// members
		bool                      mapMode;                 // 00
		TESWorldSpace*            world;                   // 08
		BGSTerrainNode*           rootNode;                // 10
		std::int16_t              minCellX;                // 18
		std::int16_t              minCellY;                // 1A
		std::uint32_t             maxLevel;                // 1C
		std::uint32_t             minLevel;                // 20
		std::uint32_t             rootLevel;               // 24
		std::uint32_t             segmentedBlockLevel;     // 28
		std::uint32_t             treeLevel;               // 2C
		CullState                 savedCullState;          // 30
		CullState                 activeCullState;         // 35
		bool                      cullActive;              // 3A
		bool                      needsImmediateUpdate;    // 3B
		bool                      initialUpdateDone;       // 3C
		bool                      hasLOD;                  // 3D
		QuickCullData             cullData;                // 40
		bool                      staticDataLoaded;        // 60
		BSTArray<BGSTerrainNode*> updateNodes;             // 68
		std::uint32_t             nextUpdateNode;          // 80
		BSTArray<BGSTerrainNode*> immediateUpdates;        // 88
		BSSpinLock                immediateUpdateLock;     // A0
		bool                      lockedLOD;               // A8
		std::uint32_t             lockedTerrainLOD;        // AC
		std::uint32_t             lockedObjectLOD;         // B0
		std::uint32_t             totalChildNodes;         // B4
		std::uint8_t*             childNodeBufferStart;    // B8
		std::uint8_t*             childNodeBufferCurr;     // C0
		std::uint8_t*             childNodeBufferEnd;      // C8
		std::uint32_t             nodeCount;               // D0
		std::uint32_t             loadedRectUpdateDelay;   // D4
		NiPoint3                  interiorAdjustedOffset;  // D8
		BSTArray<BGSTerrainNode*> fadeNodes;               // E8
	};
	static_assert(sizeof(BGSTerrainManager) == 0x100);

	/**
	 * A square of the distant land's quadtree: the blocks of land, objects and trees that show it, and its four children.
	 */
	class BGSTerrainNode
	{
	public:
		/**
		 * The square of a level that holds a point, this one or one below it.
		 */
		[[nodiscard]] BGSTerrainNode* GetNodeForPoint(const NiPoint3& a_point, std::uint32_t a_level)
		{
			using func_t = decltype(&BGSTerrainNode::GetNodeForPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(449254, 2213663) };  // VR: tested
			return func(this, a_point, a_level);
		}

		/**
		 * The block of land that shows a point: this square's or one below it. a_allowMapChunk takes the square's block for the map too.
		 */
		[[nodiscard]] BGSTerrainChunk* GetChunkForPoint(const NiPoint3& a_point, bool a_allowMapChunk)
		{
			using func_t = decltype(&BGSTerrainNode::GetChunkForPoint);
			static REL::Relocation<func_t> func{ REL::RelocationID(822597, 2213661) };  // VR: tested
			return func(this, a_point, a_allowMapChunk);
		}

		/**
		 * Hides the parts of a block's water that a loaded cell covers.
		 */
		void UpdateWaterVisibility(NiNode* a_water)
		{
			using func_t = decltype(&BGSTerrainNode::UpdateWaterVisibility);
			static REL::Relocation<func_t> func{ REL::RelocationID(529133, 2213664) };  // VR: checked
			return func(this, a_water);
		}

		/**
		 * Hides the parts of its blocks that a loaded cell covers.
		 */
		void UpdateBlockVisibility()
		{
			using func_t = decltype(&BGSTerrainNode::UpdateBlockVisibility);
			static REL::Relocation<func_t> func{ REL::RelocationID(62705, 2213665) };  // VR: checked
			return func(this);
		}

		/**
		 * Collects the cells of the worldspace that the square covers.
		 */
		void BuildCellCache(BSScrapArray<TESObjectCELL*>& a_cells)
		{
			using func_t = decltype(&BGSTerrainNode::BuildCellCache);
			static REL::Relocation<func_t> func{ REL::RelocationID(1079398, 2213679) };  // VR: checked
			return func(this, a_cells);
		}

		/**
		 * Shows or hides the square's blocks.
		 */
		void Show(bool a_show)
		{
			using func_t = decltype(&BGSTerrainNode::Show);
			static REL::Relocation<func_t> func{ REL::RelocationID(578083, 2213669) };  // VR: tested
			return func(this, a_show);
		}

		/**
		 * The square of the distance from a point to the square, 0 inside it.
		 */
		[[nodiscard]] float GetRangeSq(const NiPoint3& a_point)
		{
			using func_t = decltype(&BGSTerrainNode::GetRangeSq);
			static REL::Relocation<func_t> func{ REL::RelocationID(876028, 2213680) };  // VR: checked
			return func(this, a_point);
		}

		/**
		 * Whether the square's blocks are shown while a_cell is the loaded one.
		 */
		[[nodiscard]] bool CheckNodeVisible(TESObjectCELL* a_cell, bool a_strict)
		{
			using func_t = decltype(&BGSTerrainNode::CheckNodeVisible);
			static REL::Relocation<func_t> func{ REL::RelocationID(322648, 2213677) };  // VR: checked
			return func(this, a_cell, a_strict);
		}

		/**
		 * How many cells the square is wide.
		 */
		[[nodiscard]] std::uint32_t GetLevel() const noexcept { return (flags >> 21) & 0x3FC; }

		/**
		 * Sets or clears the node's flag 0x4000: it lies in the grid of loaded cells, so its distant terrain is
		 * hidden.
		 */
		void CheckIntersectsLoadedRange()
		{
			using func_t = decltype(&BGSTerrainNode::CheckIntersectsLoadedRange);
			static REL::Relocation<func_t> func{ REL::RelocationID(663765, 2213659) };  // VR: checked
			return func(this);
		}

		// members
		BGSTerrainManager* manager;      // 00
		void*              landEntry;    // 08 - the resource entry of its BGSTerrainChunk
		void*              objectEntry;  // 10 - of its block of objects
		void*              treeEntry;    // 18 - of its block of trees
		std::uint64_t      unk20;        // 20
		std::uint64_t      unk28;        // 28
		BGSTerrainNode*    children;     // 30 - four in a row, null at the lowest level
		BGSTerrainNode*    parent;       // 38
		std::uint32_t      flags;        // 40 - see GetLevel
		std::uint32_t      index;        // 44
		std::int16_t       cellX;        // 48
		std::int16_t       cellY;        // 4A
		float              fade;         // 4C
	};
	static_assert(sizeof(BGSTerrainNode) == 0x50);

	/**
	 * A block of distant land and its water.
	 */
	class BGSTerrainChunk
	{
	public:
		/**
		 * Puts a loaded block into the scene, its water too.
		 */
		void Attach()
		{
			using func_t = decltype(&BGSTerrainChunk::Attach);
			static REL::Relocation<func_t> func{ REL::RelocationID(1118335, 2213538) };  // VR: checked
			return func(this);
		}

		/**
		 * Takes the block out of the scene.
		 */
		void Detach()
		{
			using func_t = decltype(&BGSTerrainChunk::Detach);
			static REL::Relocation<func_t> func{ REL::RelocationID(824959, 2213540) };  // VR: checked
			return func(this);
		}

		/**
		 * Shows an attached block.
		 */
		void Show()
		{
			using func_t = decltype(&BGSTerrainChunk::Show);
			static REL::Relocation<func_t> func{ REL::RelocationID(1115313, 2213547) };  // VR: tested
			return func(this);
		}

		/**
		 * Hides an attached block.
		 */
		void Hide()
		{
			using func_t = decltype(&BGSTerrainChunk::Hide);
			static REL::Relocation<func_t> func{ REL::RelocationID(503880, 2213546) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets a block that was just read up for the scene: its shader properties, culling and water.
		 */
		void Prepare()
		{
			using func_t = decltype(&BGSTerrainChunk::Prepare);
			static REL::Relocation<func_t> func{ REL::RelocationID(1339886, 2213552) };  // VR: checked
			return func(this);
		}

		/**
		 * The land's texture: 0 is the diffuse one, any other the normal map.
		 */
		[[nodiscard]] NiTexture* GetTexture(std::uint32_t a_type)
		{
			using func_t = decltype(&BGSTerrainChunk::GetTexture);
			static REL::Relocation<func_t> func{ REL::RelocationID(811324, 2213541) };  // VR: tested
			return func(this, a_type);
		}

		/**
		 * Attaches or detaches the water of every loaded block.
		 */
		static void AttachWater(bool a_attach)
		{
			using func_t = decltype(&BGSTerrainChunk::AttachWater);
			static REL::Relocation<func_t> func{ REL::RelocationID(92673, 2213543) };  // VR: checked
			return func(a_attach);
		}

		// members
		BGSTerrainNode*   node;           // 00
		NiPointer<NiNode> land;           // 08
		NiPointer<NiNode> water;          // 10
		NiPointer<NiNode> root;           // 18
		bool              loaded;         // 20
		bool              attached;       // 21
		bool              waterAttached;  // 22
		bool              prepared;       // 23
	};
	static_assert(sizeof(BGSTerrainChunk) == 0x28);
}
