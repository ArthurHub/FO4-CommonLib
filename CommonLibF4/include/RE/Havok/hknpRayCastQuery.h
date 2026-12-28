#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpCollisionResult.h"
#include "RE/Havok/hknpMaterialId.h"

namespace RE
{
	class hknpCollisionFilter;
	class hknpShape;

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

	/**
	 * What hknpWorld::CastShape takes: a shape moved along a ray. bhkPickData::SetStartEnd fills a ray with its inverse.
	 */
	class hknpShapeCastQuery :
		public hknpCollisionQuery  // 00
	{
	public:
		// members
		const hknpShape* shape{ nullptr };  // 20
		std::uint64_t    pad28{ 0 };        // 28
		hkcdRay          ray{};             // 30
		float            unk60{ 0.001f };   // 60 - what the game gives, as are the zeros below
		std::uint32_t    unk64{ 0 };        // 64
		std::uint32_t    unk68{ 0 };        // 68
		std::uint32_t    pad6C{ 0 };        // 6C
		std::uint64_t    unk70{ 0 };        // 70
		std::uint64_t    pad78{ 0 };        // 78
	};
	static_assert(sizeof(hknpShapeCastQuery) == 0x80);

	class hknpRayCastQueryResult :
		public hknpCollisionResult  // 00
	{};
	static_assert(sizeof(hknpRayCastQueryResult) == 0x60);
}
