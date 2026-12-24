#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hknpBroadPhase
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBroadPhase };
		static constexpr auto VTABLE{ VTABLE::hknpBroadPhase };

		// add
		virtual ~hknpBroadPhase();        // 00
		virtual void AddBodies();         // 01 - PDB: hknpHybridBroadPhase::addBodies(hknpBodyId*,int,hknpBody*)
		virtual void RemoveBodies();      // 02 - PDB: hknpHybridBroadPhase::removeBodies(hknpBodyId*,int,hknpBody*)
		virtual void Unk_03();            // 03
		virtual void Update();            // 04 - PDB: hknpHybridBroadPhase::update(hknpBody*,hknpBroadPhase::UpdateMode)
		virtual void Optimize();          // 05 - PDB: hknpHybridBroadPhase::optimize(hknpBody*)
		virtual void BuildTaskGraph();    // 06 - PDB: hknpHybridBroadPhase::buildTaskGraph(hknpWorld*,hknpSimulationContext*,hkBlockStream<hknpBodyIdPair>*,hkTaskGraph*)
		virtual void Unk_07();            // 07
		virtual void FindAllPairs();      // 08 - PDB: hknpHybridBroadPhase::findAllPairs(hknpSimulationThreadContext&,hkBlockStream<hknpBodyIdPair>::Writer*)
		virtual void FindNewPairs();      // 09 - PDB: hknpHybridBroadPhase::findNewPairs(hknpSimulationThreadContext&,hknpBody*,hkAabb16*,hkBlockStream<hknpBodyIdPair>::Writer*)
		virtual void QueryAabb();         // 0A - PDB: hknpHybridBroadPhase::queryAabb(hknpBroadPhase::AabbQuery&,hkArray<hknpBodyId,hkContainerHeapAllocator>&)
		virtual void QueryAabbNmp();      // 0B - PDB: hknpHybridBroadPhase::queryAabbNmp(hknpBroadPhase::AabbQuery&,hkAabb16&,hkAabb*,hkArray<hknpBodyId,hkContainerHeapAllocator>&)
		virtual void CastRay();           // 0C - PDB: hknpHybridBroadPhase::castRay(hknpRayCastQuery&,hknpBody*,hknpWorld&,hkIntSpaceUtil&,hknpCollisionQueryCollector*)
		virtual void CastShape();         // 0D - PDB: hknpHybridBroadPhase::castShape(hknpShapeCastQuery&,hkRotationf&,hknpBody*,hknpWorld&,hkIntSpaceUtil&,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*)
		virtual void QueryPoint();        // 0E - PDB: hknpHybridBroadPhase::queryPoint(hknpPointQuery&,hknpBody*,hknpWorld&,hkIntSpaceUtil&,hknpCollisionQueryCollector*)
		virtual void GetClosestPoints();  // 0F - PDB: hknpHybridBroadPhase::getClosestPoints(hknpClosestPointsQuery&,hkTransformf&,hknpBody*,hknpWorld&,hkIntSpaceUtil&,hknpCollisionQueryCollector*)
	};
	static_assert(sizeof(hknpBroadPhase) == 0x8);

	/**
	 * A hknpBroadPhase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpHybridBroadPhase :
		public hknpBroadPhase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHybridBroadPhase };
		static constexpr auto VTABLE{ VTABLE::hknpHybridBroadPhase };

		// members
		std::uint8_t unk08[0x98];  // 08
	};
	static_assert(sizeof(hknpHybridBroadPhase) == 0xA0);
}
