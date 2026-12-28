#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkSignal.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpConstraintId.h"

namespace RE
{
	class hknpSimulationThreadContext;
	class hknpSolverData;
	class hknpWorld;

	namespace hkBlockStreamBase
	{
		class Writer;
	}

	/**
	 * The second argument of an event signal's function. Cast it to the type that goes with the event's type.
	 */
	struct hknpEvent
	{
	public:
		// members
		std::uint16_t size;         // 00 - in bytes, a multiple of 16
		std::uint8_t  filterBits;   // 02
		std::uint8_t  primaryType;  // 03
		std::uint16_t eventType;    // 04 - a hknpEventType::Enum
	};
	static_assert(sizeof(hknpEvent) == 0x6);

	/**
	 * The first argument of an event signal's function. A step's events are queued by its threads and handed out by one:
	 * after the collide phase, before the solve and after it. The members past the world are null in the last of the three.
	 */
	struct hknpEventHandlerInput
	{
	public:
		// members
		hknpWorld*                   world;          // 00
		hknpSolverData*              solverData;     // 08
		hkBlockStreamBase::Writer*   writer;         // 10 - for constraints made in the handler
		hknpSimulationThreadContext* threadContext;  // 18
		std::uint32_t                bodyIndex;      // 20 - for a body's signal: which of the event's bodies that is, 0 or 1
	};
	static_assert(sizeof(hknpEventHandlerInput) == 0x28);

	/**
	 * What hknpWorld::GetEventSignal gives.
	 */
	using hknpEventSignal = hkSignal2<const hknpEventHandlerInput&, const hknpEvent&>;

	/**
	 * Two bodies got a contact manifold, or lost it. They may still be apart, by the look-ahead distance. Only raised for
	 * bodies with kRaiseManifoldStatusEvents.
	 */
	struct hknpManifoldStatusEvent :
		public hknpEvent  // 00
	{
	public:
		enum class Status : std::uint8_t
		{
			kCreated = 0,
			kDestroyed = 1
		};

		// members
		hknpBodyId    bodyIds[2];     // 08
		std::uint32_t shapeKeys[2];   // 10
		Status        status;         // 18
		void*         manifoldCache;  // 20 - nullptr when it is destroyed
		std::uint64_t pad28;          // 28
	};
	static_assert(sizeof(hknpManifoldStatusEvent) == 0x30);

	/**
	 * The contact points of two bodies in this step, before the solver. Only raised for bodies with
	 * kRaiseManifoldProcessedEvents.
	 */
	struct hknpManifoldProcessedEvent :
		public hknpEvent  // 00
	{
	public:
		// members
		hknpBodyId    bodyIds[2];     // 08
		std::uint32_t shapeKeys[2];   // 10
		bool          isNew;          // 18 - hknpManifold::unk93: the manifold did not exist in the step before
		std::uint8_t  unk19;          // 19
		void*         manifoldCache;  // 20
		std::uint64_t pad28;          // 28
		std::int32_t  numPoints;      // 30 - up to 4
		float         minDistance;    // 34 - the least of distances
		hkVector4f    normal;         // 40
		hkVector4f    weldNormal;     // 50 - hkcdManifold4's
		float         distances[4];   // 60 - per point, negative when the bodies overlap
		hkVector4f    positions[4];   // 70 - in Havok's units
	};
	static_assert(sizeof(hknpManifoldProcessedEvent) == 0xB0);

	/**
	 * Up to four contact points of two bodies, with one normal: what hknpContactImpulseEvent::CalculateContactPointPositions
	 * fills, and the end of hknpManifoldProcessedEvent.
	 */
	struct hkcdManifold4
	{
	public:
		// members
		std::int32_t  numPoints;     // 00 - up to 4
		float         minDistance;   // 04 - the least of distances
		std::uint64_t pad08;         // 08
		hkVector4f    normal;        // 10
		hkVector4f    weldNormal;    // 20
		float         distances[4];  // 30 - per point, negative when the bodies overlap
		hkVector4f    positions[4];  // 40 - in Havok's units
	};
	static_assert(sizeof(hkcdManifold4) == 0x80);

