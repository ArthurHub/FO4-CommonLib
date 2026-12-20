#pragma once

#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkSignal.h"
#include "RE/Havok/hknpBodyCinfo.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpConstraintId.h"

namespace RE
{
	class hknpBodyManager;
	class hknpConstraintManager;
	class hknpMotionManager;
	class hknpShape;
	class hknpSolverData;
	class hknpWorld;
	struct hknpConstraint;
	struct hknpConstraintCinfo;
	struct hknpMotionCinfo;
	struct hknpStepInput;

	/**
	 * What a world tells about itself: world->signals.bodyAdded.Subscribe(&OnBodyAdded). Contacts are events instead, see
	 * hknpWorld::GetEventSignal.
	 */
	class hknpWorldSignals
	{
	public:
		using WorldDestroyedSignal = hkSignal1<hknpWorld*>;
		using WorldShiftedSignal = hkSignal2<hknpWorld*, const hkVector4f&>;
		using BodyBufferFullSignal = hkSignal2<hknpWorld*, hknpBodyManager*>;
		using BodyBufferChangedSignal = hkSignal2<hknpWorld*, hknpBodyManager*>;
		using BodyCreatedSignal = hkSignal3<hknpWorld*, const hknpBodyCinfo*, hknpBodyId>;
		using BodyAddedSignal = hkSignal2<hknpWorld*, hknpBodyId>;
		using BodyRemovedSignal = hkSignal2<hknpWorld*, hknpBodyId>;
		using BodyDestroyedSignal = hkSignal2<hknpWorld*, hknpBodyId>;
		using MotionBufferFullSignal = hkSignal2<hknpWorld*, hknpMotionManager*>;
		using MotionBufferChangedSignal = hkSignal2<hknpWorld*, hknpMotionManager*>;
		using MotionCreatedSignal = hkSignal3<hknpWorld*, const hknpMotionCinfo*, hknpMotionId>;
		using MotionDestroyedSignal = hkSignal2<hknpWorld*, hknpMotionId>;
		using StaticBodyMovedSignal = hkSignal2<hknpWorld*, hknpBodyId>;
		using BodySwitchStaticDynamicSignal = hkSignal3<hknpWorld*, hknpBodyId, bool>;
		using BodyAttachToCompoundSignal = hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId>;
		using BodyDetachToCompoundSignal = hkSignal3<hknpWorld*, hknpBodyId, hknpMotionId>;
		using BodyShapeSetSignal = hkSignal3<hknpWorld*, hknpBodyId, hkRefPtr<const hknpShape>&>;
		using BodyChangedSignal = hkSignal2<hknpWorld*, hknpBodyId>;
		using ConstraintBufferFullSignal = hkSignal2<hknpWorld*, hknpConstraintManager*>;
		using ConstraintBufferChangedSignal = hkSignal2<hknpWorld*, hknpConstraintManager*>;
		using ConstraintCreatedSignal = hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId>;
		using ConstraintDestroyedSignal = hkSignal2<hknpWorld*, hknpConstraintId>;
		using ConstraintEnabledSignal = hkSignal2<hknpWorld*, hknpConstraintId>;
		using ConstraintDisabledSignal = hkSignal2<hknpWorld*, hknpConstraintId>;
		using ImmediateConstraintAddedSignal = hkSignal2<hknpWorld*, hknpConstraint*>;
		using PreCollideSignal = hkSignal2<hknpWorld*, const hknpStepInput&>;
		using PostCollideSignal = hkSignal2<hknpWorld*, hknpSolverData*>;
		using PreSolveSignal = hkSignal2<hknpWorld*, hknpSolverData*>;
		using PostSolveSignal = hkSignal1<hknpWorld*>;

		// members
		WorldDestroyedSignal           worldDestroyed;            // 00
		WorldShiftedSignal             worldShifted;              // 08
		BodyBufferFullSignal           bodyBufferFull;            // 10
		BodyBufferChangedSignal        bodyBufferChanged;         // 18
		BodyCreatedSignal              bodyCreated;               // 20
		BodyAddedSignal                bodyAdded;                 // 28
		BodyRemovedSignal              bodyRemoved;               // 30
		BodyDestroyedSignal            bodyDestroyed;             // 38
		MotionBufferFullSignal         motionBufferFull;          // 40
		MotionBufferChangedSignal      motionBufferChanged;       // 48
		MotionCreatedSignal            motionCreated;             // 50
		MotionDestroyedSignal          motionDestroyed;           // 58
		StaticBodyMovedSignal          staticBodyMoved;           // 60
		BodySwitchStaticDynamicSignal  bodySwitchStaticDynamic;   // 68
		BodyAttachToCompoundSignal     bodyAttached;              // 70
		BodyDetachToCompoundSignal     bodyDetached;              // 78
		BodyShapeSetSignal             bodyShapeChanged;          // 80
		BodyChangedSignal              bodyChanged;               // 88 - its velocity, flags, filter, motion or shape
		ConstraintBufferFullSignal     constraintBufferFull;      // 90
		ConstraintBufferChangedSignal  constraintBufferChanged;   // 98
		ConstraintCreatedSignal        constraintCreated;         // A0
		ConstraintDestroyedSignal      constraintDestroyed;       // A8
		ConstraintEnabledSignal        constraintEnabled;         // B0
		ConstraintDisabledSignal       constraintDisabled;        // B8
		ImmediateConstraintAddedSignal immediateConstraintAdded;  // C0
		PreCollideSignal               preCollide;                // C8
		PostCollideSignal              postCollide;               // D0
		PreSolveSignal                 preSolve;                  // D8
		PostSolveSignal                postSolve;                 // E0
	};
	static_assert(sizeof(hknpWorldSignals) == 0xE8);
}
