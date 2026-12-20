#pragma once

#include "RE/Havok/hkAabb.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkBlockStreamAllocator;
	class hknpBodyQualityLibrary;
	class hknpBroadPhaseConfig;
	class hknpCollisionFilter;
	class hknpMaterialLibrary;
	class hknpMotionPropertiesLibrary;
	class hknpShapeTagCodec;

	struct hknpBody;
	struct hknpConstraint;
	struct hknpMotion;

	struct hknpContactSolverType
	{
	public:
		enum class Enum
		{
			kStream = 0,
			kMX = 1,
			kTotal = 2
		};
	};
	static_assert(std::is_empty_v<hknpContactSolverType>);

	/**
	 * What a world is made from, and what hknpWorld::GetCinfo fills. The game owns every one it passes: this has the
	 * layout, not the constructor.
	 */
	struct hknpWorldCinfo
	{
	public:
		enum class SimulationType
		{
			kSingleThreaded = 0,
			kMultiThreaded = 1
		};

		enum class LeavingBroadPhaseBehavior
		{
			kDoNothing = 0,
			kRemoveBody = 1,
			kFreezeBody = 2
		};

		// members
		std::int32_t                                    bodyBufferCapacity;                    // 00
		hknpBody*                                       userBodyBuffer;                        // 08
		std::int32_t                                    motionBufferCapacity;                  // 10
		hknpMotion*                                     userMotionBuffer;                      // 18
		std::int32_t                                    constraintBufferCapacity;              // 20
		hknpConstraint*                                 userConstraintBuffer;                  // 28
		hkBlockStreamAllocator*                         persistentStreamAllocator;             // 30
		hkRefPtr<hknpMaterialLibrary>                   materialLibrary;                       // 38
		hkRefPtr<hknpMotionPropertiesLibrary>           motionPropertiesLibrary;               // 40
		hkRefPtr<hknpBodyQualityLibrary>                qualityLibrary;                        // 48
		hkEnum<SimulationType, std::uint8_t>            simulationType;                        // 50
		std::int32_t                                    numSplitterCells;                      // 54
		hkVector4f                                      gravity;                               // 60
		hkBool                                          enableContactCaching;                  // 70
		hkBool                                          mergeEventsBeforeDispatch;             // 71
		hkEnum<LeavingBroadPhaseBehavior, std::uint8_t> leavingBroadPhaseBehavior;             // 72
		hkAabb                                          broadPhaseAabb;                        // 80
		hkRefPtr<hknpBroadPhaseConfig>                  broadPhaseConfig;                      // A0
		hkRefPtr<hknpCollisionFilter>                   collisionFilter;                       // A8
		hkRefPtr<hknpShapeTagCodec>                     shapeTagCodec;                         // B0
		float                                           collisionTolerance;                    // B8
		float                                           relativeCollisionAccuracy;             // BC
		hkBool                                          enableWeldingForDefaultObjects;        // C0
		hkBool                                          enableWeldingForCriticalObjects;       // C1
		float                                           solverTau;                             // C4
		float                                           solverDamp;                            // C8
		std::int32_t                                    solverIterations;                      // CC
		std::int32_t                                    solverMicrosteps;                      // D0
		float                                           defaultSolverTimestep;                 // D4
		float                                           maxApproachSpeedForHighQualitySolver;  // D8
		hkBool                                          enableDeactivation;                    // DC
		hkBool                                          deleteCachesOnDeactivation;            // DD
		std::int32_t                                    largeIslandSize;                       // E0
		hkBool                                          enableSolverDynamicScheduling;         // E4
		hknpContactSolverType::Enum                     contactSolverType;                     // E8
		float                                           unitScale;                             // EC
		hkBool                                          applyUnitScaleToStaticConstants;       // F0
	};
	static_assert(sizeof(hknpWorldCinfo) == 0x100);
}
