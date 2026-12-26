#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hclConstraintSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclConstraintSet };

		enum class MaxConstraintSetSize : std::int32_t
		{
			kSize = 128
		};

		// add
		virtual void CreateInstanceData();    // 04 - PDB: hclAntiPinchConstraintSet::createInstanceData(hclSimClothInstance*)
		virtual void Unk_05();                // 05
		virtual void Unk_06();                // 06
		virtual void GetBufferUsage();        // 07 - PDB: hclAntiPinchConstraintSet::getBufferUsage(hclBufferUsageTracker&)
		virtual void GetTransformSetUsage();  // 08 - PDB: hclBonePlanesConstraintSet::getTransformSetUsage(hclTransformSetUsageTracker&)
		virtual void Apply();                 // 09 - PDB: hclAntiPinchConstraintSet::apply(hclSimClothInstance*,hclClothInstance*,int,float,bool)

		// members
		hkStringPtr   name;  // 10
		std::uint32_t type;  // 18
	};
	static_assert(sizeof(hclConstraintSet) == 0x20);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclAntiPinchConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclAntiPinchConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclAntiPinchConstraintSet };

		struct PerParticle
		{
		public:
			// members
			std::uint16_t particleIndex;    // 00
			std::uint16_t referenceVertex;  // 02
		};
		static_assert(sizeof(PerParticle) == 0x4);

		// members
		hkArray<PerParticle> perParticleData;         // 20
		float                toAnimPeriod;            // 30
		float                toSimPeriod;             // 34
		float                toSimMaxDistance;        // 38
		std::uint32_t        referenceMeshBufferIdx;  // 3C
	};
	static_assert(sizeof(hclAntiPinchConstraintSet) == 0x40);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclBendLinkConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBendLinkConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclBendLinkConstraintSet };

		struct Link
		{
		public:
			// members
			std::uint16_t particleA;         // 00
			std::uint16_t particleB;         // 02
			float         bendMinLength;     // 04
			float         stretchMaxLength;  // 08
			float         bendStiffness;     // 0C
			float         stretchStiffness;  // 10
		};
		static_assert(sizeof(Link) == 0x14);

		// members
		hkArray<Link> links;  // 20
	};
	static_assert(sizeof(hclBendLinkConstraintSet) == 0x30);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclBendLinkConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBendLinkConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclBendLinkConstraintSetMx };

		struct Single
		{
		public:
			// members
			float         bendMinLength;     // 00
			float         stretchMaxLength;  // 04
			float         stretchStiffness;  // 08
			float         bendStiffness;     // 0C
			float         invMassA;          // 10
			float         invMassB;          // 14
			std::uint16_t particleA;         // 18
			std::uint16_t particleB;         // 1A
		};
		static_assert(sizeof(Single) == 0x1C);

		struct Batch
		{
		public:
			// members
			float         bendMinLengths[16];      // 000
			float         stretchMaxLengths[16];   // 040
			float         stretchStiffnesses[16];  // 080
			float         bendStiffnesses[16];     // 0C0
			float         invMassesA[16];          // 100
			float         invMassesB[16];          // 140
			std::uint16_t particlesA[16];          // 180
			std::uint16_t particlesB[16];          // 1A0
		};
		static_assert(sizeof(Batch) == 0x1C0);

		// members
		hkArray<Batch>  batches;  // 20
		hkArray<Single> singles;  // 30
	};
	static_assert(sizeof(hclBendLinkConstraintSetMx) == 0x40);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclBendStiffnessConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBendStiffnessConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclBendStiffnessConstraintSet };

		struct Link
		{
		public:
			// members
			float         weightA;        // 00
			float         weightB;        // 04
			float         weightC;        // 08
			float         weightD;        // 0C
			float         bendStiffness;  // 10
			float         restCurvature;  // 14
			std::uint16_t particleA;      // 18
			std::uint16_t particleB;      // 1A
			std::uint16_t particleC;      // 1C
			std::uint16_t particleD;      // 1E
		};
		static_assert(sizeof(Link) == 0x20);

		// members
		hkArray<Link> links;              // 20
		hkBool        useRestPoseConfig;  // 30
	};
	static_assert(sizeof(hclBendStiffnessConstraintSet) == 0x38);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclBendStiffnessConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBendStiffnessConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclBendStiffnessConstraintSetMx };

		struct Single
		{
		public:
			// members
			float         weightA;        // 00
			float         weightB;        // 04
			float         weightC;        // 08
			float         weightD;        // 0C
			float         bendStiffness;  // 10
			float         restCurvature;  // 14
			float         invMassA;       // 18
			float         invMassB;       // 1C
			float         invMassC;       // 20
			float         invMassD;       // 24
			std::uint16_t particleA;      // 28
			std::uint16_t particleB;      // 2A
			std::uint16_t particleC;      // 2C
			std::uint16_t particleD;      // 2E
		};
		static_assert(sizeof(Single) == 0x30);

		struct Batch
		{
		public:
			// members
			float         weightsA[16];         // 000
			float         weightsB[16];         // 040
			float         weightsC[16];         // 080
			float         weightsD[16];         // 0C0
			float         bendStiffnesses[16];  // 100
			float         restCurvatures[16];   // 140
			float         invMassesA[16];       // 180
			float         invMassesB[16];       // 1C0
			float         invMassesC[16];       // 200
			float         invMassesD[16];       // 240
			std::uint16_t particlesA[16];       // 280
			std::uint16_t particlesB[16];       // 2A0
			std::uint16_t particlesC[16];       // 2C0
			std::uint16_t particlesD[16];       // 2E0
		};
		static_assert(sizeof(Batch) == 0x300);

		// members
		hkArray<Batch>  batches;            // 20
		hkArray<Single> singles;            // 30
		hkBool          useRestPoseConfig;  // 40
	};
	static_assert(sizeof(hclBendStiffnessConstraintSetMx) == 0x48);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclBonePlanesConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBonePlanesConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclBonePlanesConstraintSet };

		struct BonePlane
		{
		public:
			// members
			hkVector4f    planeEquationBone;  // 00
			std::uint16_t particleIndex;      // 10
			std::uint16_t transformIndex;     // 12
			float         stiffness;          // 14
		};
		static_assert(sizeof(BonePlane) == 0x20);

		// members
		hkArray<BonePlane> bonePlanes;         // 20
		std::uint32_t      transformSetIndex;  // 30
	};
	static_assert(sizeof(hclBonePlanesConstraintSet) == 0x38);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclCompressibleLinkConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCompressibleLinkConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclCompressibleLinkConstraintSet };

		struct Link
		{
		public:
			// members
			std::uint16_t particleA;          // 00
			std::uint16_t particleB;          // 02
			float         restLength;         // 04
			float         compressionLength;  // 08
			float         stiffness;          // 0C
		};
		static_assert(sizeof(Link) == 0x10);

		// members
		hkArray<Link> links;  // 20
	};
	static_assert(sizeof(hclCompressibleLinkConstraintSet) == 0x30);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclCompressibleLinkConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCompressibleLinkConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclCompressibleLinkConstraintSetMx };

		struct Single
		{
		public:
			// members
			float         restLength;         // 00
			float         compressionLength;  // 04
			float         stiffnessA;         // 08
			float         stiffnessB;         // 0C
			std::uint16_t particleA;          // 10
			std::uint16_t particleB;          // 12
		};
		static_assert(sizeof(Single) == 0x14);

		struct Batch
		{
		public:
			// members
			float         restLengths[16];         // 000
			float         compressionLengths[16];  // 040
			float         stiffnessesA[16];        // 080
			float         stiffnessesB[16];        // 0C0
			std::uint16_t particlesA[16];          // 100
			std::uint16_t particlesB[16];          // 120
		};
		static_assert(sizeof(Batch) == 0x140);

		// members
		hkArray<Batch>  batches;  // 20
		hkArray<Single> singles;  // 30
	};
	static_assert(sizeof(hclCompressibleLinkConstraintSetMx) == 0x40);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclLocalRangeConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclLocalRangeConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclLocalRangeConstraintSet };

		enum class ShapeType : std::uint32_t
		{
			kSphere = 0,
			kCylinder = 1
		};

		enum class ForceUpgrade6 : std::int32_t
		{
			kHclForceUpgrade6 = 0
		};

		struct LocalConstraint
		{
		public:
			// members
			std::uint16_t particleIndex;      // 00
			std::uint16_t referenceVertex;    // 02
			float         maximumDistance;    // 04
			float         maxNormalDistance;  // 08
			float         minNormalDistance;  // 0C
		};
		static_assert(sizeof(LocalConstraint) == 0x10);

		// members
		hkArray<LocalConstraint>         localConstraints;        // 20
		std::uint32_t                    referenceMeshBufferIdx;  // 30
		float                            stiffness;               // 34
		hkEnum<ShapeType, std::uint32_t> shapeType;               // 38
		hkBool                           applyNormalComponent;    // 3C
	};
	static_assert(sizeof(hclLocalRangeConstraintSet) == 0x40);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclStandardLinkConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStandardLinkConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclStandardLinkConstraintSet };

		struct Link
		{
		public:
			// members
			std::uint16_t particleA;   // 00
			std::uint16_t particleB;   // 02
			float         restLength;  // 04
			float         stiffness;   // 08
		};
		static_assert(sizeof(Link) == 0xC);

		// members
		hkArray<Link> links;  // 20
	};
	static_assert(sizeof(hclStandardLinkConstraintSet) == 0x30);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclStandardLinkConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStandardLinkConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclStandardLinkConstraintSetMx };

		struct Single
		{
		public:
			// members
			float         restLength;  // 00
			float         stiffnessA;  // 04
			float         stiffnessB;  // 08
			std::uint16_t particleA;   // 0C
			std::uint16_t particleB;   // 0E
		};
		static_assert(sizeof(Single) == 0x10);

		struct Batch
		{
		public:
			// members
			float         restLengths[16];   // 00
			float         stiffnessesA[16];  // 40
			float         stiffnessesB[16];  // 80
			std::uint16_t particlesA[16];    // C0
			std::uint16_t particlesB[16];    // E0
		};
		static_assert(sizeof(Batch) == 0x100);

		// members
		hkArray<Batch>  batches;  // 20
		hkArray<Single> singles;  // 30
	};
	static_assert(sizeof(hclStandardLinkConstraintSetMx) == 0x40);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclStretchLinkConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStretchLinkConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclStretchLinkConstraintSet };

		struct Link
		{
		public:
			// members
			std::uint16_t particleA;   // 00
			std::uint16_t particleB;   // 02
			float         restLength;  // 04
			float         stiffness;   // 08
		};
		static_assert(sizeof(Link) == 0xC);

		// members
		hkArray<Link> links;  // 20
	};
	static_assert(sizeof(hclStretchLinkConstraintSet) == 0x30);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclStretchLinkConstraintSetMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStretchLinkConstraintSetMx };
		static constexpr auto VTABLE{ VTABLE::hclStretchLinkConstraintSetMx };

		struct Single
		{
		public:
			// members
			float         restLength;  // 00
			float         stiffness;   // 04
			std::uint32_t particleA;   // 08
			std::uint32_t particleB;   // 0C
		};
		static_assert(sizeof(Single) == 0x10);

		struct Batch
		{
		public:
			// members
			float         restLengths[16];  // 00
			float         stiffnesses[16];  // 40
			std::uint16_t particlesA[16];   // 80
			std::uint16_t particlesB[16];   // A0
		};
		static_assert(sizeof(Batch) == 0xC0);

		// members
		hkArray<Batch>  batches;  // 20
		hkArray<Single> singles;  // 30
	};
	static_assert(sizeof(hclStretchLinkConstraintSetMx) == 0x40);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclTransitionConstraintSet :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclTransitionConstraintSet };
		static constexpr auto VTABLE{ VTABLE::hclTransitionConstraintSet };

		struct PerParticle
		{
		public:
			// members
			std::uint16_t particleIndex;     // 00
			std::uint16_t referenceVertex;   // 02
			float         toAnimDelay;       // 04
			float         toSimDelay;        // 08
			float         toSimMaxDistance;  // 0C
		};
		static_assert(sizeof(PerParticle) == 0x10);

		// members
		hkArray<PerParticle> perParticleData;         // 20
		float                toAnimPeriod;            // 30
		float                toAnimPlusDelayPeriod;   // 34
		float                toSimPeriod;             // 38
		float                toSimPlusDelayPeriod;    // 3C
		std::uint32_t        referenceMeshBufferIdx;  // 40
	};
	static_assert(sizeof(hclTransitionConstraintSet) == 0x48);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclVolumeConstraint :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclVolumeConstraint };
		static constexpr auto VTABLE{ VTABLE::hclVolumeConstraint };

		struct ApplyData
		{
		public:
			// members
			hkVector4f    frameVector;    // 00
			std::uint16_t particleIndex;  // 10
			float         stiffness;      // 14
		};
		static_assert(sizeof(ApplyData) == 0x20);

		struct FrameData
		{
		public:
			// members
			hkVector4f    frameVector;    // 00
			std::uint16_t particleIndex;  // 10
			float         weight;         // 14
		};
		static_assert(sizeof(FrameData) == 0x20);

		// members
		hkArray<FrameData> frameDatas;  // 20
		hkArray<ApplyData> applyDatas;  // 30
	};
	static_assert(sizeof(hclVolumeConstraint) == 0x40);

	/**
	 * A hclConstraintSet of the engine's.
	 */
	class __declspec(novtable) hclVolumeConstraintMx :
		public hclConstraintSet  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclVolumeConstraintMx };
		static constexpr auto VTABLE{ VTABLE::hclVolumeConstraintMx };

		struct ApplySingleData
		{
		public:
			// members
			hkVector4f    frameVector;    // 00
			std::uint16_t particleIndex;  // 10
			float         stiffness;      // 14
		};
		static_assert(sizeof(ApplySingleData) == 0x20);

		struct FrameSingleData
		{
		public:
			// members
			hkVector4f    frameVector;    // 00
			std::uint16_t particleIndex;  // 10
			float         weight;         // 14
		};
		static_assert(sizeof(FrameSingleData) == 0x20);

		struct ApplyBatchData
		{
		public:
			// members
			hkVector4f    frameVector[16];    // 000
			std::uint16_t particleIndex[16];  // 100
			float         stiffness[16];      // 120
		};
		static_assert(sizeof(ApplyBatchData) == 0x160);

		struct FrameBatchData
		{
		public:
			// members
			hkVector4f    frameVector[16];    // 000
			std::uint16_t particleIndex[16];  // 100
			float         weight[16];         // 120
		};
		static_assert(sizeof(FrameBatchData) == 0x160);

		// members
		hkArray<FrameBatchData>  frameBatchDatas;   // 20
		hkArray<FrameSingleData> frameSingleDatas;  // 30
		hkArray<ApplyBatchData>  applyBatchDatas;   // 40
		hkArray<ApplySingleData> applySingleDatas;  // 50
	};
	static_assert(sizeof(hclVolumeConstraintMx) == 0x60);
}
