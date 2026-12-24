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
		virtual void AllocateTemps();  // 04 - PDB: hknpMxContactSolver::allocateTemps(hknpCsJacRange*,hknpCsUint8Writer**)
		virtual void Unk_05();         // 05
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
		virtual void Unk_06();                  // 06
		virtual void CreateInjectors();         // 07 - PDB: hknpMxContactSolver::createInjectors(int,hknpCsContactJacInjector**)
		virtual void DestroyInjectors();        // 08 - PDB: hknpMxContactSolver::destroyInjectors(hknpCsContactJacInjector**,int)
		virtual void Unk_09();                  // 09
		virtual void Unk_0A();                  // 0A
		virtual void InitInjector();            // 0B - PDB: hknpMxContactSolver::initInjector(hknpCsContactJacInjector*,hknpMotion*,hknpBody*,hknpMotion*,hknpBody*)
		virtual void Unk_0C();                  // 0C
		virtual void InjectJacobian();          // 0D - PDB: hknpMxContactSolver::injectJacobian(hknpCsContactJacInjector*,uint,hknpSimulationThreadContext*,hknpSolverInfo&,hknpManifoldCollisionCache*,hknpManifold*,hknpCdBodyBase&,hknpCdBodyBase&)
		virtual void Unk_0E();                  // 0E
		virtual void Unk_0F();                  // 0F
		virtual void Unk_10();                  // 10
		virtual void MoveCrossGridRanges();     // 11 - PDB: hknpMxContactSolver::moveCrossGridRanges(hknpSimulationThreadContext*,hkArrayBase<hknpCsContactJacRange*>&,hknpCsContactJacWriter*,hknpCsContactJacGrid*,hknpCsContactJacWriter*,hknpCsContactJacGrid*)
		virtual void CopyCrossGridJacobians();  // 12 - PDB: hknpMxContactSolver::copyCrossGridJacobians(hknpSimulationThreadContext*,hkArrayBase<hkBlockStreamBase::Range*>&,hknpCsContactJacWriter*,hknpCsContactJacGrid*,hknpCsContactJacWriter*,hknpCsContactJacGrid*)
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
}
