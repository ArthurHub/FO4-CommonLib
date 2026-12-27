#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpConstraintSolver :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConstraintSolver };
		static constexpr auto VTABLE{ VTABLE::hknpConstraintSolver };

		// add
		virtual void AllocateTemps();   // 04 - PDB: hknpMxContactSolver::allocateTemps(hknpCsJacRange*,hknpCsUint8Writer**)
		virtual void SolveJacobians();  // 05 - one pass over the jacobians of a cell: a step of the solver's own. The stream contact solver's, the game's, is VR 0x1739C50. It takes 8 arguments, not settled
	};
	static_assert(sizeof(hknpConstraintSolver) == 0x10);

	/**
	 * A hknpConstraintSolver of the engine's. It adds no fields to hknpConstraintSolver.
	 */
	class __declspec(novtable) hknpContactConstraintSolver :
		public hknpConstraintSolver  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpContactConstraintSolver };
		static constexpr auto VTABLE{ VTABLE::hknpContactConstraintSolver };

		// add
		virtual std::int32_t GetType();                                                                        // 06 - 1 for hknpMxContactSolver, 0 for the stream solver
		virtual void         CreateInjectors();                                                                // 07 - PDB: hknpMxContactSolver::createInjectors(int,hknpCsContactJacInjector**)
		virtual void         DestroyInjectors();                                                               // 08 - PDB: hknpMxContactSolver::destroyInjectors(hknpCsContactJacInjector**,int)
		virtual void         SetInjectorWriters(void** a_injectors, void** a_writers, std::int32_t a_number);  // 09 - where each injector puts its jacobians
		virtual void         FlushInjectors(void** a_injectors, std::int32_t a_number);                        // 0A - writes out what an Mx injector still collects; nothing for the stream solver
		virtual void         InitInjector();                                                                   // 0B - PDB: hknpMxContactSolver::initInjector(hknpCsContactJacInjector*,hknpMotion*,hknpBody*,hknpMotion*,hknpBody*)
		virtual void         Unk_0C();                                                                         // 0C
		virtual void         InjectJacobian();                                                                 // 0D - PDB: hknpMxContactSolver::injectJacobian(hknpCsContactJacInjector*,uint,hknpSimulationThreadContext*,hknpSolverInfo&,hknpManifoldCollisionCache*,hknpManifold*,hknpCdBodyBase&,hknpCdBodyBase&)
		virtual void         SetBuildFactors(float a_newFactor, float a_reusedFactor);                         // 0E - two factors for every world that the penetration recovery of new and of reused jacobians is built with, 1 and -0.05; the game never calls it
		virtual void         resetHintUsingSameBodies();                                                       // 0F - PDB: hknpStreamContactSolver::resetHintUsingSameBodies(hknpCsContactJacInjector *)
		virtual void         Unk_10();                                                                         // 10
		virtual void         MoveCrossGridRanges();                                                            // 11 - PDB: hknpMxContactSolver::moveCrossGridRanges(hknpSimulationThreadContext*,hkArrayBase<hknpCsContactJacRange*>&,hknpCsContactJacWriter*,hknpCsContactJacGrid*,hknpCsContactJacWriter*,hknpCsContactJacGrid*)
		virtual void         CopyCrossGridJacobians();                                                         // 12 - PDB: hknpMxContactSolver::copyCrossGridJacobians(hknpSimulationThreadContext*,hkArrayBase<hkBlockStreamBase::Range*>&,hknpCsContactJacWriter*,hknpCsContactJacGrid*,hknpCsContactJacWriter*,hknpCsContactJacGrid*)
	};
	static_assert(sizeof(hknpContactConstraintSolver) == 0x10);

	/**
	 * A hknpContactConstraintSolver of the engine's. It adds no fields to hknpContactConstraintSolver.
	 */
	class __declspec(novtable) hknpMxContactSolver :
		public hknpContactConstraintSolver  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMxContactSolver };
		static constexpr auto VTABLE{ VTABLE::hknpMxContactSolver };
	};
	static_assert(sizeof(hknpMxContactSolver) == 0x10);

	/**
	 * A hknpConstraintSolver of the engine's. It adds no fields to hknpConstraintSolver.
	 */
	class __declspec(novtable) hknpConstraintAtomSolver :
		public hknpConstraintSolver  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConstraintAtomSolver };
		static constexpr auto VTABLE{ VTABLE::hknpConstraintAtomSolver };
	};
	static_assert(sizeof(hknpConstraintAtomSolver) == 0x10);

	/**
	 * What the parts of the stream contact solver share: names only.
	 */
	class hknpStreamContactSolverTypes
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpStreamContactSolverTypes };
	};

	/**
	 * The common part of the stream contact solvers. It adds no fields to hknpContactConstraintSolver.
	 */
	class __declspec(novtable) hknpStreamContactSolverBase :
		public hknpContactConstraintSolver,  // 00
		public hknpStreamContactSolverTypes  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpStreamContactSolverBase };
	};
	static_assert(sizeof(hknpStreamContactSolverBase) == 0x10);

	/**
	 * The contact solver of the game's worlds: hknpModifierManager::constraintSolvers[5]. It works on hknpStreamContactJacobian.
	 */
	class __declspec(novtable) hknpStreamContactSolver :
		public hknpStreamContactSolverBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpStreamContactSolver };
		static constexpr auto VTABLE{ VTABLE::hknpStreamContactSolver };
	};
	static_assert(sizeof(hknpStreamContactSolver) == 0x10);
}
