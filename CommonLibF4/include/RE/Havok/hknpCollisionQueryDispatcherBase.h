#pragma once

#include "RE/Havok/hknpRayCastQuery.h"

namespace RE
{
	struct hknpCollisionQueryContext;
	struct hknpShapeQueryInfo;

	class hkTransformf;
	class hknpCollisionQueryCollector;
	class hknpShape;
	class hknpShapeCastQuery;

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
