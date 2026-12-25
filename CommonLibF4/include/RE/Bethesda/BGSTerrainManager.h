#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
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
			static REL::Relocation<func_t> func{ REL::RelocationID(6961, 2213618) };  // VR: checked
			return func(this, a_mapMode);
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
}
