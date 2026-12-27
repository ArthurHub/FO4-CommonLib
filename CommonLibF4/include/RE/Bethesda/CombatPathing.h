#pragma once

#include "RE/Bethesda/BGSWorldLocation.h"
#include "RE/Bethesda/BSPathing.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/CombatMathUtilities.h"
#include "RE/Bethesda/CombatObject.h"
#include "RE/Bethesda/NavMesh.h"

namespace RE
{
	class CombatNavmeshSearch;
	class CombatPathingRequest;
	class CombatPathingRequestAdapter;
	class CombatPathingRequestCovered;
	class CombatPathingRequestMultiGoal;
	class CombatPathingRequestStandard;
	class PathingRequestFly;
	class PathingRequestFlyAction;
	class PathingRequestFlyHover;
	class PathingRequestFlyLand;
	class PathingRequestFlyOrbit;

	/**
	 * The request policy of a CombatPath: it makes a pathing request of type T and keeps it.
	 */
	template <class T>
	class CombatPathRequest
	{
	public:
		// members
		BSTSmartPointer<T> request;  // 00
	};
	static_assert(sizeof(CombatPathRequest<CombatPathingRequestStandard>) == 0x8);

	/**
	 * A CombatPathRequest whose request wraps one of the flight requests, T. It adds no fields.
	 */
	template <class T>
	class CombatPathRequestAdapter :
		public CombatPathRequest<CombatPathingRequestAdapter>  // 00
	{};
	static_assert(sizeof(CombatPathRequestAdapter<PathingRequestFly>) == 0x8);

