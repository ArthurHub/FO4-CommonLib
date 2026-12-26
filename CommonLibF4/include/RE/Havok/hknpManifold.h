#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkSimdFloat.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpBodyId.h"
#include "RE/Havok/hknpCollisionFlags.h"
#include "RE/Havok/hknpEvents.h"

namespace RE
{
	class hkBlockStreamAllocator;
	class hkIntSpaceUtil;
	class hknpShape;
	class hknpSimulationContext;
	class hknpSpaceSplitter;
	struct hknpBody;
	struct hknpBodyQuality;
	struct hknpMaterial;
	struct hknpMotion;
	struct hknpSolverInfo;

	/**
	 * One of the two bodies of a pair in the narrow phase: what a hknpModifier's callbacks get as A and B.
	 */
	struct hknpCdBody
	{
	public:
		// members
		hknpBody*              body;        // 00
		const hknpBodyQuality* quality;     // 08
		hknpMotion*            motion;      // 10
		const hknpShape*       childShape;  // 18 - nullptr when the collision is with the body's whole shape
		const hknpMaterial*    material;    // 20
		std::uint32_t          shapeKey;    // 28 - 0xFFFFFFFF for the whole shape
		std::uint32_t          pad2C;       // 2C
		const hknpShape*       rootShape;   // 30 - the body's whole shape
		const void*            transform;   // 38 - a hkTransformf: the body's, that the collision is computed with
	};
	static_assert(sizeof(hknpCdBody) == 0x40);

	/**
	 * What the callbacks of a pair share: the second argument of a hknpModifier's manifold callbacks.
	 */
	struct alignas(0x10) hknpModifierSharedData
	{
	public:
		// members
		hkBlockStreamBase::Stream* lastFrameContactData;  // 00 - the world's; nullptr without contact caching
		hknpSpaceSplitter*         spaceSplitter;         // 08
		std::uint64_t              unk10;                 // 10
		const hknpSolverInfo*      solverInfo;            // 18
		hkSimdFloat32              collisionTolerance;    // 20
	};
	static_assert(offsetof(hknpModifierSharedData, collisionTolerance) == 0x20);

	/**
	 * What the narrow phase keeps of two bodies in contact from step to step. Its contact points and the modifiers'
	 * properties follow it, so its size varies: use it by pointer.
	 */
	struct hknpManifoldCollisionCache
	{
	public:
		/**
		 * Mixes the friction and the restitution of two materials by their policies into the cache, where the contact solver's
		 * set-up reads them. The caches of touching bodies don't follow a material's change: this is what has to run again.
		 */
		void SetFrictionAndRestitution(const hknpMaterial& a_materialA, const hknpMaterial& a_materialB)
		{
			using func_t = decltype(&hknpManifoldCollisionCache::SetFrictionAndRestitution);
			static REL::Relocation<func_t> func{ REL::RelocationID(1352929, 2261651) };  // VR: checked
			return func(this, a_materialA, a_materialB);
		}

