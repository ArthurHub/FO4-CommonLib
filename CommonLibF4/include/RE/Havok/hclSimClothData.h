#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix4.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hclAction;
	class hclCollidable;
	class hclConstraintSet;
	class hclSimClothPose;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hclSimClothData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimClothData };
		static constexpr auto VTABLE{ VTABLE::hclSimClothData };

		struct CollidablePinchingData
		{
		public:
			// members
			hkBool      pinchDetectionEnabled;   // 00
			std::int8_t pinchDetectionPriority;  // 01
			float       pinchDetectionRadius;    // 04
		};
		static_assert(sizeof(CollidablePinchingData) == 0x8);

		struct ParticleData
		{
		public:
			// members
			float mass;      // 00
			float invMass;   // 04
			float radius;    // 08
			float friction;  // 0C
		};
		static_assert(sizeof(ParticleData) == 0x10);

		struct LandscapeCollisionData
		{
		public:
			// members
			float       landscapeRadius;                // 00
			hkBool      enableStuckParticleDetection;   // 04
			float       stuckParticlesStretchFactorSq;  // 08
			hkBool      pinchDetectionEnabled;          // 0C
			std::int8_t pinchDetectionPriority;         // 0D
			float       pinchDetectionRadius;           // 10
		};
		static_assert(sizeof(LandscapeCollisionData) == 0x14);

		struct OverridableSimulationInfo
		{
		public:
			// members
			hkVector4f    gravity;                    // 00
			float         globalDampingPerSecond;     // 10
			float         collisionTolerance;         // 14
			std::uint32_t subSteps;                   // 18
			hkBool        pinchDetectionEnabled;      // 1C
			hkBool        landscapeCollisionEnabled;  // 1D
			hkBool        transferMotionEnabled;      // 1E
		};
		static_assert(sizeof(OverridableSimulationInfo) == 0x20);

		struct CollidableTransformMap
		{
		public:
			// members
			std::int32_t           transformSetIndex;  // 00 - default -1
			hkArray<std::uint32_t> transformIndices;   // 08
			hkArray<hkMatrix4f>    offsets;            // 18
		};
		static_assert(sizeof(CollidableTransformMap) == 0x28);

		struct TransferMotionData
		{
		public:
			// members
			std::uint32_t transformSetIndex;          // 00
			std::uint32_t transformIndex;             // 04
			hkBool        transferTranslationMotion;  // 08
			float         minTranslationSpeed;        // 0C
			float         maxTranslationSpeed;        // 10
			float         minTranslationBlend;        // 14
			float         maxTranslationBlend;        // 18
			hkBool        transferRotationMotion;     // 1C
			float         minRotationSpeed;           // 20
			float         maxRotationSpeed;           // 24
			float         minRotationBlend;           // 28
			float         maxRotationBlend;           // 2C
		};
		static_assert(sizeof(TransferMotionData) == 0x30);

		// members
		OverridableSimulationInfo       simulationInfo;                         // 10
		hkStringPtr                     name;                                   // 30
		hkArray<ParticleData>           particleDatas;                          // 38
		hkArray<std::uint16_t>          fixedParticles;                         // 48
		hkArray<std::uint16_t>          triangleIndices;                        // 58
		hkArray<std::uint8_t>           triangleFlips;                          // 68
		float                           totalMass;                              // 78
		CollidableTransformMap          collidableTransformMap;                 // 80
		hkArray<hclCollidable*>         perInstanceCollidables;                 // A8
		hkArray<hclConstraintSet*>      staticConstraintSets;                   // B8
		hkArray<hclConstraintSet*>      antiPinchConstraintSets;                // C8
		hkArray<hclSimClothPose*>       simClothPoses;                          // D8
		hkArray<hclAction*>             actions;                                // E8
		hkArray<std::uint32_t>          staticCollisionMasks;                   // F8
		hkArray<hkBool>                 perParticlePinchDetectionEnabledFlags;  // 108
		hkArray<CollidablePinchingData> collidablePinchingDatas;                // 118
		std::uint16_t                   minPinchedParticleIndex;                // 128
		std::uint16_t                   maxPinchedParticleIndex;                // 12A
		std::uint32_t                   maxCollisionPairs;                      // 12C
		float                           maxParticleRadius;                      // 130
		LandscapeCollisionData          landscapeCollisionData;                 // 134
		std::uint32_t                   numLandscapeCollidableParticles;        // 148
		hkBool                          doNormals;                              // 14C
		TransferMotionData              transferMotionData;                     // 150
	};
	static_assert(sizeof(hclSimClothData) == 0x180);
}
