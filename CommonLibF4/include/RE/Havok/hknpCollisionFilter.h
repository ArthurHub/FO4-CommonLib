#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpConstraintId.h"

namespace RE
{
	class hknpWorld;

	struct hknpBody;
	struct hknpQueryFilterData;

	/**
	 * What decides whether two bodies, or a query and a body, collide. A world has one: hknpWorld::GetCollisionFilter.
	 */
	class __declspec(novtable) hknpCollisionFilter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCollisionFilter };
		static constexpr auto VTABLE{ VTABLE::hknpCollisionFilter };

		enum class Type : std::uint8_t
		{
			kUnknown = 0,
			kConstraint = 1,
			kGroup = 2,
			kPair = 3,
			kUser = 4
		};

		enum class FilterType : std::uint8_t
		{
			kUnknown = 0,
			kConstraint = 1,  // hknpConstraintCollisionFilter
			kGroup = 2,
			kPair = 3,  // hknpPairCollisionFilter
			kUser = 4   // bhkCollisionFilter
		};

		struct FilterInput;

		// add: the five filter functions, pure here. The PDB names 05, 07 and 08; 06 is the overload MSVC groups with them
		virtual void FilterBodyPairs() = 0;                                                                                                             // 04 - (world, body ID pairs, count) -> the count kept; bhkCollisionFilter's checks the layers - PDB: hknpBSCustomCollisionFilter::filterBodyPairs(hknpWorld&,hknpBodyIdPair*,int)
		virtual bool IsCollisionEnabled(std::uint32_t a_queryType, std::uint8_t a_layer) = 0;                                                           // 08
		virtual bool IsCollisionEnabled(std::uint32_t a_queryType, hknpQueryFilterData& a_filterData, hknpBody& a_body) = 0;                            // 07
		virtual bool IsCollisionEnabled(std::uint32_t a_queryType, hknpBodyId a_bodyA, hknpBodyId a_bodyB) = 0;                                         // 06
		virtual bool IsCollisionEnabled(std::uint32_t a_queryType, bool a_targetShapeIsB, FilterInput& a_shapeInputA, FilterInput& a_shapeInputB) = 0;  // 05

		// members
		FilterType    type;   // 10
		std::uint8_t  pad11;  // 11
		std::uint16_t pad12;  // 12
		std::uint32_t pad14;  // 14
	};
	static_assert(sizeof(hknpCollisionFilter) == 0x18);

	/**
	 * A filter that keeps a count of the reasons two bodies must not collide, and asks its child filter about every
	 * other pair. The engine's hknpConstraintCollisionFilter derives from it.
	 */
	class __declspec(novtable) hknpPairCollisionFilter :
		public hknpCollisionFilter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPairCollisionFilter };
		static constexpr auto VTABLE{ VTABLE::hknpPairCollisionFilter };

		struct MapPairFilterKeyOverrideType
		{
		public:
			// members
			void*        elem;      // 00
			std::int32_t numElems;  // 08
			std::int32_t hashMod;   // 0C
		};
		static_assert(sizeof(MapPairFilterKeyOverrideType) == 0x10);

		/**
		 * A pair of bodies, the lower ID first.
		 */
		struct Key
		{
		public:
			Key() noexcept = default;

			Key(hknpBodyId a_bodyA, hknpBodyId a_bodyB) noexcept
			{
				const bool aFirst = a_bodyA.value < a_bodyB.value;
				bodyA = aFirst ? a_bodyA : a_bodyB;
				bodyB = aFirst ? a_bodyB : a_bodyA;
			}

			// members
			hknpBodyId bodyA;  // 00
			hknpBodyId bodyB;  // 04
		};
		static_assert(sizeof(Key) == 0x8);

		struct MapOperations
		{};

		using Map = hkMapBase<Key, std::uint32_t, MapOperations>;

		// Adds one to the pair's count and rebuilds the collision caches of one of the bodies. Returns the new count.
		std::int32_t DisableCollisionsBetween(hknpWorld* a_world, hknpBodyId a_bodyA, hknpBodyId a_bodyB)
		{
			using func_t = decltype(&hknpPairCollisionFilter::DisableCollisionsBetween);
			static REL::Relocation<func_t> func{ REL::RelocationID(379288, 2261661) };  // VR: tested
			return func(this, a_world, a_bodyA, a_bodyB);
		}

		// Takes one off the pair's count; at 0 the pair collides again. Returns the count left.
		std::int32_t EnableCollisionsBetween(hknpWorld* a_world, hknpBodyId a_bodyA, hknpBodyId a_bodyB)
		{
			using func_t = decltype(&hknpPairCollisionFilter::EnableCollisionsBetween);
			static REL::Relocation<func_t> func{ REL::VariantID(1509398, 2261662, 0x196DF80) };  // VR: tested
			return func(this, a_world, a_bodyA, a_bodyB);
		}

		// Forgets every pair, whatever its count, without rebuilding any collision caches.
		void ClearAll()
		{
			using func_t = decltype(&hknpPairCollisionFilter::ClearAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(524605, 2261663) };  // VR: tested
			return func(this);
		}

		/**
		 * Drops a pair from disabledPairs whatever its count, without rebuilding any collision caches: kFailure when it
		 * wasn't there. Prefer EnableCollisionsBetween, which keeps the count of the other reasons.
		 */
		hkResult RemovePair(Key a_key)
		{
			using func_t = hkResult*(Map*, hkResult*, Key);
			static REL::Relocation<func_t> func{ REL::RelocationID(1264604, 2261684) };  // VR: tested
			hkResult                       result;
			func(&disabledPairs, &result, a_key);
			return result;
		}

		// members
		Map                           disabledPairs;  // 18 - how many reasons each pair has not to collide
		hkRefPtr<hknpCollisionFilter> childFilter;    // 28 - asked about every pair that isn't disabled
	};
	static_assert(sizeof(hknpPairCollisionFilter) == 0x30);

	/**
	 * Keeps the two bodies of each enabled constraint from colliding. The engine's subscribes to the world's constraint
	 * signals with the two handlers below (it is not hknpWorld::GetCollisionFilter, which is bhkCollisionFilter), and
	 * keeps its counts in the pairs of its base.
	 */
	class __declspec(novtable) hknpConstraintCollisionFilter :
		public hknpPairCollisionFilter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConstraintCollisionFilter };
		static constexpr auto VTABLE{ VTABLE::hknpConstraintCollisionFilter };

		// The world's signal handler for a constraint that is added or enabled: disables collisions between its bodies.
		void OnConstraintEnabledSignal(hknpWorld* a_world, hknpConstraintId a_constraintId)
		{
			using func_t = decltype(&hknpConstraintCollisionFilter::OnConstraintEnabledSignal);
			static REL::Relocation<func_t> func{ REL::RelocationID(1162312, 2258896) };  // VR: tested
			return func(this, a_world, a_constraintId);
		}

		// The world's signal handler for a constraint that is removed or disabled: enables collisions between its bodies again.
		void OnConstraintDisabledSignal(hknpWorld* a_world, hknpConstraintId a_constraintId)
		{
			using func_t = decltype(&hknpConstraintCollisionFilter::OnConstraintDisabledSignal);
			static REL::Relocation<func_t> func{ REL::RelocationID(364134, 2258897) };  // VR: tested
			return func(this, a_world, a_constraintId);
		}

		// members
		hknpWorld* subscribedWorld;  // 30 - whose constraint signals it follows
	};
	static_assert(sizeof(hknpConstraintCollisionFilter) == 0x38);

	/**
	 * A hknpCollisionFilter of the engine's. It adds no fields to hknpCollisionFilter.
	 */
	class __declspec(novtable) hknpDisableCollisionFilter :
		public hknpCollisionFilter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDisableCollisionFilter };
		static constexpr auto VTABLE{ VTABLE::hknpDisableCollisionFilter };
	};
	static_assert(sizeof(hknpDisableCollisionFilter) == 0x18);

	namespace hknpGroupCollisionFilterTypes
	{
		template <std::int32_t A, std::int32_t B, std::int32_t C, std::int32_t D>
		struct Config;
	}

	/**
	 * The group collision filter's base for a Config of its bit counts. It adds no virtual function; the game's one
	 * instantiation, Config<5, 5, 5, 16>, is 0xB0 by its own Havok sized delete.
	 */
	template <class Config>
	class __declspec(novtable) hknpGroupCollisionFilterBase :
		public hknpCollisionFilter  // 00
	{
	public:
		// members
		alignas(0x10) std::int32_t nextFreeSystemGroup;  // 20
		std::uint32_t collisionLookupTable[32];          // 24
	};
	static_assert(sizeof(hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>) == 0xB0);

	/**
	 * A hknpGroupCollisionFilterBase of the engine's. It adds no fields to hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>.
	 */
	class __declspec(novtable) hknpGroupCollisionFilter :
		public hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5, 5, 5, 16>>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpGroupCollisionFilter };
		static constexpr auto VTABLE{ VTABLE::hknpGroupCollisionFilter };
	};
	static_assert(sizeof(hknpGroupCollisionFilter) == 0xB0);

	/**
	 * A hknpCollisionFilter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBSCustomCollisionFilter :
		public hknpCollisionFilter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSCustomCollisionFilter };
		static constexpr auto VTABLE{ VTABLE::hknpBSCustomCollisionFilter };

		// members
		std::uint64_t collidesWith;       // 18 - a bit for each COL_LAYER
		std::uint32_t filterInfo;         // 20 - things of its system group are left out
		bool          ignoreNoCollision;  // 24 - also things whose filter info has bit 14, no collision
		std::uint8_t  pad25[3];           // 25
	};
	static_assert(sizeof(hknpBSCustomCollisionFilter) == 0x28);
}
