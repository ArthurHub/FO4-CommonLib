#pragma once

// bhkPickData — Bethesda's raycast query/result container
//
// Used with bhkWorld::PickObject() to perform raycasts against the physics world.
// Encapsulates the ray origin/destination, collision filter, and hit results.
//
// The struct supports both single-hit and multi-hit queries:
//   - Single hit: check HasHit(), then GetHitFraction() and GetNiAVObject()
//   - Multi-hit:  check GetAllCollectorRayHitSize(), iterate with GetAllCollectorRayHitAt()
//
// Thread safety:
//   bhkWorld::PickObject handles world locking internally. Do NOT call
//   hknpWorld::CastRay directly without acquiring the world read lock first
//   (it will crash — this is a confirmed FO4VR-specific issue).
//
// Collision filter values (common):
//   0x02420028 — RE::CollisionLayers::ITEM_PICK_FILTER, the world and the bodies in it
//   0x00000001 — Everything
//   See COL_LAYER enum for layer definitions.
//
// Usage:
//   RE::bhkPickData pick;
//   pick.SetStartEnd(handPos, handPos + handForward * maxDist);
//   pick.collisionFilter.filter = RE::CollisionLayers::ITEM_PICK_FILTER;
//
//   if (bhkWorld->PickObject(pick)) {
//       // Single closest hit
//       RE::NiAVObject* hitObj = pick.GetNiAVObject();
//       RE::hknpBody* hitBody = pick.GetBody();
//       float fraction = pick.GetHitFraction();  // 0..1 along ray
//       float hitDist = fraction * maxDist;
//
//       // Or iterate all hits
//       pick.SortAllCollectorHits();
//       for (int i = 0; i < pick.GetAllCollectorRayHitSize(); i++) {
//           RE::hknpCollisionResult res;
//           if (pick.GetAllCollectorRayHitAt(i, res)) {
//               // Process each hit...
//           }
//       }
//   }
//
//   // Reuse for another raycast
//   pick.Reset();
//   pick.SetStartEnd(newStart, newEnd);

