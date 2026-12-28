#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSSemaphore.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class IOManager;

	class BSThread
	{
	public:
		virtual ~BSThread();  // 00

		// add
		virtual std::uint32_t ThreadProc();  // 01

		/**
		 * Sets the thread's Windows priority (a THREAD_PRIORITY_ value); does nothing while the thread isn't started.
		 */
		void SetThreadPriority(std::int32_t a_priority)
		{
			using func_t = decltype(&BSThread::SetThreadPriority);
			static REL::Relocation<func_t> func{ REL::RelocationID(1180326, 2268007) };  // VR: tested
			return func(this, a_priority);
		}

		/**
		 * Starts the thread (CreateThread with a_stackSize bytes of stack, suspended, then resumed), unless it has a
		 * handle already; true when it started one. a_name is unused on every runtime.
		 */
		bool Initialize(std::int32_t a_stackSize, const char* a_name)
		{
			using func_t = decltype(&BSThread::Initialize);
			static REL::Relocation<func_t> func{ REL::RelocationID(582748, 2268003) };  // VR: tested
			return func(this, a_stackSize, a_name);
		}

		/**
		 * The thread's entry: ThreadProc between the thread event source's start and end events; its result.
		 */
		std::uint32_t CallThreadProc()
		{
			using func_t = decltype(&BSThread::CallThreadProc);
			static REL::Relocation<func_t> func{ REL::VariantID(1079791, 2268179, 0x1B9F910) };  // VR: tested
			return func(this);
		}

		/**
		 * Closes the thread's handle and clears threadIsActive, under the critical section; the thread itself runs on.
		 */
		void Close()
		{
			using func_t = decltype(&BSThread::Close);
			static REL::Relocation<func_t> func{ REL::RelocationID(834860, 2268004) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends the calling thread with a_exitCode (ExitThread): only for the thread's own ThreadProc.
		 */
		[[noreturn]] void Exit(std::uint64_t a_exitCode)
		{
			using func_t = decltype(&BSThread::Exit);
			static REL::Relocation<func_t> func{ REL::RelocationID(1446316, 2268005) };  // VR: tested
			func(this, a_exitCode);
			std::abort();
		}

		/**
		 * Does nothing on every runtime (an empty function of the engine's).
		 */
		void SetName(const char* a_name)
		{
			using func_t = decltype(&BSThread::SetName);
			static REL::Relocation<func_t> func{ REL::RelocationID(475488, 2720934) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * Does nothing on every runtime (an empty function of the engine's).
		 */
		void SetThreadProcessor(std::uint32_t a_processor)
		{
			using func_t = decltype(&BSThread::SetThreadProcessor);
			static REL::Relocation<func_t> func{ REL::RelocationID(741847, 2720933) };  // VR: tested
			return func(this, a_processor);
		}

		// members
		REX::W32::CRITICAL_SECTION criticalSection;  // 08
		void*                      threadHandle;     // 30
		void*                      parentHandle;     // 38
		std::uint32_t              threadID;         // 40
		std::uint32_t              parentID;         // 44
		volatile bool              threadIsActive;   // 48
	};
	static_assert(sizeof(BSThread) == 0x50);

	/**
	 * A thread that runs queued tasks; ThreadProc is the derived class's. The constructor (1.10.163 1081305, VR
	 * 0x1D22040) sets only the members named here; 50-7F is left as it is.
	 */
	class __declspec(novtable) BSTaskThread :
		public BSThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSTaskThread };
		static constexpr auto VTABLE{ VTABLE::BSTaskThread };

		// members
		std::byte     unk50[0x30];         // 50
		std::uint64_t pauseResumeRequest;  // 80
		void*         wakeEvent;           // 88 - a Windows event: there is a task
		bool          stopRequested;       // 90
	};
	static_assert(sizeof(BSTaskThread) == 0x98);

	/**
	 * The model loader's background thread: ModelLoader's constructor allocates it (0x1400, VR 0x1280) and keeps it at
	 * ModelLoader+0x1300 (VR +0x1200). Past BSTaskThread it holds a message queue at 100 (VR C0: VR pads it to 0x40,
	 * flat to 0x80), then an event and a counter.
	 */
	class __declspec(novtable) BackgroundProcessThread :
		public BSTaskThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BackgroundProcessThread };
		static constexpr auto VTABLE{ VTABLE::BackgroundProcessThread };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte     unk0098[0x1240 - 0x98];    // 0098 - the queue at C0
		void*         unk1240;                   // 1240 - an event (CreateEvent)
		std::uint32_t unk1248;                   // 1248
		std::byte     unk124C[0x1280 - 0x124C];  // 124C
#else
		std::byte     unk0098[0x1380 - 0x98];    // 0098 - the queue at 100
		void*         unk1380;                   // 1380 - an event (CreateEvent)
		std::uint32_t unk1388;                   // 1388
		std::byte     unk138C[0x1400 - 0x138C];  // 138C
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BackgroundProcessThread) == 0x1280);
#else
	static_assert(sizeof(BackgroundProcessThread) == 0x1400);