	/**
	 * The base of what a CombatPath leads to. It has no fields.
	 */
	class CombatPathDestination
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathDestination };
	};
	static_assert(std::is_empty_v<CombatPathDestination>);

	/**
	 * A CombatPathRequest of the engine's. Its fields are not mapped.
	 */
	class CombatPathRequestCovered :
		public CombatPathRequest<CombatPathingRequestCovered>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestCovered };

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(CombatPathRequestCovered) == 0x28);

	/**
	 * A CombatPathRequestAdapter of the engine's. It adds no fields.
	 */
	class CombatPathRequestFlight :
		public CombatPathRequestAdapter<PathingRequestFly>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestFlight };
	};
	static_assert(sizeof(CombatPathRequestFlight) == 0x8);

	/**
	 * A request for a path that attacks from the air. The members were read on 1.10.163; the size is the same on every
	 * version.
	 */
	class CombatPathRequestFlyingAttack :
		public CombatPathRequestAdapter<PathingRequestFlyAction>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestFlyingAttack };

		// members
		ObjectRefHandle target;  // 08
		std::uint32_t   pad0C;   // 0C
	};
	static_assert(sizeof(CombatPathRequestFlyingAttack) == 0x10);

	/**
	 * A request for a path that hovers. The members were read on 1.10.163; the size is the same on every version.
	 */
	class CombatPathRequestHover :
		public CombatPathRequestAdapter<PathingRequestFlyHover>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestHover };

		// members
		BSTArray<void*> destinations;  // 08
	};
	static_assert(sizeof(CombatPathRequestHover) == 0x20);

	/**
	 * A request for a path that flies down and lands. The members were read on 1.10.163; the size is the same on every
	 * version.
	 */
	class CombatPathRequestLanding :
		public CombatPathRequestAdapter<PathingRequestFlyLand>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestLanding };

		// members
		ObjectRefHandle target;        // 08 - what to land by
		float           heading;       // 0C
		std::uint32_t   landingType;   // 10 - a LANDING_TYPE
		float           searchRadius;  // 14
	};
	static_assert(sizeof(CombatPathRequestLanding) == 0x18);

	/**
	 * A CombatPathRequest of the engine's. It adds no fields.
	 */
	class CombatPathRequestMultiGoal :
		public CombatPathRequest<CombatPathingRequestMultiGoal>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestMultiGoal };
	};
	static_assert(sizeof(CombatPathRequestMultiGoal) == 0x8);

	/**
	 * A request for a path that flies around something. The members were read on 1.10.163; the size is the same on every
	 * version.
	 */
	class CombatPathRequestOrbit :
		public CombatPathRequestAdapter<PathingRequestFlyOrbit>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestOrbit };

		// members
		float         radius;  // 08
		std::uint32_t pad0C;   // 0C
	};
	static_assert(sizeof(CombatPathRequestOrbit) == 0x10);

	/**
	 * A CombatPathRequest of the engine's. It adds no fields.
	 */
	class CombatPathRequestStandard :
		public CombatPathRequest<CombatPathingRequestStandard>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestStandard };
	};
	static_assert(sizeof(CombatPathRequestStandard) == 0x8);

	/**
	 * A CombatPathRequest of the engine's. It adds no fields.
	 */
	class CombatPathRequestStraightPath :
		public CombatPathRequest<CombatPathingRequestStandard>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestStraightPath };
	};
	static_assert(sizeof(CombatPathRequestStraightPath) == 0x8);

	/**
	 * The base of what tells a combat path search that it has arrived.
	 */
	class CombatPathingGoalPolicy
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicy };

		// members
		CombatNavmeshSearch* search;  // 00 - set by Setup
	};
	static_assert(sizeof(CombatPathingGoalPolicy) == 0x8);

	/**
	 * A class of the engine's. It has no fields.
	 */
	class CombatPathingRequestBuilder
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingRequestBuilder };
	};
	static_assert(std::is_empty_v<CombatPathingRequestBuilder>);

	/**
	 * A CombatObject of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatPathingSearchArea :
		public CombatObject,                         // 00
		public CombatMathUtilities::ShapeCollection  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingSearchArea };
		static constexpr auto VTABLE{ VTABLE::CombatPathingSearchArea };

		// override (CombatObject)
		void GetObjectType() override;  // 02
		void Unk_03() override;         // 03
		void Unk_04() override;         // 04
	};
	static_assert(sizeof(CombatPathingSearchArea) == 0x160);

	/**
	 * The base of what a combat path search asks for the cost of a step. It has no fields.
	 */
	class CombatPathingSearchPolicy
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingSearchPolicy };
	};
	static_assert(std::is_empty_v<CombatPathingSearchPolicy>);

	/**
	 * A combat path to a place.
	 */
	class CombatPathDestinationLocation :
		public CombatPathDestination  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathDestinationLocation };

		// members
		BGSWorldLocation location;  // 00
		float            unk18;     // 18
	};
	static_assert(sizeof(CombatPathDestinationLocation) == 0x20);

	/**
	 * A combat path to one of several places.
	 */
	class CombatPathDestinationLocations :
		public CombatPathDestination  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathDestinationLocations };

		// members
		BSTArray<void*> locations;  // 00 - what an entry is isn't mapped
	};
	static_assert(sizeof(CombatPathDestinationLocations) == 0x18);

	/**
	 * A combat path without a destination. It has no fields.
	 */
	class CombatPathDestinationNone :
		public CombatPathDestination  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathDestinationNone };
	};
	static_assert(std::is_empty_v<CombatPathDestinationNone>);

	/**
	 * A CombatPathRequestStraightPath of the engine's. It adds no fields.
	 */
	class CombatPathRequestRotatePath :
		public CombatPathRequestStraightPath  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestRotatePath };
	};
	static_assert(sizeof(CombatPathRequestRotatePath) == 0x8);

	/**
	 * A request for a path to one of many goals, with a cost for each.
	 */
	class CombatPathRequestWeightedMultiGoal :
		public CombatPathRequestMultiGoal  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathRequestWeightedMultiGoal };

		// members
		BSTArray<float> costs;  // 08 - one for each goal
	};
	static_assert(sizeof(CombatPathRequestWeightedMultiGoal) == 0x20);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyAvoidThreat :
		public CombatPathingGoalPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyAvoidThreat };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(CombatPathingGoalPolicyAvoidThreat) == 0x10);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyFindCover :
		public CombatPathingGoalPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyFindCover };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(CombatPathingGoalPolicyFindCover) == 0x10);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyFindValidLocation :
		public CombatPathingGoalPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyFindValidLocation };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(CombatPathingGoalPolicyFindValidLocation) == 0x18);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyFlankDistant :
		public CombatPathingGoalPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyFlankDistant };

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(CombatPathingGoalPolicyFlankDistant) == 0x28);

	/**
	 * Ends a combat path search at a place.
	 */
	class CombatPathingGoalPolicyLocation :
		public CombatPathingGoalPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyLocation };

		// members
		BSFastNavmeshTriLocation goalLocation;  // 08 - where the search has to end; Setup takes it from the request
	};
	static_assert(sizeof(CombatPathingGoalPolicyLocation) == 0x28);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyRetreat :
		public CombatPathingGoalPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyRetreat };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(CombatPathingGoalPolicyRetreat) == 0x18);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicySearch :
		public CombatPathingGoalPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicySearch };

		// members
		std::uint8_t unk08[0x48];  // 08
	};
	static_assert(sizeof(CombatPathingGoalPolicySearch) == 0x50);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicySearchWander :
		public CombatPathingGoalPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicySearchWander };

		// members
		std::uint8_t unk08[0x28];  // 08
	};
	static_assert(sizeof(CombatPathingGoalPolicySearchWander) == 0x30);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyWithdraw :
		public CombatPathingGoalPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyWithdraw };

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(CombatPathingGoalPolicyWithdraw) == 0x28);

	/**
	 * The cost of a step of a combat path search for an actor of the request's kind.
	 */
	class CombatPathingSearchPolicyStandard :
		public CombatPathingSearchPolicy  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingSearchPolicyStandard };

		// members
		CombatNavmeshSearch*  search;      // 00
		CombatPathingRequest* request;     // 08
		bool                  unk10;       // 10
		bool                  largeActor;  // 11 - Actor::UsesLargeActorPathing
		bool                  walks;       // 12 - Actor::DoesWalk
		bool                  swims;       // 13 - Actor::FightsInWater
		bool                  unk14;       // 14
	};
	static_assert(sizeof(CombatPathingSearchPolicyStandard) == 0x18);

	/**
	 * A combat path to a reference. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatPathDestinationRef :
		public CombatPathDestinationLocation  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathDestinationRef };
		static constexpr auto VTABLE{ VTABLE::CombatPathDestinationRef };

		// add
		virtual void Unk_00();  // 00
		virtual void Unk_01();  // 01 - UpdateRef

		// members
		std::uint8_t unk28[0x10];  // 28
	};
	static_assert(sizeof(CombatPathDestinationRef) == 0x38);

	/**
	 * The goal of a combat path search for the behavior its name says. It adds no fields.
	 */
	class CombatPathingGoalPolicyCovered :
		public CombatPathingGoalPolicyFindCover  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyCovered };
	};
	static_assert(sizeof(CombatPathingGoalPolicyCovered) == 0x10);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyDistract :
		public CombatPathingGoalPolicyLocation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyDistract };

		// members
		std::uint8_t unk28[0x8];  // 28
	};
	static_assert(sizeof(CombatPathingGoalPolicyDistract) == 0x30);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyFindAttackLocation :
		public CombatPathingGoalPolicyLocation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyFindAttackLocation };

		// members
		std::uint8_t unk28[0x70];  // 28
	};
	static_assert(sizeof(CombatPathingGoalPolicyFindAttackLocation) == 0x98);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyFindFlankCover :
		public CombatPathingGoalPolicyFindCover  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyFindFlankCover };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(CombatPathingGoalPolicyFindFlankCover) == 0x18);

	/**
	 * The goal of a combat path search for the behavior its name says. It adds no fields.
	 */
	class CombatPathingGoalPolicyFlee :
		public CombatPathingGoalPolicyRetreat  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyFlee };
	};
	static_assert(sizeof(CombatPathingGoalPolicyFlee) == 0x18);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyInvestigateLocation :
		public CombatPathingGoalPolicyFindCover  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyInvestigateLocation };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(CombatPathingGoalPolicyInvestigateLocation) == 0x40);

	/**
	 * The goal of a combat path search for the behavior its name says. It adds no fields.
	 */
	class CombatPathingGoalPolicyMultiGoal :
		public CombatPathingGoalPolicyLocation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyMultiGoal };
	};
	static_assert(sizeof(CombatPathingGoalPolicyMultiGoal) == 0x28);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyReturnToCombatArea :
		public CombatPathingGoalPolicyLocation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyReturnToCombatArea };

		// members
		std::uint8_t unk28[0x18];  // 28
	};
	static_assert(sizeof(CombatPathingGoalPolicyReturnToCombatArea) == 0x40);

	/**
	 * Ends a combat path search at the request's destination. It adds no fields.
	 */
	class CombatPathingGoalPolicyStandard :
		public CombatPathingGoalPolicyLocation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyStandard };
	};
	static_assert(sizeof(CombatPathingGoalPolicyStandard) == 0x28);

	/**
	 * The cost of a step of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingSearchPolicyCharge :
		public CombatPathingSearchPolicyStandard  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingSearchPolicyCharge };

		// members
		std::uint8_t unk18[0x40];  // 18
	};
	static_assert(sizeof(CombatPathingSearchPolicyCharge) == 0x58);

	/**
	 * The cost of a step of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingSearchPolicyCovered :
		public CombatPathingSearchPolicyStandard  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingSearchPolicyCovered };

		// members
		std::uint8_t unk18[0x10];  // 18
	};
	static_assert(sizeof(CombatPathingSearchPolicyCovered) == 0x28);

	/**
	 * The cost of a step of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingSearchPolicyFlank :
		public CombatPathingSearchPolicyStandard  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingSearchPolicyFlank };

		// members
		std::uint8_t unk18[0x40];  // 18
	};
	static_assert(sizeof(CombatPathingSearchPolicyFlank) == 0x58);

	/**
	 * The cost of a step of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingSearchPolicyWithdraw :
		public CombatPathingSearchPolicyStandard  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingSearchPolicyWithdraw };

		// members
		std::uint8_t unk18[0x8];  // 18
	};
	static_assert(sizeof(CombatPathingSearchPolicyWithdraw) == 0x20);

	/**
	 * A combat path to an actor. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatPathDestinationActor :
		public CombatPathDestinationRef  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathDestinationActor };
		static constexpr auto VTABLE{ VTABLE::CombatPathDestinationActor };

		// members
		std::uint8_t unk38[0x8];  // 38
	};
	static_assert(sizeof(CombatPathDestinationActor) == 0x40);

	/**
	 * A combat path to one of several references. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatPathDestinationRefs :
		public CombatPathDestinationRef  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathDestinationRefs };
		static constexpr auto VTABLE{ VTABLE::CombatPathDestinationRefs };

		// members
		std::uint8_t unk38[0x18];  // 38
	};
	static_assert(sizeof(CombatPathDestinationRefs) == 0x50);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyFindTargetLocation :
		public CombatPathingGoalPolicyStandard  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyFindTargetLocation };

		// members
		std::uint8_t unk28[0x8];  // 28
	};
	static_assert(sizeof(CombatPathingGoalPolicyFindTargetLocation) == 0x30);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyFollow :
		public CombatPathingGoalPolicyStandard  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyFollow };

		// members
		std::uint8_t unk28[0x40];  // 28
	};
	static_assert(sizeof(CombatPathingGoalPolicyFollow) == 0x68);

	/**
	 * The cost of a step of a combat path search for the behavior its name says. It adds no fields.
	 */
	class CombatPathingSearchPolicyDistract :
		public CombatPathingSearchPolicyFlank  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingSearchPolicyDistract };
	};
	static_assert(sizeof(CombatPathingSearchPolicyDistract) == 0x58);

	/**
	 * A combat path that follows an actor. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatPathDestinationFollowActor :
		public CombatPathDestinationActor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathDestinationFollowActor };
		static constexpr auto VTABLE{ VTABLE::CombatPathDestinationFollowActor };

		// members
		std::uint8_t unk40[0x8];  // 40
	};
	static_assert(sizeof(CombatPathDestinationFollowActor) == 0x48);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyCharge :
		public CombatPathingGoalPolicyFindTargetLocation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyCharge };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(CombatPathingGoalPolicyCharge) == 0x38);

	/**
	 * The goal of a combat path search for the behavior its name says. Its fields are not mapped.
	 */
	class CombatPathingGoalPolicyFlank :
		public CombatPathingGoalPolicyFindTargetLocation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatPathingGoalPolicyFlank };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(CombatPathingGoalPolicyFlank) == 0x38);
}
