#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBitField.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkTask.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpBroadPhaseConfig.h"

namespace RE
{
	class hkAabb16;
	struct hknpHybridBroadPhaseTaskContext;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hknpBroadPhase
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBroadPhase };
		static constexpr auto VTABLE{ VTABLE::hknpBroadPhase };

		// add
		virtual ~hknpBroadPhase();                                                         // 00
		virtual void AddBodies();                                                          // 01 - PDB: hknpHybridBroadPhase::addBodies(hknpBodyId*,int,hknpBody*)
		virtual void RemoveBodies();                                                       // 02 - PDB: hknpHybridBroadPhase::removeBodies(hknpBodyId*,int,hknpBody*)
		virtual void MarkBodiesDirty(const hknpBodyId* a_bodyIds, std::int32_t a_number);  // 03 - bodies whose AABB changed: the next Update puts them in place
		virtual void Update();                                                             // 04 - PDB: hknpHybridBroadPhase::update(hknpBody*,hknpBroadPhase::UpdateMode)
		virtual void Optimize();                                                           // 05 - PDB: hknpHybridBroadPhase::optimize(hknpBody*)
		virtual void BuildTaskGraph();                                                     // 06 - PDB: hknpHybridBroadPhase::buildTaskGraph(hknpWorld*,hknpSimulationContext*,hkBlockStream<hknpBodyIdPair>*,hkTaskGraph*)
		virtual void GetAabb(hkAabb16& a_aabb);                                            // 07 - around all bodies
		virtual void FindAllPairs();                                                       // 08 - PDB: hknpHybridBroadPhase::findAllPairs(hknpSimulationThreadContext&,hkBlockStream<hknpBodyIdPair>::Writer*)
		virtual void FindNewPairs();                                                       // 09 - PDB: hknpHybridBroadPhase::findNewPairs(hknpSimulationThreadContext&,hknpBody*,hkAabb16*,hkBlockStream<hknpBodyIdPair>::Writer*)
		virtual void QueryAabb();                                                          // 0A - PDB: hknpHybridBroadPhase::queryAabb(hknpBroadPhase::AabbQuery&,hkArray<hknpBodyId,hkContainerHeapAllocator>&)
		virtual void QueryAabbNmp();                                                       // 0B - PDB: hknpHybridBroadPhase::queryAabbNmp(hknpBroadPhase::AabbQuery&,hkAabb16&,hkAabb*,hkArray<hknpBodyId,hkContainerHeapAllocator>&)
		virtual void CastRay();                                                            // 0C - PDB: hknpHybridBroadPhase::castRay(hknpRayCastQuery&,hknpBody*,hknpWorld&,hkIntSpaceUtil&,hknpCollisionQueryCollector*)
		virtual void CastShape();                                                          // 0D - PDB: hknpHybridBroadPhase::castShape(hknpShapeCastQuery&,hkRotationf&,hknpBody*,hknpWorld&,hkIntSpaceUtil&,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*)
		virtual void QueryPoint();                                                         // 0E - PDB: hknpHybridBroadPhase::queryPoint(hknpPointQuery&,hknpBody*,hknpWorld&,hkIntSpaceUtil&,hknpCollisionQueryCollector*)
		virtual void GetClosestPoints();                                                   // 0F - PDB: hknpHybridBroadPhase::getClosestPoints(hknpClosestPointsQuery&,hkTransformf&,hknpBody*,hknpWorld&,hkIntSpaceUtil&,hknpCollisionQueryCollector*)
	};
	static_assert(sizeof(hknpBroadPhase) == 0x8);

	/**
	 * A hknpBroadPhase of the engine's. The world's: one tree of AABBs for each layer of its config.
	 */
	class __declspec(novtable) hknpHybridBroadPhase :
		public hknpBroadPhase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHybridBroadPhase };
		static constexpr auto VTABLE{ VTABLE::hknpHybridBroadPhase };

		// members
		hkRefPtr<hknpBroadPhaseConfig>   config;          // 08
		void*                            trees[8];        // 10 - by layer: hknpHybridAabbTree<std::uint32_t, std::uint32_t, hkAabb16>, 0x58 bytes
		bool                             isVolatile[8];   // 50 - by layer: hknpBroadPhaseConfig::Layer::isVolatile, whose tree is updated in each step
		bool                             isDirty[8];      // 58 - by layer: a tree Update has to work on
		std::int32_t                     numLayers;       // 60
		std::uint32_t                    pad64;           // 64
		hkArray<std::int32_t>            layerPairs;      // 68 - two for each pair of layers that collide
		hkBitField                       dirtyBodies;     // 78 - by body index
		std::uint32_t                    firstDirtyBody;  // 90 - above lastDirtyBody when there is none
		std::uint32_t                    lastDirtyBody;   // 94
		hknpHybridBroadPhaseTaskContext* taskContext;     // 98 - made by the first BuildTaskGraph
	};
	static_assert(sizeof(hknpHybridBroadPhase) == 0xA0);

	/**
	 * The tasks of hknpHybridBroadPhase::BuildTaskGraph and what they work with: they are used again in each step.
	 */
	struct hknpHybridBroadPhaseTaskContext
	{
	public:
		// members
		hknpSimulationContext*                 simulationContext;  // 00
		hknpHybridBroadPhase*                  broadPhase;         // 08
		hknpBody*                              bodies;             // 10
		void*                                  previousAabbs;      // 18 - hkAabb16 by body
		void*                                  bodyManager;        // 20 - the world's hknpBodyManager
		hkRefPtr<hknpHBPUpdateDirtyBodiesTask> updateDirtyBodies;  // 28
		hkRefPtr<hknpHBPUpdateTreeTask>        updateTrees[8];     // 30 - by layer
		hkRefPtr<hknpHBPTreeVsTreeTask>        findPairs[16];      // 70 - by pair of layers
		hkRefPtr<hknpHBPFinishUpdateTask>      finishUpdate;       // F0
		hkBlockStreamBase::Stream*             newPairs;           // F8 - where the pairs go
	};
	static_assert(sizeof(hknpHybridBroadPhaseTaskContext) == 0x100);
}
