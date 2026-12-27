#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Havok/hknpAllHitsCollector.h"
#include "RE/Havok/hknpClosestHitCollector.h"
#include "RE/Havok/hknpUniqueBodyIdHitCollector.h"
#include "RE/NetImmerse/NiExtraData.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class bhkWorld;
	class Explosion;
	class hknpBSWorld;
	class TESObjectREFR;

	/**
	 * Keeps what stands between an explosion and something it may hurt.
	 */
	class __declspec(novtable) ExplosionClosestHitCollector :
		public hknpClosestHitCollector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExplosionClosestHitCollector };
		static constexpr auto VTABLE{ VTABLE::ExplosionClosestHitCollector };

		// override (hknpClosestHitCollector)
		~ExplosionClosestHitCollector() override;  // 00
		bool HasHit() const override;              // 03

		// members
		const Explosion*   explosion;  // 90
		const hknpBSWorld* world;      // 98
		std::uint8_t       unkA0[16];  // A0
	};
	static_assert(sizeof(ExplosionClosestHitCollector) == 0xB0);

	/**
	 * Keeps the closest hit of a line of fire: what the projectile's force moves aside doesn't count.
	 */
	class __declspec(novtable) ProjectileLOSCollector :
		public hknpClosestHitCollector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ProjectileLOSCollector };
		static constexpr auto VTABLE{ VTABLE::ProjectileLOSCollector };

		// override (hknpClosestHitCollector)
		~ProjectileLOSCollector() override;  // 00
		bool HasHit() const override;        // 03

		// members
		const hknpBSWorld* world;  // 90
		float              force;  // 98 - the projectile's
	};
	static_assert(sizeof(ProjectileLOSCollector) == 0xA0);

	/**
	 * Keeps the closest hit of a ray past a part of it.
	 */
	class __declspec(novtable) SpecificItemCollector :
		public hknpClosestHitCollector  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SpecificItemCollector };
		static constexpr auto VTABLE{ VTABLE::SpecificItemCollector };

		// override (hknpClosestHitCollector)
		~SpecificItemCollector() override;  // 00
		bool HasHit() const override;       // 03

		// members
		std::uint16_t unk90;        // 90
		std::uint16_t unk92;        // 92
		float         minFraction;  // 94 - hits before this part of the ray don't count
		std::uint64_t pad98;        // 98
	};
	static_assert(sizeof(SpecificItemCollector) == 0xA0);

	namespace Workshop
	{
		/**
		 * Keeps the closest hit of a check for room around an item, but not one on the item itself.
		 */
		class __declspec(novtable) CheckBuildRadiusCollector :
			public hknpAnyHitCollector  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__CheckBuildRadiusCollector };
			static constexpr auto VTABLE{ VTABLE::Workshop__CheckBuildRadiusCollector };

			// members
			const TESObjectREFR* ignore;  // 90
			const hknpBSWorld*   world;   // 98
		};
		static_assert(sizeof(CheckBuildRadiusCollector) == 0xA0);

		/**
		 * Keeps the closest hit of the ray that puts an item in front of the player.
		 */
		class __declspec(novtable) ForwardCastCollector :
			public hknpClosestHitCollector  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__ForwardCastCollector };
			static constexpr auto VTABLE{ VTABLE::Workshop__ForwardCastCollector };

			// override (hknpClosestHitCollector)
			~ForwardCastCollector() override;  // 00
			bool HasHit() const override;      // 03

			// members
			const hknpBSWorld* world;  // 90
			std::uint64_t      pad98;  // 98
		};
		static_assert(sizeof(ForwardCastCollector) == 0xA0);

		/**
		 * Keeps whether anything but an item itself lies on the ground below it.
		 */
		class __declspec(novtable) GroundIntersectCollector :
			public hknpAnyHitCollector  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__GroundIntersectCollector };
			static constexpr auto VTABLE{ VTABLE::Workshop__GroundIntersectCollector };

			// members
			const hknpBSWorld*   world;   // 90
			const TESObjectREFR* ignore;  // 98
		};
		static_assert(sizeof(GroundIntersectCollector) == 0xA0);

		/**
		 * Keeps every hit of a check for shelter, one for each body. The set of the bodies hit isn't mapped. Its fields are
		 * not mapped.
		 */
		class __declspec(novtable) hknpCheckShelterHitsCollector :
			public hknpAllHitsCollector  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__hknpCheckShelterHitsCollector };
			static constexpr auto VTABLE{ VTABLE::Workshop__hknpCheckShelterHitsCollector };

			// override (hknpAllHitsCollector)
			~hknpCheckShelterHitsCollector() override;         // 00
			void AddHit(const hknpCollisionResult&) override;  // 02
			bool HasHit() const override;                      // 03

			// members
			std::uint8_t unk3F0[0x20];  // 3F0
		};
		static_assert(sizeof(hknpCheckShelterHitsCollector) == 0x410);

		/**
		 * Finds the closest pair of connect points a workshop item can snap by.
		 */
		class __declspec(novtable) hknpClosestConnectPointCollector :
			public hknpUniqueBodyIdHitCollector  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__hknpClosestConnectPointCollector };
			static constexpr auto VTABLE{ VTABLE::Workshop__hknpClosestConnectPointCollector };

			// override (hknpUniqueBodyIdHitCollector)
			~hknpClosestConnectPointCollector() override;  // 00
			bool HasHit() const override;                  // 03

			// members
			const NiTransform*                      itemTransform;      // 400
			NiPoint3                                parentPosition;     // 408
			const bhkWorld*                         world;              // 418
			BSTArray<void*>                         candidates;         // 420 - the pairs of points close enough
			std::uint8_t                            unk438[0x8];        // 438
			std::uint8_t                            best[0x70];         // 440 - the closest pair
			std::uint8_t                            second[0x70];       // 4B0
			NiTransform                             itemTransformCopy;  // 520
			BSTSmartPointer<BSConnectPoint::Parent> parentPoint;        // 560
			const TESObjectREFR*                    reference;          // 568
			std::uint8_t                            unk570[0x10];       // 570
		};
		static_assert(sizeof(hknpClosestConnectPointCollector) == 0x580);

		/**
		 * Counts the references a workshop item stands in.
		 */
		class __declspec(novtable) hknpCountIntersectingRefsCollector :
			public hknpUniqueBodyIdHitCollector  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__hknpCountIntersectingRefsCollector };
			static constexpr auto VTABLE{ VTABLE::Workshop__hknpCountIntersectingRefsCollector };

			// override (hknpUniqueBodyIdHitCollector)
			~hknpCountIntersectingRefsCollector() override;  // 00
			bool HasHit() const override;                    // 03

			// members
			std::uint8_t                            unk400[0x28];      // 400
			void*                                   skippedRefs;       // 428
			BSTSmartPointer<BSConnectPoint::Parent> snappedPoint;      // 430
			const TESObjectREFR*                    item;              // 438 - the workshop item
			const TESObjectREFR*                    snappedReference;  // 440
			const bhkWorld*                         world;             // 448
			std::uint32_t                           count;             // 450
		};
		static_assert(sizeof(hknpCountIntersectingRefsCollector) == 0x460);

		/**
		 * Keeps the closest hit an item can stand on.
		 */
		class __declspec(novtable) hknpWorkshopCastCollector :
			public hknpClosestHitCollector  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__hknpWorkshopCastCollector };
			static constexpr auto VTABLE{ VTABLE::Workshop__hknpWorkshopCastCollector };

			// override (hknpClosestHitCollector)
			~hknpWorkshopCastCollector() override;             // 00
			void AddHit(const hknpCollisionResult&) override;  // 02
			bool HasHit() const override;                      // 03

			// members
			const hknpBSWorld*   world;                // 90
			const TESObjectREFR* ignore;               // 98
			TESObjectREFR*       settledRef;           // A0 - the reference the ray came to rest on
			std::uint32_t        settledCombinedBody;  // A8 - the body, when it is one of a cell's combined ones
			bool                 checkHitReference;    // AC
			bool                 allStaticsStackable;  // AD
			bool                 ignoreFrustumCheck;   // AE
		};
		static_assert(sizeof(hknpWorkshopCastCollector) == 0xB0);

		/**
		 * Keeps whether an item stands in another one.
		 */
		class __declspec(novtable) hknpWorkshopIntersectCollector :
			public hknpAnyHitCollector  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__hknpWorkshopIntersectCollector };
			static constexpr auto VTABLE{ VTABLE::Workshop__hknpWorkshopIntersectCollector };

			// members
			std::uint64_t      ignoreBodies[8];            // 90 - an arena of the bodies to pass over
			const hknpBSWorld* world;                      // D0
			bool               sinkable;                   // D8
			bool               ignoreSplineIntersections;  // D9
		};
		static_assert(sizeof(hknpWorkshopIntersectCollector) == 0xE0);
	}
}
