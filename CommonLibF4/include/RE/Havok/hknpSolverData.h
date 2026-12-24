#pragma once

#include "RE/Havok/hkBaseObject.h"

namespace RE
{
	/**
	 * A hkBaseObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpSolverData :
		public hkBaseObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSolverData };
		static constexpr auto VTABLE{ VTABLE::hknpSolverData };

		// add
		virtual void Unk_02();                                      // 02
		virtual void Unk_03();                                      // 03
		virtual void AddImmediateContactConstraintUsingJacobian();  // 04 - PDB: hknpSolverData::addImmediateContactConstraintUsingJacobian(hknpContactJacobian*)
		virtual void AddImmediateConstraint();                      // 05 - PDB: hknpSolverData::addImmediateConstraint(hknpBodyId,hknpBodyId,hkpConstraintData*,hkHandle<ushort,65535,hknpImmediateConstraintIdDiscriminant>,uchar)

		// members
		std::uint8_t unk08[0x158];  // 08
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
