#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkTask :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTask };
		static constexpr auto VTABLE{ VTABLE::hkTask };

		// add
		virtual void Process();    // 04 - PDB: hknpNarrowPhaseTask::process(void)
		virtual void GetSpuElf();  // 05
		virtual void GetName();    // 06 - PDB: hkTask::getName(hkStringBuf&,hkStringBuf*)
	};
	static_assert(sizeof(hkTask) == 0x10);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBuildConstraintJacobiansTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBuildConstraintJacobiansTask };
		static constexpr auto VTABLE{ VTABLE::hknpBuildConstraintJacobiansTask };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hknpBuildConstraintJacobiansTask) == 0x40);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpHBPFinishUpdateTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHBPFinishUpdateTask };
		static constexpr auto VTABLE{ VTABLE::hknpHBPFinishUpdateTask };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpHBPFinishUpdateTask) == 0x20);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpHBPUpdateDirtyBodiesTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHBPUpdateDirtyBodiesTask };
		static constexpr auto VTABLE{ VTABLE::hknpHBPUpdateDirtyBodiesTask };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpHBPUpdateDirtyBodiesTask) == 0x20);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpNarrowPhaseTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpNarrowPhaseTask };
		static constexpr auto VTABLE{ VTABLE::hknpNarrowPhaseTask };

		// members
		std::uint8_t unk10[0x150];  // 10
	};
	static_assert(sizeof(hknpNarrowPhaseTask) == 0x160);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpPrepare2ndRoundNarrowPhaseTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPrepare2ndRoundNarrowPhaseTask };
		static constexpr auto VTABLE{ VTABLE::hknpPrepare2ndRoundNarrowPhaseTask };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(hknpPrepare2ndRoundNarrowPhaseTask) == 0x60);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpPrepareConstraintsTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPrepareConstraintsTask };
		static constexpr auto VTABLE{ VTABLE::hknpPrepareConstraintsTask };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hknpPrepareConstraintsTask) == 0x30);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpPrepareNarrowPhaseTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPrepareNarrowPhaseTask };
		static constexpr auto VTABLE{ VTABLE::hknpPrepareNarrowPhaseTask };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpPrepareNarrowPhaseTask) == 0x20);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpSolverTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSolverTask };
		static constexpr auto VTABLE{ VTABLE::hknpSolverTask };

		// members
		std::uint8_t unk10[0xB0];  // 10
	};
	static_assert(sizeof(hknpSolverTask) == 0xC0);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpPostCollideTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPostCollideTask };
		static constexpr auto VTABLE{ VTABLE::hknpPostCollideTask };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpPostCollideTask) == 0x20);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpPostSolveTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPostSolveTask };
		static constexpr auto VTABLE{ VTABLE::hknpPostSolveTask };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpPostSolveTask) == 0x20);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpHBPTreeVsTreeTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHBPTreeVsTreeTask };
		static constexpr auto VTABLE{ VTABLE::hknpHBPTreeVsTreeTask };

		// members
		std::uint8_t unk10[0x110];  // 10
	};
	static_assert(sizeof(hknpHBPTreeVsTreeTask) == 0x120);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpHBPUpdateTreeTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHBPUpdateTreeTask };
		static constexpr auto VTABLE{ VTABLE::hknpHBPUpdateTreeTask };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hknpHBPUpdateTreeTask) == 0x20);

	/**
	 * A hkTask of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hknpSolverSchedulerTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSolverSchedulerTask };
		static constexpr auto VTABLE{ VTABLE::hknpSolverSchedulerTask };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hknpSolverSchedulerTask) == 0x30);
}
