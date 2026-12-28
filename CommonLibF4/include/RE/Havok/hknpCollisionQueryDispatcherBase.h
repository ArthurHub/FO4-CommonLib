#pragma once

#include "RE/Havok/hknpRayCastQuery.h"

namespace RE
{
	struct hknpBody;
	struct hknpCollisionQueryContext;

	class hkTransformf;
	class hknpCollisionQueryCollector;
	class hknpShape;

	/**
	 * Where one of a query's two shapes comes from: a body, a child of its compound shape, or the query itself.
	 */
	struct hknpShapeQueryInfo
	{
	public:
		// members
		const hknpBody*     body{ nullptr };                  // 00 - null for the query's own shape
		const hknpShape*    rootShape{ nullptr };             // 08 - the body's
		const hknpShape*    parentShape{ nullptr };           // 10 - the compound shape a child is taken from
		std::uint32_t       shapeKey{ 0xFFFFFFFF };           // 18 - the child's; 0xFFFFFFFF for the whole shape
		std::uint32_t       shapeKeyBits{ 0 };                // 1C - how many bits of it are used
		const hkTransformf* transform{ nullptr };             // 20 - the shape's place in the world
		std::uint64_t       unk28{ 0 };                       // 28
		float               convexRadius{ 0.0f };             // 30
		std::uint32_t       hasScale{ 0 };                    // 34
		std::uint32_t       scaleMode{ 0 };                   // 38
		std::uint32_t       pad3C{ 0 };                       // 3C
		hkVector4f          scale{ 1.0f, 1.0f, 1.0f, 1.0f };  // 40
		hkVector4f          scaleOffset;                      // 50
	};
	static_assert(sizeof(hknpShapeQueryInfo) == 0x60);

	/**
	 * Picks the query's function by the classes of the two shapes. The world has one. It has no vtable, and its tables
	 * aren't declared.
	 */
	class hknpCollisionQueryDispatcherBase
	{
	public:
		/**
		 * Casts the query's shape against one shape, unless the context's filter keeps the two apart.
		 */
		void CastShape(hknpCollisionQueryContext* a_context, const hknpShapeCastQuery& a_query, const hknpShapeQueryInfo& a_queryShapeInfo, const hknpShape* a_targetShape, const hknpQueryFilterData& a_targetFilterData, const hknpShapeQueryInfo& a_targetShapeInfo, const hkTransformf& a_transform, bool a_queryAndTargetSwapped, hknpCollisionQueryCollector* a_collector, hknpCollisionQueryCollector* a_startCollector)
		{
			using func_t = decltype(&hknpCollisionQueryDispatcherBase::CastShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(342855, 2256382) };  // VR: tested
			func(this, a_context, a_query, a_queryShapeInfo, a_targetShape, a_targetFilterData, a_targetShapeInfo, a_transform, a_queryAndTargetSwapped, a_collector, a_startCollector);
		}
	};
}