	/**
	 * The solver pushed two bodies apart. Only raised for bodies with kRaiseContactImpulseEvents. A keyframed body has it
	 * too: it is the game's own FOCollisionListener that ignores those.
	 */
	struct hknpContactImpulseEvent :
		public hknpEvent  // 00
	{
	public:
		enum class Status : std::uint8_t
		{
			kStarted = 1,
			kFinished = 2,   // without impulses; not raised unless the contact asks for it
			kContinued = 3,  // not raised unless the contact asks for it
			kNoCache = 4     // the contact has no cache, so nothing is known of the step before
		};

		/**
		 * The contact points of the event's manifold, from its cache and the bodies' motions now. Call it from the event's
		 * handler: the cache is gone after the step.
		 */
		void CalculateContactPointPositions(hknpWorld* a_world, hkcdManifold4* a_manifold) const
		{
			using func_t = decltype(&hknpContactImpulseEvent::CalculateContactPointPositions);
			static REL::Relocation<func_t> func{ REL::RelocationID(1415603, 2257618) };  // VR: tested
			return func(this, a_world, a_manifold);
		}

		/**
		 * When in the step the bodies touched: 0 to 1, or above 1 when they come no nearer than a_allowedPenetration (below 0 for an
		 * overlap). With hknpWorld::ReintegrateBody it takes a fast body back to the hit. For the event's handler, as above.
		 */
		[[nodiscard]] float CalculateToi(const hknpWorld* a_world, float a_allowedPenetration) const
		{
			using func_t = hkSimdFloat32* (*)(const hknpContactImpulseEvent*, hkSimdFloat32*, const hknpWorld*, const hkSimdFloat32&);
			static REL::Relocation<func_t> func{ REL::RelocationID(244845, 2257620) };  // VR: checked
			hkSimdFloat32                  toi;
			const hkSimdFloat32            allowed{ _mm_set1_ps(a_allowedPenetration) };
			return _mm_cvtss_f32(func(this, &toi, a_world, allowed)->real);
		}

		// members
		hknpBodyId    bodyIds[2];          // 08
		void*         manifoldCache;       // 10 - nullptr when it is gone
		std::uint8_t  manifoldIndex;       // 18 - in the cache, for solver type 1
		std::uint8_t  contactSolverType;   // 19 - the world's hknpContactSolverType::Enum
		std::uint8_t  pad1A[6];            // 1A
		Status        status;              // 20
		float         frictionFactor;      // 24 - the part of the friction the contact asked for that it got: 1 while it holds, less when it slides
		std::uint64_t pad28;               // 28
		float         contactImpulses[4];  // 30 - per contact point
	};
	static_assert(sizeof(hknpContactImpulseEvent) == 0x40);

	/**
	 * An impulse was cut to what the bodies allow. Only raised for bodies with kEnableImpulseClipping.
	 */
	struct hknpContactImpulseClippedEvent :
		public hknpEvent  // 00
	{
	public:
		// members
		hknpBodyId    bodyIds[2];            // 08
		void*         manifoldCache;         // 10
		std::uint8_t  manifoldIndex;         // 18
		std::uint8_t  contactSolverType;     // 19
		std::uint8_t  pad1A[6];              // 1A
		float         sumUnclippedImpulses;  // 20 - of all points, before the clipping
		std::uint32_t pad24[3];              // 24
	};
	static_assert(sizeof(hknpContactImpulseClippedEvent) == 0x30);

	/**
	 * A constraint was solved: raised after each step for one with kRaiseConstraintForceEvents.
	 */
	struct hknpConstraintForceEvent :
		public hknpEvent  // 00
	{
	public:
		// members
		hknpConstraintId constraintId;  // 08
		std::uint32_t    pad0C;         // 0C
	};
	static_assert(sizeof(hknpConstraintForceEvent) == 0x10);

	/**
	 * A constraint with a hknpBreakableConstraintData was pushed above its threshold. The engine keeps it: destroy it after
	 * the step, not in the handler.
	 */
	struct hknpConstraintForceExceededEvent :
		public hknpEvent  // 00
	{
	public:
		// members
		hknpConstraintId constraintId;  // 08
		std::uint32_t    pad0C;         // 0C
	};
	static_assert(sizeof(hknpConstraintForceExceededEvent) == 0x10);
}