#endif

	/**
	 * The job list manager; only its serving thread is declared.
	 */
	struct JobListManager
	{
	public:
		class ServingThread;

		/**
		 * The end of a frame's update: actors, cells, AI and combat, after the frame's jobs. The engine calls it once a frame as the
		 * last job, on the thread that serves the list. Mods hook its start or a call in it for per-frame work; don't call it.
		 */
		static void ActorAndCellUpdates(void* a_unk1)
		{
			using func_t = decltype(&JobListManager::ActorAndCellUpdates);
			static REL::Relocation<func_t> func{ REL::RelocationID(556439, 2227608) };  // VR: checked
			return func(a_unk1);
		}

		/**
		 * How many threads the frame's job lists are divided among, 6. 1.10.984 and later have the 6 in the code (address
		 * 0 there).
		 */
		[[nodiscard]] static std::uint32_t& GetThreadCount()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(212659, 0, 0x5ACE438) };  // VR: tested
			return *data;
		}
	};

	/**
	 * The job list manager's serving thread, the one that keeps the loading screen going. A static object on every
	 * runtime (its constructor: 1.10.163 56352, VR 0xD06AA0; 1.10.984 and later build it inline).
	 */
	class __declspec(novtable) JobListManager::ServingThread :
		public BSThread,                       // 00
		public BSTSingletonSDM<ServingThread>  // 50
	{
	public:
		static constexpr auto RTTI{ RTTI::JobListManager__ServingThread };
		static constexpr auto VTABLE{ VTABLE::JobListManager__ServingThread };

		[[nodiscard]] static ServingThread* GetSingleton()
		{
			static REL::Relocation<ServingThread**> singleton{ REL::RelocationID(431572, 2697723) };  // VR: tested
			return *singleton;
		}

		// members
		void*         unk58;  // 58 - an event (CreateEvent)
		void*         unk60;  // 60 - an event (CreateEvent)
		std::uint32_t unk68;  // 68
		bool          unk6C;  // 6C
		bool          unk6D;  // 6D
		bool          unk6E;  // 6E
	};
	static_assert(sizeof(JobListManager::ServingThread) == 0x70);

	/**
	 * A BSThread of the engine's.
	 */
	class __declspec(novtable) BSDirectoryMonitorThread :
		public BSThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSDirectoryMonitorThread };
		static constexpr auto VTABLE{ VTABLE::BSDirectoryMonitorThread };

		// members
		BSSemaphore suspendSemaphore;    // 50
		BSSemaphore suspendedSemaphore;  // 58
		void*       receiver;            // 60
		const char* directoryPath;       // 68
		bool        exit;                // 70
	};
	static_assert(sizeof(BSDirectoryMonitorThread) == 0x78);

	/**
	 * A BSThread of the engine's.
	 */
	class __declspec(novtable) BSAudioManagerThread :
		public BSThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAudioManagerThread };
		static constexpr auto VTABLE{ VTABLE::BSAudioManagerThread };

		/**
		 * The audio thread's loop: sends the queued messages and updates the playing sounds.
		 */
		[[nodiscard]] std::uint32_t ThreadProc()
		{
			using func_t = decltype(&BSAudioManagerThread::ThreadProc);
			static REL::Relocation<func_t> func{ REL::VariantID(225971, 2267207, 0x1B56A70) };  // VR: checked
			return func(this);
		}

		// members
		BSSemaphore   suspendSemaphore;    // 50
		BSSemaphore   suspendedSemaphore;  // 58
		bool          exit;                // 60
		bool          suspended;           // 61
		std::uint32_t sleepTime;           // 64 - in milliseconds
	};
	static_assert(sizeof(BSAudioManagerThread) == 0x68);

	/**
	 * A BSTaskThread of the engine's.
	 */
	class __declspec(novtable) IOManagerThread :
		public BSTaskThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IOManagerThread };
		static constexpr auto VTABLE{ VTABLE::IOManagerThread };

		// members
		std::uint8_t unk98[0x28];  // 98
		IOManager*   owner;        // C0
		bool         exited;       // C8
		std::uint8_t padC9[0x7];   // C9
		std::uint8_t unkD0[0x30];  // D0
	};
	static_assert(sizeof(IOManagerThread) == 0x100);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: the thread that submits the renderer's work (0xB0, made once at VR 0x28BBA10, kept in the global at
	 * VR 0x689B418). Its members are the VS2012 std::mutex, queue and condition variables it waits on; not mapped.
	 */
	class __declspec(novtable) RenderSubmissionThread :
		public BSThread  // 00
	{
	public:
		// members
		void*         unk50;        // 50 - a _Mtx_t (_Mtx_init)
		std::byte     unk58[0x28];  // 58
		void*         unk80;        // 80 - a _Cnd_t (_Cnd_init)
		void*         unk88;        // 88 - a _Cnd_t
		std::uint64_t unk90;        // 90
		std::uint64_t unk98;        // 98
		bool          unkA0;        // A0
		std::byte     unkA1[0xB];   // A1
		std::uint32_t unkAC;        // AC - the others spin on it (lock cmpxchg)
	};
	static_assert(sizeof(RenderSubmissionThread) == 0xB0);
