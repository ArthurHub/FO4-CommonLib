#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	namespace BSJobs
	{
		class JobList;
	}

	class hkJobQueue;
	class hkTaskQueue;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkThreadPool :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkThreadPool };
		static constexpr auto VTABLE{ VTABLE::hkThreadPool };

		// add
		virtual void         ProcessJobQueue(hkJobQueue* a_jobQueue, std::int32_t a_firstJobType);    // 04
		virtual void         ProcessTaskQueue(hkTaskQueue* a_taskQueue, std::int32_t a_waitingMode);  // 05
		virtual bool         IsProcessing();                                                          // 06
		virtual void         WaitForCompletion();                                                     // 07
		virtual std::int32_t GetNumThreads() const;                                                   // 08
		virtual void         SetNumThreads(std::int32_t a_numThreads);                                // 09
		virtual void         AppendTimerData();                                                       // 0A - the exe's versions read no arguments
		virtual void         ClearTimerData();                                                        // 0B
		virtual void         GcThreadMemoryOnNextCompletion();                                        // 0C
	};
	static_assert(sizeof(hkThreadPool) == 0x10);

	/**
	 * A hkThreadPool of the engine's. The game's: it runs Havok's tasks as jobs of the engine's own job threads.
	 */
	class __declspec(novtable) bhkThreadPool :
		public hkThreadPool  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkThreadPool };
		static constexpr auto VTABLE{ VTABLE::bhkThreadPool };

		// members
		hkTaskQueue*  taskQueue;    // 10 - the one being worked on
		std::int32_t  waitingMode;  // 18 - ProcessTaskQueue's
		std::uint32_t pad1C;        // 1C
		void*         jobList;      // 20 - a BSJobs::JobList
		void**        workerEvent;  // 28 - WaitForCompletion waits for it
		std::uint32_t lock;         // 30
		std::int32_t  numThreads;   // 34
	};
	static_assert(sizeof(bhkThreadPool) == 0x38);

	/**
	 * The threads the physics and the behavior graphs share.
	 */
	class bhkMultithreadedSystem
	{
	public:
		/**
		 * Makes the job queue and the thread pool, at the start of the game. a_owner is the thread that may use them;
		 * a_largerBuffer isn't read.
		 */
		void InitMTSystem(const std::uint32_t& a_owner, bool a_largerBuffer)
		{
			using func_t = decltype(&bhkMultithreadedSystem::InitMTSystem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1189995, 2278447) };  // VR: checked
			return func(this, a_owner, a_largerBuffer);
		}

		// members
		std::uint8_t     unk00[0x20];    // 00 - from 8: the setting for the number of threads
		std::uint32_t    resourceOwner;  // 20 - the thread that may use the two
		void*            jobQueue;       // 28 - an hkJobQueue
		hkThreadPool*    jobThreadPool;  // 30
		std::uint64_t    unk38;          // 38
		BSJobs::JobList* jobList;        // 40
	};
}
