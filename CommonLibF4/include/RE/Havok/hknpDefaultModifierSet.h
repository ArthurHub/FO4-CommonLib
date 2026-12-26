#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hknpCollisionDetector.h"
#include "RE/Havok/hknpModifier.h"
#include "RE/Havok/hknpWeldingModifier.h"

namespace RE
{
	/**
	 * Havok's own modifiers and collision detectors, which each world adds to its modifier manager:
	 * hknpWorld::defaultModifierSet.
	 */
	class __declspec(novtable) hknpDefaultModifierSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDefaultModifierSet };
		static constexpr auto VTABLE{ VTABLE::hknpDefaultModifierSet };

		// members
		hknpManifoldEventCreator                 manifoldEventCreator;                 // 10
		hknpContactImpulseEventCreator           contactImpulseEventCreator;           // 18
		hknpContactImpulseClippedEventCreator    contactImpulseClippedEventCreator;    // 20
		hknpConstraintForceEventCreator          constraintForceEventCreator;          // 28
		hknpConstraintForceExceededEventCreator  constraintForceExceededEventCreator;  // 30
		hknpNeighborWeldingModifier              neighborWeldingModifier;              // 38
		hknpMotionWeldingModifier                motionWeldingModifier;                // 40
		hknpTriangleWeldingModifier              triangleWeldingModifier;              // 48
		hknpRestitutionModifier                  restitutionModifier;                  // 50
		hknpSoftContactModifier                  softContactModifier;                  // 58
		hknpTriggerModifier                      triggerModifier;                      // 60
		hknpSurfaceVelocityModifier              surfaceVelocityModifier;              // 68
		hknpMassChangerModifier                  massChangerModifier;                  // 70
		hknpShapeKeyArrayCacheCdDetector         shapeKeyArrayCacheDetector;           // 78
		hknpSetShapeKeyACdDetector               setShapeKeyADetector;                 // 88
		hknpConvexConvexCollisionDetector        convexConvexDetector;                 // 98
		hknpConvexCompositeCollisionDetector     convexCompositeDetector;              // A8
		hknpCompositeCompositeCollisionDetector  compositeCompositeDetector;           // B8
		hknpSignedDistanceFieldCollisionDetector signedDistanceFieldDetector;          // C8
		hknpTriggerCollisionDetector             triggerDetector;                      // D8
	};
	static_assert(sizeof(hknpDefaultModifierSet) == 0xE8);
}