#endif

	namespace BSJobs
	{
		class JobListLocal;

		/**
		 * A BSThread of the engine's.
		 */
		class __declspec(novtable) JobThread :
			public BSThread  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSJobs__JobThread };
			static constexpr auto VTABLE{ VTABLE::BSJobs__JobThread };

			// members
			std::uint8_t  states[0x800];  // 50 - of 64 job lists
			std::uint32_t links[128];     // 850 - two for each of the 64: the next and the previous list
			BSSemaphore*  semaphore;      // A50
			void*         ringBuffer;     // A58 - of the job lists that were submitted
			std::uint64_t nextRingFetch;  // A60
			std::uint32_t nextFreeState;  // A68
			std::uint32_t activeState;    // A6C - the first of the running lists; 0xFFFFFFFF: none
			std::uint32_t threadNumber;   // A70
			bool          shutDown;       // A74
		};
		static_assert(sizeof(JobThread) == 0xA78);

		/**
		 * Where a thread is in a list of jobs.
		 */
		struct ThreadJobListState
		{
		public:
			// members
			JobListLocal* jobList;         // 00
			std::int32_t  version;         // 08 - the list's when the thread began it
			std::uint32_t signalIndex;     // 0C
			std::uint32_t lastJobIndex;    // 10
			std::uint32_t nextJobIndex;    // 14
			bool          singleThreaded;  // 18
			std::uint8_t  priority;        // 19
		};
		static_assert(sizeof(ThreadJobListState) == 0x20);

		/**
		 * A list of functions the job threads run, with places where they wait for each other: what JobList points to. Its
		 * fields are not mapped.
		 */
		class JobListLocal
		{
		public:
			/**
			 * A function to run, with what it is given.
			 */
			struct JobInstance
			{
			public:
				// members
				void*       function;  // 00
				void*       data;      // 08
				const char* name;      // 10
			};
			static_assert(sizeof(JobInstance) == 0x18);

			/**
			 * Runs the list's jobs on a thread, or one of them, until the end or a place where it has to wait. The bits of
			 * the result say why it stopped.
			 */
			[[nodiscard]] std::int32_t RunJobsInternal(std::uint32_t a_thread, ThreadJobListState& a_state, bool a_single)
			{
				using func_t = decltype(&JobListLocal::RunJobsInternal);
				static REL::Relocation<func_t> func{ REL::RelocationID(329005, 2268897) };  // VR: checked
				return func(this, a_thread, a_state, a_single);
			}

			/**
			 * Gives the list to the job threads. It starts when a_waitFor, which may be null, is done. a_singleThreaded
			 * runs it on the calling thread.
			 */
			void Submit(JobListLocal* a_waitFor, bool a_singleThreaded)
			{
				using func_t = decltype(&JobListLocal::Submit);
				static REL::Relocation<func_t> func{ REL::VariantID(1579633, 2268895, 0x1BD0620) };  // VR: checked
				return func(this, a_waitFor, a_singleThreaded);
			}

			// members
			BSTArray<JobInstance>                   jobs;                   // 00
			BSTArray<BSTAtomicValue<std::int64_t>>  signalJobCounts;        // 18 - how many jobs each waiting place still waits for
			BSTArray<BSTAtomicValue<std::int64_t>>  signalJobCountsStatic;  // 30 - the same, as they are when the list starts
			BSTArray<BSTAtomicValue<std::uint32_t>> stalledJobCounts;       // 48
			BSFixedString                           name;                   // 60
			BSEventFlag                             threadSignOffEvent;     // 68
			std::int64_t                            doneGuards[4];          // 70
			std::int64_t                            currentJob;             // 90
			std::int64_t                            threadsSignedUp;        // 98
			std::int64_t                            version;                // A0
			std::int64_t*                           waitForGuard;           // A8
			BSEventFlag*                            eventFlag;              // B0
			std::uint32_t                           syncCount;              // B8
			std::uint32_t                           lastSignalJob;          // BC
			std::uint32_t                           currentDoneGuard;       // C0
			std::uint32_t                           usedThreads;            // C4
			std::uint32_t                           flags;                  // C8
			std::uint8_t                            overallPriority;        // CC
		};
		static_assert(sizeof(JobListLocal) == 0xD0);

		/**
		 * A list of functions the job threads run. The handle is a pointer to the list's data.
		 */
		class JobList
		{
		public:
			using Job_t = void(void* a_data);

			/**
			 * Adds a function with its argument. a_name, which may be null, is for the profiler. The list isn't started.
			 */
			void AddJob(Job_t* a_job, void* a_data, const char* a_name)
			{
				using func_t = decltype(&JobList::AddJob);
				static REL::Relocation<func_t> func{ REL::VariantID(546314, 2268875, 0x1BCFD30) };  // VR: checked
				return func(this, a_job, a_data, a_name);
			}

			/**
			 * Gives the list to the job threads, which start it when a_after, if not null, is done. What a_flag does isn't settled.
			 */
			void Submit(JobList* a_after, bool a_flag)
			{
				using func_t = decltype(&JobList::Submit);
				static REL::Relocation<func_t> func{ REL::VariantID(970923, 2268878, 0x1BCFE60) };  // VR: checked
				return func(this, a_after, a_flag);
			}

			/**
			 * Returns when every function of the list has run; does nothing for an empty handle.
			 */
			void Wait()
			{
				using func_t = decltype(&JobList::Wait);
				static REL::Relocation<func_t> func{ REL::RelocationID(266372, 2268879) };  // VR: checked
				return func(this);
			}

			// members
			void* list;  // 0
		};
		static_assert(sizeof(JobList) == 0x8);
	}

	/**
	 * A BSThread of the engine's.
	 */
	class __declspec(novtable) BSCompanionThread :
		public BSThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCompanionThread };
		static constexpr auto VTABLE{ VTABLE::BSCompanionThread };

		// members
		void* callback;          // 50
		void* callbackArgument;  // 58
	};
	static_assert(sizeof(BSCompanionThread) == 0x60);

	namespace BSSystemMonitor
	{
		/**
		 * A BSThread of the engine's.
		 */
		class __declspec(novtable) MemOpsThread :
			public BSThread  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSSystemMonitor__MemOpsThread };
			static constexpr auto VTABLE{ VTABLE::BSSystemMonitor__MemOpsThread };

			// members
			void* monitor;  // 50 - the BSSystemMonitor
		};
		static_assert(sizeof(MemOpsThread) == 0x58);
	}

	namespace BSSystemMonitor
	{
		/**
		 * A BSThread of the engine's.
		 */
		class __declspec(novtable) SocketThread :
			public BSThread  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSSystemMonitor__SocketThread };
			static constexpr auto VTABLE{ VTABLE::BSSystemMonitor__SocketThread };

			// members
			void* monitor;  // 50 - the BSSystemMonitor
		};
		static_assert(sizeof(SocketThread) == 0x58);
	}
}