		// members
		hknpBodyId         bodyIds[2];           // 00
		std::uint8_t       type;                 // 08
		std::uint8_t       sizeDiv16;            // 09
		std::uint8_t       unk0A;                // 0A
		std::uint8_t       pointsOffsetDiv16;    // 0B
		std::uint16_t      lookAgainDistance;    // 0C - how far the bodies may move before the pair is looked at again
		std::uint16_t      manifoldFlags;        // 0E - bit 0, set by a created callback, drops the manifold
		std::uint8_t       unk10[0x5];           // 10
		std::uint8_t       propertyMask;         // 15
		std::uint16_t      unk16;                // 16
		std::uint32_t      propertyOffsets;      // 18 - 4 bits each, by 4 bytes: where the properties end, then where each of propertyMask starts. RETYPED: was std::uint8_t[0xB]
		std::uint32_t      pad1C;                // 1C
		hkHalf             unk20;                // 20 - 1 from the engine
		std::uint8_t       pad22;                // 22
		std::uint8_t       eventState;           // 23 - which events were raised for the pair
		hknpCollisionFlags flags;                // 24 - both bodies', materials' and motion properties', or-ed
		std::uint32_t      jacobianBlock[2];     // 28 - a hkBlockStreamBase::Block*, where the contact jacobian of its last step is; the block may be gone
		std::uint16_t      jacobianOffset;       // 30 - in the block; 0 without one
		hkHalf             dynamicFriction;      // 32
		hkHalf             staticFrictionExtra;  // 34 - what the static friction has above the dynamic one
		hkHalf             restitution;          // 36
		std::uint8_t       unk38[0x3];           // 38
		std::uint8_t       numPoints;            // 3B
	};
	static_assert(sizeof(hknpManifoldCollisionCache) == 0x3C);
	static_assert(offsetof(hknpManifoldCollisionCache, dynamicFriction) == 0x32);
	static_assert(offsetof(hknpManifoldCollisionCache, numPoints) == 0x3B);

	/**
	 * The contact points of a pair in this step, before the solver: what a hknpModifier's process callback may change.
	 */
	struct hknpManifold
	{
	public:
		// members
		hkcdManifold4               points;            // 00
		hkVector4f                  closestPointA;     // 80 - on A, in the world; w is the distance between the shapes
		bool                        isTrigger;         // 90 - set by hknpTriggerModifier
		std::uint8_t                unk91;             // 91
		bool                        isNew;             // 92 - the manifold did not exist in the step before
		std::uint8_t                unk93;             // 93 - as isNew where the engine makes both
		std::int32_t                numFaceVerticesB;  // 94 - 3 or 4 when B's shape is a mesh's triangle or quad, else 0
		const hknpMaterial*         materialB;         // 98
		std::uint32_t               shapeKeyA;         // A0
		std::uint32_t               shapeKeyB;         // A4
		hknpManifoldCollisionCache* collisionCache;    // A8
		hknpManifoldCollisionCache* storedCache;       // B0 - the same cache where it is stored
		std::uint64_t               padB8;             // B8
		hkVector4f                  unkC0;             // C0 - zero from the engine
		hkVector4f                  unkD0;             // D0 - zero from the engine
		hkVector4f                  massFactorA;       // E0 - on the inverse inertia (x, y, z) and inverse mass (w), 1 from the engine; hknpMassChangerModifier writes them
		hkVector4f                  massFactorB;       // F0
	};
	static_assert(sizeof(hknpManifold) == 0x100);
	static_assert(offsetof(hknpManifold, collisionCache) == 0xA8);
	static_assert(offsetof(hknpManifold, massFactorA) == 0xE0);

	/**
	 * What every thread of a narrow phase reads: the modifiers' shared data is its start.
	 */
	struct hknpInternalCollideSharedData :
		public hknpModifierSharedData  // 00
	{
	public:
		// members
		const hknpBody*         bodies;               // 30
		const hknpMotion*       motions;              // 38
		const hkIntSpaceUtil*   intSpaceUtil;         // 40
		std::uint64_t           unk48[4];             // 48
		std::uint32_t           bodyFlagMasks[2];     // 68 - all bits for the pairs that existed, 0 for new ones
		const hknpBodyQuality*  qualities;            // 70
		std::int32_t            numQualities;         // 78
		std::uint32_t           pad7C;                // 7C
		const hknpMaterial*     materials;            // 80
		std::int32_t            numMaterials;         // 88
		std::uint32_t           pad8C;                // 8C
		hkBlockStreamAllocator* persistentAllocator;  // 90
		hkBlockStreamAllocator* stepLocalAllocator;   // 98
		hknpSimulationContext*  simulationContext;    // A0
		std::uint64_t           unkA8;                // A8
	};
	static_assert(sizeof(hknpInternalCollideSharedData) == 0xB0);
}
