#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkCriticalSection.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkTask.h"

namespace RE
{
	/**
	 * The queue the Havok worker threads take their tasks from; bhkWorld::taskQueue points at the game's.
	 */
	class __declspec(novtable) hkTaskQueue :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTaskQueue };
		static constexpr auto VTABLE{ VTABLE::hkTaskQueue };
		class EmptyTask;

		/**
		 * What a thread does in ProcessTaskQueue when it finds no task.
		 */
		enum class WaitingMode : std::int32_t
		{
			kUntilAllTasksFinished = 0,
			kUntilNoTasksRemain = 1,
			kUntilQueueClosed = 2,
			kDontWait = 3
		};

		/**
		 * A graph of tasks that was given to the queue.
		 */
		struct GraphInfo
		{
		public:
			// members
			std::uint64_t scheduler[8];       // 00 - an inline hkTaskScheduler
			std::int32_t  numRemainingTasks;  // 40
			std::int32_t  priority;           // 44
			WaitingMode   ownerWaitingMode;   // 48
			hkBool        isEmpty;            // 4C
			std::uint8_t  pad4D[3];           // 4D
			std::uint64_t ownerThreadId;      // 50
		};
		static_assert(sizeof(GraphInfo) == 0x58);

		struct PrioritizedTask
		{
		public:
			// members
			std::uint32_t priorityAndTaskId;      // 0
			std::uint8_t  graphId;                // 4
			std::uint8_t  remainingMultiplicity;  // 5
			std::uint16_t pad6;                   // 6
		};
		static_assert(sizeof(PrioritizedTask) == 0x8);

		// members
		hkArray<std::uint32_t> unk10;     // 10 - reserved to 8 by the constructor; element type unproven
		std::int32_t           unk20;     // 20 - -1 from the constructor
		std::uint32_t          pad24;     // 24
		void*                  unk28[8];  // 28 - Win32 semaphore handles (0 to 1000)
		hkArray<std::uint32_t> unk68;     // 68 - element type unproven
		hkArray<std::uint32_t> unk78;     // 78 - element type unproven
		hkCriticalSection      section;   // 88
		std::uint64_t          unkB0[3];  // B0 - an inline hkTaskQueue::EmptyTask (vtable, reference count, a qword)
		void*                  unkC8;     // C8 - a Win32 semaphore handle
		void*                  unkD0;     // D0 - a Win32 semaphore handle
		std::uint8_t           unkD8;     // D8
		std::uint8_t           unkD9;     // D9 - 1 from the constructor
		std::uint8_t           unkDA;     // DA
		std::uint8_t           padDB[5];  // DB
	};
	static_assert(offsetof(hkTaskQueue, section) == 0x88);
	static_assert(sizeof(hkTaskQueue) == 0xE0);

	/**
	 * A hkTask of the engine's. It adds no fields to hkTask.
	 */
	class __declspec(novtable) hkTaskQueue::EmptyTask :
		public hkTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTaskQueue__EmptyTask };
		static constexpr auto VTABLE{ VTABLE::hkTaskQueue__EmptyTask };
	};
	static_assert(sizeof(hkTaskQueue::EmptyTask) == 0x10);
}