#include "RE/Bethesda/MemoryManager.h"
#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpCollisionResult.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class TESObjectCELL;
	class hknpBSMaterialProperties;
	class hknpSphereShape;

	class CFilter;
	class TESObjectREFR;

	/// bhkPickData — raycast query parameters and results.
	///
	/// Memory layout: 0xE0 bytes (heap-allocated via F4_HEAP_REDEFINE_NEW).
	/// Construct with default constructor, then configure with SetStartEnd()
	/// and collisionFilter before passing to bhkWorld::PickObject().
	struct bhkPickData
	{
	public:
		/// Construct with default values (no hit, zero ray).
		bhkPickData()
		{
			typedef bhkPickData*           func_t(bhkPickData*);
			static REL::Relocation<func_t> func{ REL::RelocationID(526783, 2230668) };  // VR: tested
			func(this);
		}

		/// Set the ray start and end points in game-space coordinates.
		/// The ray goes from start to end — fraction 0.0 is at start, 1.0 is at end.
		///
		/// @param start  Ray origin (game-space coordinates)
		/// @param end    Ray endpoint (game-space coordinates)
		void SetStartEnd(const NiPoint3& start, const NiPoint3& end)
		{
			using func_t = decltype(&bhkPickData::SetStartEnd);
			static REL::Relocation<func_t> func{ REL::RelocationID(747470, 2236622) };  // VR: tested
			return func(this, start, end);
		}

		/// Reset all results for reuse (keeps the struct allocated).
		/// Call this before reusing a bhkPickData for another raycast.
		void Reset()
		{
			using func_t = decltype(&bhkPickData::Reset);
			static REL::Relocation<func_t> func{ REL::RelocationID(438299, 2277761) };
			return func(this);
		}

		/// Check if the raycast found any hit.
		/// @return True if at least one body was hit
		bool HasHit()
		{
			using func_t = decltype(&bhkPickData::HasHit);
			static REL::Relocation<func_t> func{ REL::RelocationID(1181584, 2277770) };  // VR: tested
			return func(this);
		}

		/// Get the hit fraction (0.0 = ray start, 1.0 = ray end).
		/// Multiply by your max distance to get the actual hit distance.
		/// Only valid if HasHit() returns true.
		float GetHitFraction()
		{
			using func_t = decltype(&bhkPickData::GetHitFraction);
			static REL::Relocation<func_t> func{ REL::RelocationID(476687, 2277771) };  // VR: tested
			return func(this);
		}

		/// Get the number of hits in the all-hits collector.
		/// Only populated if using the all-hits collector mode.
		int32_t GetAllCollectorRayHitSize()
		{
			using func_t = decltype(&bhkPickData::GetAllCollectorRayHitSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(1288513, 2277765) };
			return func(this);
		}

		/// Get a specific hit result from the all-hits collector by index.
		///
		/// @param i    Hit index (0-based)
		/// @param res  [out] Collision result with hit position, normal, body info
		/// @return True if the hit at index i was valid
		bool GetAllCollectorRayHitAt(uint32_t i, hknpCollisionResult& res)
		{
			using func_t = decltype(&bhkPickData::GetAllCollectorRayHitAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(583997, 2277766) };
			return func(this, i, res);
		}

		/// Sort all-hits collector results by hit fraction (closest first).
		/// Call this before iterating if you want hits in distance order.
		void SortAllCollectorHits()
		{
			using func_t = decltype(&bhkPickData::SortAllCollectorHits);
			static REL::Relocation<func_t> func{ REL::RelocationID(1274842, 2277767) };
			return func(this);
		}

		/// Resolve the closest hit to a NiAVObject (scene graph node).
		/// Returns nullptr if the hit body has no associated NiAVObject.
		/// This traverses from the physics body back to the render object.
		NiAVObject* GetNiAVObject()
		{
			using func_t = decltype(&bhkPickData::GetNiAVObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(863406, 2277763) };  // VR: tested
			return func(this);
		}

		/// Get the hknpBody that was hit (closest hit).
		/// Returns the raw Havok body pointer — use for physics operations.
		hknpBody* GetBody()
		{
			using func_t = decltype(&bhkPickData::GetBody);
			static REL::Relocation<func_t> func{ REL::RelocationID(1223055, 2277762) };
			return func(this);
		}

		/// Releases the world reference that bhkWorld::PickObject leaves in the pick data
		/// (FO4VR 0x1DF8ED6 stores it at +C0; the game's own callers release it when the
		/// pick data goes out of scope, for example 0x7F89BD..0x7F8A03).
		~bhkPickData() noexcept
		{
			if (const auto* held = std::exchange(world, nullptr)) {
				held->RemoveReference();
			}
		}

		bhkPickData(const bhkPickData&) = delete;
		bhkPickData& operator=(const bhkPickData&) = delete;

		/**
		 * The constructor for a ray from one point to another, in game units.
		 */
		[[nodiscard]] bhkPickData* ctor(CFilter a_filter, const NiPoint3& a_from, const NiPoint3& a_to)
		{
			using func_t = decltype(&bhkPickData::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(884870, 2192211) };  // VR: tested
			return func(this, a_filter, a_from, a_to);
		}

		// members
		std::uint64_t       raycastFlags;     // 00 — raycast configuration flags
		std::uint16_t       raycastMode;      // 08 — query mode (single/all hits)
		CFilter             collisionFilter;  // 0C — collision layer filter (set before PickObject)
		std::uint64_t       shapeCastInfo;    // 10 — shape cast extra info
		std::uint32_t       queryFlags;       // 18 — additional query flags
		hkVector4f          rayOrigin;        // 20 — ray start point (Havok space, set by SetStartEnd)
		hkVector4f          rayDest;          // 30 — ray end point (Havok space, set by SetStartEnd)
		char                gap40[16];        // 40 — internal state
		int                 hitStatus;        // 50 — hit status code
		hknpCollisionResult result;           // 60 — closest hit collision result (16-byte aligned)
		hkReferencedObject* world;            // C0 — the world PickObject queried, holding one reference
		std::uint64_t       layerMask;        // C8 — a bit per COL_LAYER, set by the caller: the cast uses a filter made of it and collisionFilter; 0: the world's own filter. RENAMED: was collisionLayer
		__int64             collector;        // D0 — the caller's own hknpCollisionQueryCollector; 0: the closest hit
		std::int32_t        collectorType;    // D8 — what collector is: 0 a hknpAllHitsCollector, whose hits PickObject sorts and the functions above read; 3 from the constructor. RENAMED: was collectorStatus
		std::uint8_t        unkDC;            // DC — 1 from the constructor, no reader known
		bool                maySkip;          // DD — true from the constructor: past the limit of picks since the last physics update PickObject returns false without a cast. No version of the game counts its picks, so it doesn't happen unless a mod does. RENAMED: DC and DD were field_DC
		bool                wasSkipped;       // DE — PickObject left the cast out for that. RENAMED: was field_DE
		std::uint8_t        padDF;            // DF — RENAMED: was field_DF
		F4_HEAP_REDEFINE_NEW(bhkPickData);
	};
	static_assert(sizeof(bhkPickData) == 0xE0);
	static_assert(offsetof(bhkPickData, result) == 0x60);
	static_assert(offsetof(bhkPickData, world) == 0xC0);

	/**
	 * Finds the height of the ground at a point by casting a small sphere down: the pathing grid's builder uses it.
	 *
	 */
	class HeightFieldCaster
	{
	public:
		/**
		 * Moves a_point down to what the sphere hits: the hit's reference and material, and a_strayed for a reference
		 * that belongs elsewhere. False when nothing is hit. The engine's operator().
		 */
		[[nodiscard]] bool Cast(NiPoint3A& a_point, NiPointer<TESObjectREFR>& a_ref, std::uint16_t& a_material, bool& a_strayed)
		{
			using func_t = decltype(&HeightFieldCaster::Cast);
			static REL::Relocation<func_t> func{ REL::RelocationID(1132802, 2189438) };  // VR: checked
			return func(this, a_point, a_ref, a_material, a_strayed);
		}

		// members
		std::uint8_t              warnedReferences[0x20];  // 00 - a set in the thread's scrap heap
		TESObjectCELL*            cell;                    // 20
		TESObjectCELL*            skyCell;                 // 28
		hknpBSMaterialProperties* materialProperties;      // 30
		hkRefPtr<hknpSphereShape> shape;                   // 38
		float                     castLength;              // 40
		float                     radius;                  // 44
		float                     maxHeight;               // 48
	};
};
