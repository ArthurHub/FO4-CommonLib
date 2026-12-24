#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hknpSimulation
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSimulation };
		static constexpr auto VTABLE{ VTABLE::hknpSimulation };

		// add
		virtual void Unk_00();   // 00
		virtual void Collide();  // 01 - PDB: hknpSingleThreadedSimulation::collide(hknpSimulationContext&,hknpSolverData*&)
		virtual void Solve();    // 02 - PDB: hknpSingleThreadedSimulation::solve(hknpSimulationContext&,hknpSolverData*)
		virtual void Unk_03();   // 03
	};
	static_assert(sizeof(hknpSimulation) == 0x8);

	/**
	 * A hknpSimulation of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpMultithreadedSimulation :
		public hknpSimulation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMultithreadedSimulation };
		static constexpr auto VTABLE{ VTABLE::hknpMultithreadedSimulation };

		// members
		std::uint8_t unk08[0x198];  // 08
	};
	static_assert(sizeof(hknpMultithreadedSimulation) == 0x1A0);

	/**
	 * A hknpSimulation of the engine's. It adds no fields to hknpSimulation.
	 */
	class __declspec(novtable) hknpSingleThreadedSimulation :
		public hknpSimulation  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSingleThreadedSimulation };
		static constexpr auto VTABLE{ VTABLE::hknpSingleThreadedSimulation };
	};
	static_assert(sizeof(hknpSingleThreadedSimulation) == 0x8);
}
