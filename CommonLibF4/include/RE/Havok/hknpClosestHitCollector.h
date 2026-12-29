#pragma once

// hknpClosestHitCollector — keeps only the single closest collision hit
//
// The most commonly used collector. Automatically discards farther hits,
// so after a query you either have zero or one result.
//
// Usage:
//   RE::hknpClosestHitCollector collector;
//   world->CastRay(query, &collector);
//   if (collector.hasHit) {
//       float dist = collector.result.fraction;
//       hknpBodyId hitBody = collector.result.hitBodyInfo.m_bodyId;
//       hkVector4f hitPos = collector.result.position;
//       hkVector4f hitNorm = collector.result.normal;
//   }

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkHeap.h"
#include "RE/Havok/hknpCollisionQueryCollector.h"
#include "RE/Havok/hknpCollisionResult.h"

namespace RE
{
	/// hknpClosestHitCollector — stores only the closest hit from a collision query.
	///
	/// Memory layout: 0x90 bytes. Stack-allocatable.
	/// Constructor at REL::ID(951692)+0x10.
	class __declspec(novtable) hknpClosestHitCollector :
		public hknpCollisionQueryCollector  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpClosestHitCollector };
		static constexpr auto VTABLE{ VTABLE::hknpClosestHitCollector };

		HK_HEAP_REDEFINE_NEW()

		/**
		 * Sets the fields as the game's constructor does (1.10.163 951692+0x10; 1.10.984 and 1.11.x inline it at every
		 * use): no hit, the early-out distance at its largest, the result's distance and keys empty.
		 */
		hknpClosestHitCollector()
		{
			stl::emplace_vtable(this);
			auto*      bytes = reinterpret_cast<std::byte*>(this);
			const auto put = [&]<class T>(std::size_t a_offset, T a_value) { std::memcpy(bytes + a_offset, &a_value, sizeof(T)); };
			put(0x08, std::uint32_t{ 0 });
			for (std::size_t offset = 0x10; offset < 0x20; offset += 4) {
				put(offset, std::uint32_t{ 0x5F7FFFF0 });
			}
			std::memset(bytes + 0x20, 0, 0x20);
			put(0x40, std::uint32_t{ 0x7F7FFFEE });
			put(0x48, std::uint32_t{ 0x7FFFFFFF });
			put(0x4C, std::uint16_t{ 0xFFFF });
			put(0x50, std::uint32_t{ 0xFFFFFFFF });
			put(0x54, std::uint32_t{ 0 });
			put(0x58, std::uint64_t{ 0 });
			put(0x60, std::uint32_t{ 0x7FFFFFFF });
			put(0x64, std::uint16_t{ 0xFFFF });
			put(0x68, std::uint32_t{ 0xFFFFFFFF });
			put(0x6C, std::uint32_t{ 0 });
			put(0x70, std::uint64_t{ 0 });
			put(0x78, std::uint64_t{ 0 });
			put(0x80, std::uint8_t{ 0 });
		}

		// override (hknpCollisionQueryCollector)
		void                       Reset() override;                             // 01
		void                       AddHit(const hknpCollisionResult&) override;  // 02
		bool                       HasHit() const override;                      // 03
		std::int32_t               GetNumHits() const override;                  // 04
		const hknpCollisionResult* GetHits() const override;                     // 05

		// members
		hknpCollisionResult result;  // 20 — the closest hit result (valid if hasHit == true)
		bool                hasHit;  // 80 — true if a hit was recorded
	};
	static_assert(sizeof(hknpClosestHitCollector) == 0x90);

	/**
	 * A hknpClosestHitCollector of the engine's. It adds no fields.
	 */
	class __declspec(novtable) hknpAnyHitCollector :
		public hknpClosestHitCollector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpAnyHitCollector };
		static constexpr auto VTABLE{ VTABLE::hknpAnyHitCollector };

		// override (hknpClosestHitCollector)
		~hknpAnyHitCollector() override;  // 00
		bool HasHit() const override;     // 03
	};
	static_assert(sizeof(hknpAnyHitCollector) == 0x90);
}
