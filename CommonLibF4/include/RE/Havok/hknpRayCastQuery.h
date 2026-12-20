#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpCollisionResult.h"
#include "RE/Havok/hknpMaterialId.h"

namespace RE
{
	class hknpCollisionFilter;

	class hkcdRay
	{
	public:
		// members
		hkVector4f origin;        // 00
		hkVector4f direction;     // 10 - from the start to the end, not normalized
		hkVector4f invDirection;  // 20
	};
	static_assert(sizeof(hkcdRay) == 0x30);

	struct hkcdRayQueryFlags
	{
	public:
		enum class Enum : std::uint32_t
		{
			kNoFlags = 0,
			kDisableBackFacingTriangleHits = 1u << 0,
			kDisableFrontFacingTriangleHits = 1u << 1,
			kEnableInsideHits = 1u << 2,
			kEnableExtraTriangleBevelPlanes = 1u << 3
		};
	};
	static_assert(std::is_empty_v<hkcdRayQueryFlags>);

	struct hknpQueryFilterData
	{
	public:
		// members
		hknpMaterialId          materialId;           // 00
		hkPadSpu<std::uint32_t> collisionFilterInfo;  // 04
		hkPadSpu<std::uint64_t> userData;             // 08
	};
	static_assert(sizeof(hknpQueryFilterData) == 0x10);

	class hknpCollisionQuery
	{
	public:
		// members
		hkPadSpu<hknpCollisionFilter*> filter;         // 00
		hknpQueryFilterData            filterData;     // 08
		std::uint8_t                   levelOfDetail;  // 18
	};
	static_assert(sizeof(hknpCollisionQuery) == 0x20);

	/**
	 * What hknpWorld::CastRay takes. bhkPickData starts with one.
	 */
	struct hknpRayCastQuery :
		public hknpCollisionQuery  // 00
	{
	public:
		// members
		hkcdRay                                              ray;    // 20
		REX::EnumSet<hkcdRayQueryFlags::Enum, std::uint32_t> flags;  // 50
	};
	static_assert(sizeof(hknpRayCastQuery) == 0x60);

	class hknpRayCastQueryResult :
		public hknpCollisionResult  // 00
	{};
	static_assert(sizeof(hknpRayCastQueryResult) == 0x60);
}
