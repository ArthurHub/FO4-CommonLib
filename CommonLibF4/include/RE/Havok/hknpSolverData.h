#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseObject.h"
#include "RE/Havok/hkBlockStream.h"

namespace RE
{
	class hkBlockStreamAllocator;
	class hkIntSpaceUtil;
	class hknpSimulationContext;
	class hknpSolverSumVelocity;
	class hknpSolverVelocity;
	class hknpSpaceSplitter;
	class hkThreadLocalBlockStreamAllocator;
	struct hknpBody;
	struct hknpBodyQuality;
	struct hknpConstraint;
	struct hknpDeactivationState;
	struct hknpMotion;
	struct hknpMotionProperties;
	struct hknpSolverInfo;

	/**
	 * The jacobians of one cell, or of one pair of cells, that the solver works off in one go.
	 */
	struct hknpCsJacRange :
		public hkBlockStreamBase::LinkedRange  // 00
	{
	public:
		// members
		std::uint8_t             solverType;  // 20 - hknpModifierManager::constraintSolvers' index
		std::uint8_t             pad21[0xF];  // 21
		hkBlockStreamBase::Range temps;       // 30 - the impulses kept from one iteration to the next
	};
	static_assert(sizeof(hknpCsJacRange) == 0x40);

	/**
	 * The contact jacobians of a cell.
	 */
	struct hknpCsContactJacRange :
		public hknpCsJacRange  // 00
	{
	public:
		// members
		std::int32_t  numTempBytes;       // 40 - the bytes temps needs: 4 * n + 4 for each manifold of n points. RENAMED: was numManifolds
		std::int32_t  maxManifoldPoints;  // 44 - the points of the manifold that has the most. RENAMED: was numContactPoints
		std::uint64_t pad48;              // 48
	};
	static_assert(offsetof(hknpCsContactJacRange, numTempBytes) == 0x40);
	static_assert(offsetof(hknpCsContactJacRange, maxManifoldPoints) == 0x44);
	static_assert(sizeof(hknpCsContactJacRange) == 0x50);

	/**
	 * A run of elements in an array: the solver velocities of one cell.
	 */
	struct hknpIdxRange
	{
	public:
		// members
		std::int32_t start;        // 0 - -1 for none
		std::int32_t numElements;  // 4
	};
	static_assert(sizeof(hknpIdxRange) == 0x8);

	/**
	 * What every thread of a solve reads: hknpSolverTask makes it, hknpSimulationThreadContext::solverStepInfo has it. A
	 * replacement for a solver process finds all its input here.
	 */
	struct hknpSolverStepInfo
	{
	public:
		// members
		hkBlockStreamAllocator*         stepLocalAllocator;    // 00
		hkBlockStreamAllocator*         persistentAllocator;   // 08
		hknpSimulationContext*          simulationContext;     // 10
		hknpSolverData*                 solverData;            // 18
		bool                            unk20;                 // 20 - true from the task
		std::uint8_t                    pad21[7];              // 21
		const hknpSolverInfo*           solverInfo;            // 28 - the world's
		hknpSpaceSplitter*              spaceSplitter;         // 30
		const hkIntSpaceUtil*           intSpaceUtil;          // 38
		const hknpIdxRange*             idxRanges;             // 40 - by cell: its solver velocities
		hknpBody*                       bodies;                // 48
		hknpMotion*                     motions;               // 50
		const hknpBodyQuality*          qualities;             // 58
		hknpSolverVelocity*             solverVelocities;      // 60
		hknpConstraint*                 constraints;           // 68
		hkArray<hknpCsContactJacRange>* contactJacobians;      // 70
		hkArray<hknpCsContactJacRange>* secondRoundJacobians;  // 78 - the contacts the second narrow phase round found
		hkArray<hknpCsJacRange>*        constraintJacobians;   // 80
		hknpSolverSumVelocity*          solverSumVelocities;   // 88
		hknpDeactivationState*          deactivationStates;    // 90 - by motion
		const hknpMotionProperties*     motionProperties;      // 98
		std::int32_t                    numMotionProperties;   // A0
		std::uint32_t                   padA4;                 // A4
		const std::uint32_t*            activeBodies;          // A8
		std::int32_t                    numActiveBodies;       // B0 - rounded up to 4
		std::uint32_t                   padB4;                 // B4
		std::int32_t*                   activeBodyCounter;     // B8 - at C0
		std::int32_t                    nextActiveBody;        // C0 - the threads take the bodies to update from it
		std::uint32_t                   padC4[3];              // C4
	};
	static_assert(sizeof(hknpSolverStepInfo) == 0xD0);

	/**
	 * What the collide phase leaves for the solver: StepCollide gives it and StepSolve takes it.
	 */
	class __declspec(novtable) hknpSolverData :
		public hkBaseObject  // 00
	{
	public:
		/**
		 * The constraint and contact streams of one thread.
		 */
		struct ThreadData
		{
		public:
			// members
			hkBlockStreamBase::Stream streams[5];  // 000
		};
		static_assert(sizeof(ThreadData) == 0x500);

		static constexpr auto RTTI{ RTTI::hknpSolverData };
		static constexpr auto VTABLE{ VTABLE::hknpSolverData };

		// add
		virtual void Clear(hkThreadLocalBlockStreamAllocator* a_stepLocalAllocator, hkThreadLocalBlockStreamAllocator* a_persistentAllocator);  // 02 - gives the streams' blocks back
		virtual void AddImmediateContactConstraint();                                                                                           // 03 - a contact from a manifold and the two bodies, for this step only; it takes 8 arguments, not settled
		virtual void AddImmediateContactConstraintUsingJacobian();                                                                              // 04 - PDB: hknpSolverData::addImmediateContactConstraintUsingJacobian(hknpContactJacobian*)
		virtual void AddImmediateConstraint();                                                                                                  // 05 - PDB: hknpSolverData::addImmediateConstraint(hknpBodyId,hknpBodyId,hkpConstraintData*,hkHandle<ushort,65535,hknpImmediateConstraintIdDiscriminant>,uchar)

		// members
		std::uint64_t                  unk08;                 // 008
		hkArray<hknpCsContactJacRange> contactJacobians;      // 010 - by link of the space splitter
		hkArray<hknpCsContactJacRange> secondRoundJacobians;  // 020 - the contacts the second narrow phase round found
		hkArray<hknpCsJacRange>        constraintJacobians;   // 030
		hkBlockStreamBase::Stream      temps;                 // 040 - what the solvers keep between iterations
		hkArray<ThreadData>            threadData;            // 140
		hknpSimulationContext*         simulationContext;     // 150
		std::uint64_t                  unk158;                // 158
	};
	static_assert(sizeof(hknpSolverData) == 0x160);

	/**
	 * A hknpSolverData of the engine's. It adds no fields to hknpSolverData.
	 */
	class __declspec(novtable) hknpSingleThreadedSolverData :
		public hknpSolverData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSingleThreadedSolverData };
		static constexpr auto VTABLE{ VTABLE::hknpSingleThreadedSolverData };
	};
	static_assert(sizeof(hknpSingleThreadedSolverData) == 0x160);
}
