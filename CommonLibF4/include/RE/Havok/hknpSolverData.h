#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseObject.h"
#include "RE/Havok/hkBlockStream.h"

namespace RE
{
	class hknpSimulationContext;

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
		virtual void Unk_02();                                      // 02
		virtual void Unk_03();                                      // 03
		virtual void AddImmediateContactConstraintUsingJacobian();  // 04 - PDB: hknpSolverData::addImmediateContactConstraintUsingJacobian(hknpContactJacobian*)
		virtual void AddImmediateConstraint();                      // 05 - PDB: hknpSolverData::addImmediateConstraint(hknpBodyId,hknpBodyId,hkpConstraintData*,hkHandle<ushort,65535,hknpImmediateConstraintIdDiscriminant>,uchar)

		// members
		std::uint8_t           unk08[0x138];       // 008
		hkArray<ThreadData>    threadData;         // 140
		hknpSimulationContext* simulationContext;  // 150
		std::uint64_t          unk158;             // 158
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
