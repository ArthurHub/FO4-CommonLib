#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiRefObject.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class IOManagerThread;

	class BGSLocation;
	class BSFaceGenNiNode;
	class BSGameSound;
	class NiAVObject;
	class NiNode;
	class QueuedFile;
	class TESForm;
	class TESNPC;
	class TESObjectCELL;
	class TESObjectREFR;
	class TESQuest;
	class TESWorldSpace;

	// Where an IOTask is on its way: made, in the queue, being put in or out of the queue, run by the background thread, waiting for
	// its PostProcess, done, canceled, and in its PostProcess on the main thread.
	enum class BS_TASK_STATE
	{
		kPending = 0,
		kQueued = 1,
		kMoving = 2,
		kRunning = 3,
		kFinishing = 4,
		kCompleted = 5,
		kCanceled = 6,
		kPostProcessing = 7,
	};

	// How urgent an IOTask is, the least value first. IOManager's loading priority is kTotal while it doesn't wait for one, and
	// kDisabled where waiting is off.
	enum class IO_TASK_PRIORITY
	{
		kCritical = 0,
		kVeryHigh = 1,
		kHigh = 2,
		kMid = 3,
		kLow = 4,
		kVeryLow = 5,
		kTotal = 6,
		kDisabled = 7,
	};

	/**
	 * A task of the game's IO manager (IOManager), which its background threads run: file and model loads. It is
	 * reference counted (refCount); the last release calls the deleting destructor. The constructor counts the tasks
	 * that exist in a global.
	 */
	class __declspec(novtable) IOTask
	{
	public:
		static constexpr auto RTTI{ RTTI::IOTask };
		static constexpr auto VTABLE{ VTABLE::IOTask };

		virtual ~IOTask();  // 00

		// add
		virtual bool GetDescription(char* a_buffer, std::uint32_t a_size);  // 01
		virtual void Run();                                                 // 02 - PDB: BSVMLoadTask::Run(void)
		virtual void Finish() = 0;                                          // 03 - PDB: QueuedPromoteReferencesTask::Finish(void)
		virtual void Cancel(BS_TASK_STATE a_state, void* a_unk2);           // 04
		virtual void Process();                                             // 05 - PDB: BGSArtObjectCloneTask::Process(void)
		virtual void PostProcess();                                         // 06 - PDB: BSFaceGenPendingHeadData::PostProcess(void)
		virtual void Requeue(IO_TASK_PRIORITY a_priority);                  // 07
		virtual void GenerateKey();                                         // 08
		virtual bool TryCompleteTask();                                     // 09

		// NiPointer and BSTSmartPointerGamebryoRefCount hold a task by these
		std::uint32_t DecRefCount()
		{
			stl::atomic_ref myRefCount{ refCount };
			const auto      newRefCount = --myRefCount;
			if (newRefCount == 0) {
				delete this;
			}
			return newRefCount;
		}

		std::uint32_t IncRefCount()
		{
			stl::atomic_ref myRefCount{ refCount };
			return ++myRefCount;
		}

		// members
		std::uint64_t key;             // 08 - the constructor's priority in the top byte
		IOTask*       left;            // 10 - this and the next three: its place in the manager's tree
		IOTask*       right;           // 18
		IOTask**      root;            // 20
		std::uint64_t parentAndColor;  // 28
		std::uint32_t refCount;        // 30
		std::int32_t  state;           // 34
		bool          pausable;        // 38
	};
	static_assert(sizeof(IOTask) == 0x40);

	/**
	 * An IOTask that loads files (models, animations, textures) for a form or reference; the base of the game's
	 * loading tasks (SimpleAnimationGraphManagerLoadingTask and others).
	 */
	class __declspec(novtable) QueuedFile :
		public IOTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedFile };
		static constexpr auto VTABLE{ VTABLE::QueuedFile };

		~QueuedFile() override;  // 00

		// override (IOTask)
		void Run() override;                                        // 02
		void Finish() override;                                     // 03
		void Cancel(BS_TASK_STATE a_state, void* a_unk2) override;  // 04
		void Requeue(IO_TASK_PRIORITY a_priority) override;         // 07

		// add
		virtual void DoOnQueueMe();           // 0A - PDB: BSQueuedResourceCollectionBase::DoOnQueueMe(void)
		virtual void DoOnChildrenFinished();  // 0B - PDB: BGSCombinedCellGeometryDB::ModelDB::QueuedHandles::DoOnChildrenFinished(void)
		virtual void Unk_0C();                // 0C

		/**
		 * Puts the task on the IO manager's queue, after its children.
		 */
		void QueueMe()
		{
			using func_t = decltype(&QueuedFile::QueueMe);
			static REL::Relocation<func_t> func{ REL::RelocationID(312704, 2275108) };  // VR: checked
			return func(this);
		}

		// members
		std::uint32_t         memoryContext;  // 40
		NiPointer<QueuedFile> parent;         // 48 - the task the constructor takes
		void*                 children;       // 50 - the tasks that wait for this one's
		std::uint32_t         queueState;     // 58
	};
	static_assert(sizeof(QueuedFile) == 0x60);

	/**
	 * The game's IO manager: the queues of IOTasks its background thread runs. It is 0x1480 bytes on 1.10.163 (the flat
	 * size here), 0x1500 on 1.10.984 and later and 0x1300 on VR, as the game allocates it. What differs is its base, the
	 * event sources and the queue of tasks that wait for their PostProcess; the members behind that are the same on every
	 * version, so they are reached through getters that know where they start.
	 */
	class IOManager
	{
	public:
		static constexpr auto RTTI{ RTTI::IOManager };
		static constexpr auto VTABLE{ VTABLE::IOManager };

		[[nodiscard]] static IOManager* GetSingleton()
		{
			static REL::Relocation<IOManager**> singleton{ REL::RelocationID(510460, 2704140) };  // VR: checked
			return *singleton;
		}

		/**
		 * Pauses the IO manager as the game does around a load: it signals its threads and sets its paused flag.
		 * Resume undoes it.
		 */
		void Pause()
		{
			using func_t = decltype(&IOManager::Pause);
			static REL::Relocation<func_t> func{ REL::RelocationID(1494589, 2275046) };  // VR: checked
			return func(this);
		}

		void Resume()
		{
			using func_t = decltype(&IOManager::Resume);
			static REL::Relocation<func_t> func{ REL::RelocationID(962150, 2275047) };  // VR: checked
			return func(this);
		}

		/**
		 * Waits until the queued tasks up to a_priority are loaded, running their PostProcess on this thread: how the engine
		 * finishes a cell's load. Main thread only.
		 */
		void LoadQueuedPriority(IO_TASK_PRIORITY a_priority)
		{
			using func_t = decltype(&IOManager::LoadQueuedPriority);
			static REL::Relocation<func_t> func{ REL::RelocationID(1310667, 2275043) };  // VR: checked
			return func(this, a_priority);
		}

		/**
		 * Runs PostProcess of the loaded tasks for the frame's share of time. The main loop calls it on the main thread; it
		 * returns what the game's own callback answers, true without one.
		 */
		[[nodiscard]] bool UpdateQueue()
		{
			using func_t = decltype(&IOManager::UpdateQueue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1338062, 2275041) };  // VR: checked
			return func(this);
		}

		/**
		 * Queues a_task for its PostProcess on the main thread; the queue holds a reference on it.
		 */
		void AddPostProcessTask(IOTask* a_task)
		{
			using func_t = decltype(&IOManager::AddPostProcessTask);
			static REL::Relocation<func_t> func{ REL::RelocationID(260486, 2275042) };  // VR: checked
			return func(this, a_task);
		}

		using ExternalCount_t = std::uint32_t();
		using LoadProgress_t = void(float);

		// how many numbers GetBucketCounts has
		static constexpr std::uint32_t kBucketCount = 30;

		/**
		 * How many tasks have run and wait for their PostProcess on the main thread (UpdateQueue).
		 */
		[[nodiscard]] std::uint32_t GetPostProcessCount() const noexcept { return REL::RelocateMember<const std::uint32_t>(this, TailOffset() - 0x24); }

		/**
		 * The background thread that runs the tasks.
		 */
		[[nodiscard]] IOManagerThread*& GetThread() noexcept { return REL::RelocateMember<IOManagerThread*>(this, TailOffset() + 0x40); }

		/**
		 * How many tasks wait for the thread, by urgency: kBucketCount numbers, five for each priority, a task's is
		 * its key's top byte times five plus the byte below it.
		 */
		[[nodiscard]] std::int32_t* GetBucketCounts() const noexcept { return REL::RelocateMember<std::int32_t* const>(this, TailOffset() + 0x48); }

		/**
		 * The root of the tree of waiting tasks, ordered by key (IOTask::left and right). Its lock is GetScheduleLock.
		 */
		[[nodiscard]] IOTask*& GetScheduleRoot() noexcept { return REL::RelocateMember<IOTask*>(this, TailOffset() + 0x50); }

		/**
		 * The waiting task with the lowest key, which runs next.
		 */
		[[nodiscard]] IOTask*& GetNextScheduled() noexcept { return REL::RelocateMember<IOTask*>(this, TailOffset() + 0x58); }

		/**
		 * What else has work to load: the game's callback, whose count LoadQueuedPriority adds to the tasks'. Null without one.
		 */
		[[nodiscard]] ExternalCount_t*& GetExternalCountCallback() noexcept { return REL::RelocateMember<ExternalCount_t*>(this, TailOffset() + 0x68); }

		/**
		 * Called by LoadQueuedPriority with how much of its work is done, in percent, up to 100 at its end. Null without one.
		 */
		[[nodiscard]] LoadProgress_t*& GetLoadProgressCallback() noexcept { return REL::RelocateMember<LoadProgress_t*>(this, TailOffset() + 0x80); }

		/**
		 * The Windows ID of the background thread.
		 */
		[[nodiscard]] std::uint32_t& GetThreadID() noexcept { return REL::RelocateMember<std::uint32_t>(this, TailOffset() + 0xA0); }

		/**
		 * The IO_TASK_PRIORITY LoadQueuedPriority is loading; 6 when it isn't, 7 to make it return at once.
		 */
		[[nodiscard]] std::int32_t& GetLoadingPriority() noexcept { return REL::RelocateMember<std::int32_t>(this, TailOffset() + 0xA4); }

		/**
		 * How many tasks wait for the thread or run on it: AddTask adds one, the end of its work or a cancel takes it away.
		 */
		[[nodiscard]] std::uint32_t GetQueuedCount() const noexcept { return REL::RelocateMember<const std::uint32_t>(this, TailOffset() + 0xB0); }

		/**
		 * The lock of the tree of waiting tasks: the number of readers, with the top bit set by a writer.
		 */
		[[nodiscard]] std::uint32_t& GetScheduleLock() noexcept { return REL::RelocateMember<std::uint32_t>(this, TailOffset() + 0xB4); }

		/**
		 * Whether Pause stopped the manager's thread.
		 */
		[[nodiscard]] bool IsPaused() const noexcept { return REL::RelocateMember<const bool>(this, TailOffset() + 0xB8); }

	private:
		/**
		 * Where the members behind the manager's base start: 1380 on 1.10.163, 1400 on 1.10.984 and later, 1240 on VR.
		 */
		[[nodiscard]] static std::ptrdiff_t TailOffset() noexcept
		{
			return REL::Module::IsVR() ? 0x1240 : REL::Module::IsNG() ? 0x1400 :
			                                                            0x1380;
		}

	public:
		/**
		 * Puts a task into the queue and wakes the background thread. A task the manager waits for (GetLoadingPriority) goes first. Always true.
		 */
		bool AddTask(IOTask* a_task)
		{
			using func_t = decltype(&IOManager::AddTask);
			static REL::Relocation<func_t> func{ REL::RelocationID(968205, 2275035) };  // VR: tested
			return func(this, a_task);
		}

		/**
		 * Cancels a task: at once when it hasn't started or is done, else after its Run. It calls the task's Cancel with a_owner. Nothing
		 * happens in its PostProcess.
		 */
		void CancelTask(IOTask* a_task, void* a_owner)
		{
			using func_t = decltype(&IOManager::CancelTask);
			static REL::Relocation<func_t> func{ REL::RelocationID(768217, 2275037) };  // VR: tested
			return func(this, a_task, a_owner);
		}

		/**
		 * The same without waiting: false for a task that is running, finishing or in its PostProcess. True for one that is canceled already.
		 */
		bool TryCancelTask(IOTask* a_task, void* a_owner)
		{
			using func_t = decltype(&IOManager::TryCancelTask);
			static REL::Relocation<func_t> func{ REL::RelocationID(222421, 2275038) };  // VR: tested
			return func(this, a_task, a_owner);
		}

		/**
		 * Waits while a task runs on the background thread. It doesn't wait for one that is still in the queue.
		 */
		void WaitForTask(IOTask* a_task)
		{
			using func_t = decltype(&IOManager::WaitForTask);
			static REL::Relocation<func_t> func{ REL::RelocationID(820094, 2275039) };  // VR: tested
			return func(this, a_task);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		alignas(8) std::byte unk0000[0x1300];  // 0000 (its vtable pointer at 0000)
#else
		alignas(8) std::byte unk0000[0x1480];  // 0000 (1.10.x's 1.10.163 size; 0x1500 on 1.10.984 and later)
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(IOManager) == 0x1300);
#else
	static_assert(sizeof(IOManager) == 0x1480);
#endif

	/**
	 * A IOTask of the engine's.
	 */
	class __declspec(novtable) QueuedPromoteReferencesTask :
		public IOTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedPromoteReferencesTask };
		static constexpr auto VTABLE{ VTABLE::QueuedPromoteReferencesTask };

		// members
		std::uint8_t              refData[0x18];  // 40 - an array
		BSTArray<ObjectRefHandle> promotedRefs;   // 58
		TESForm*                  owner;          // 70
	};
	static_assert(sizeof(QueuedPromoteReferencesTask) == 0x78);

	/**
	 * A QueuedPromoteReferencesTask of the engine's.
	 */
	class __declspec(novtable) QueuedPromoteLocationReferencesTask :
		public QueuedPromoteReferencesTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedPromoteLocationReferencesTask };
		static constexpr auto VTABLE{ VTABLE::QueuedPromoteLocationReferencesTask };

		// members
		BGSLocation* location;  // 78
	};
	static_assert(sizeof(QueuedPromoteLocationReferencesTask) == 0x80);

	/**
	 * A QueuedPromoteReferencesTask of the engine's.
	 */
	class __declspec(novtable) QueuedPromoteQuestTask :
		public QueuedPromoteReferencesTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedPromoteQuestTask };
		static constexpr auto VTABLE{ VTABLE::QueuedPromoteQuestTask };

		// members
		TESQuest*    quest;                     // 78
		std::uint8_t locationReferences[0x18];  // 80 - an array: the IDs of the references for each location
	};
	static_assert(sizeof(QueuedPromoteQuestTask) == 0x98);

	/**
	 * A QueuedFile of the engine's.
	 */
	class __declspec(novtable) AddCellGrassTask :
		public QueuedFile  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AddCellGrassTask };
		static constexpr auto VTABLE{ VTABLE::AddCellGrassTask };

		// members
		TESObjectCELL* cell;       // 60
		std::int32_t   cellX;      // 68
		std::int32_t   cellY;      // 6C
		bool           cancelled;  // 70
	};
	static_assert(sizeof(AddCellGrassTask) == 0x78);

	/**
	 * A IOTask of the engine's.
	 */
	class __declspec(novtable) CellLoaderTask :
		public IOTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CellLoaderTask };
		static constexpr auto VTABLE{ VTABLE::CellLoaderTask };

		// members
		TESWorldSpace*        worldSpace;       // 40
		std::uint64_t         unk48;            // 48
		std::int32_t          cellX;            // 50
		std::int32_t          cellY;            // 54
		std::uint32_t         unk58;            // 58
		bool                  deferReferences;  // 5C
		bool                  unk5D;            // 5D
		bool                  loadImmediately;  // 5E
		void*                 loader;           // 60 - the ExteriorCellLoader
		NiPointer<QueuedFile> preloadRequest;   // 68
	};
	static_assert(sizeof(CellLoaderTask) == 0x70);

	/**
	 * A QueuedFile of the engine's.
	 */
	class __declspec(novtable) BSFaceGenPendingHeadData :
		public QueuedFile  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFaceGenPendingHeadData };
		static constexpr auto VTABLE{ VTABLE::BSFaceGenPendingHeadData };

		// members
		TESNPC*                    npc;                   // 60
		ObjectRefHandle            actor;                 // 68
		void*                      faceGenGeometry;       // 70
		NiPointer<BSFaceGenNiNode> faceNode;              // 78
		bool                       chargen;               // 80
		bool                       prepareForShaders;     // 81
		bool                       created;               // 82
		bool                       customizationPending;  // 83
		bool                       faceChanged;           // 84
		bool                       updateBodyTint;        // 85
	};
	static_assert(sizeof(BSFaceGenPendingHeadData) == 0x88);

	/**
	 * A BSFaceGenPendingHeadData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) QueuedHead :
		public BSFaceGenPendingHeadData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedHead };
		static constexpr auto VTABLE{ VTABLE::QueuedHead };

		// members
		std::uint8_t unk88[0x8];  // 88
	};
	static_assert(sizeof(QueuedHead) == 0x90);

	/**
	 * A IOTask of the engine's.
	 */
	class __declspec(novtable) AttachDistant3DTask :
		public IOTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttachDistant3DTask };
		static constexpr auto VTABLE{ VTABLE::AttachDistant3DTask };

		// members
		TESObjectREFR*    ref;   // 40
		NiPointer<NiNode> node;  // 48
	};
	static_assert(sizeof(AttachDistant3DTask) == 0x50);

	/**
	 * A IOTask of the engine's.
	 */
	class __declspec(novtable) BSSubBehaviorGraphSingletonData :
		public IOTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSubBehaviorGraphSingletonData };
		static constexpr auto VTABLE{ VTABLE::BSSubBehaviorGraphSingletonData };

		// members
		std::uint8_t            sharedData[0x118];       // 40 - a SharedBehaviorGraphData
		NiPointer<NiRefObject>  subBehaviorHandles;      // 158
		BSTArray<BSFixedString> loadedBehaviorFiles;     // 160
		BSTArray<BSFixedString> animationPaths;          // 178
		BSFixedString           graphName;               // 190
		std::uint64_t           subgraphIdentifier;      // 198
		std::uint16_t           useCount;                // 1A0
		std::uint8_t            id;                      // 1A2
		bool                    finishedLoading;         // 1A3
		bool                    foundSubgraphFilenames;  // 1A4
	};
	static_assert(sizeof(BSSubBehaviorGraphSingletonData) == 0x1A8);

	/**
	 * A IOTask of the engine's.
	 */
	class __declspec(novtable) BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask :
		public IOTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask };
		static constexpr auto VTABLE{ VTABLE::BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask };

		// members
		NiPointer<BSSubBehaviorGraphSingletonData> data;  // 40
	};
	static_assert(sizeof(BSSubBehaviorGraphSingletonDataAddToDeferredDeleterTask) == 0x48);

	/**
	 * A IOTask of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSVMLoadTask :
		public IOTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSVMLoadTask };
		static constexpr auto VTABLE{ VTABLE::BSVMLoadTask };

		// members
		std::uint8_t unk40[0x20];  // 40
	};
	static_assert(sizeof(BSVMLoadTask) == 0x60);

	/**
	 * A QueuedPromoteReferencesTask of the engine's. It adds no fields to QueuedPromoteReferencesTask.
	 */
	class __declspec(novtable) QueuedPromoteLargeReferencesTask :
		public QueuedPromoteReferencesTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedPromoteLargeReferencesTask };
		static constexpr auto VTABLE{ VTABLE::QueuedPromoteLargeReferencesTask };
	};
	static_assert(sizeof(QueuedPromoteLargeReferencesTask) == 0x78);

	/**
	 * A QueuedFile that loads a sound's data, the base of AudioLoadForPlaybackTask and AudioLoadToCacheTask. The
	 * engine's is in an anonymous namespace (RTTI ?A0x...::AudioLoadTask). Both subclasses are allocated 0x68 on every
	 * runtime (1.10.163 942412 / 273229, VR 0x1B50BE0 / 0x1B55830) and freed with 0x68 on 1.10.984/1.11.240.
	 */
	class __declspec(novtable) AudioLoadTask :
		public QueuedFile  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::__AudioLoadTask };
		static constexpr auto VTABLE{ VTABLE::__AudioLoadTask };

		// members
		BSGameSound* sound;  // 60
	};
	static_assert(sizeof(AudioLoadTask) == 0x68);

	/**
	 * The AudioLoadTask that loads a sound to play it. It adds no fields.
	 */
	class __declspec(novtable) AudioLoadForPlaybackTask :
		public AudioLoadTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AudioLoadForPlaybackTask };
		static constexpr auto VTABLE{ VTABLE::AudioLoadForPlaybackTask };
	};
	static_assert(sizeof(AudioLoadForPlaybackTask) == 0x68);

	/**
	 * The AudioLoadTask that loads a sound into the cache. It adds no fields.
	 */
	class __declspec(novtable) AudioLoadToCacheTask :
		public AudioLoadTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AudioLoadToCacheTask };
		static constexpr auto VTABLE{ VTABLE::AudioLoadToCacheTask };
	};
	static_assert(sizeof(AudioLoadToCacheTask) == 0x68);

	/**
	 * An IOTask of the engine's.
	 */
	class __declspec(novtable) BGSParticleObjectCloneTask :
		public IOTask  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSParticleObjectCloneTask };
		static constexpr auto VTABLE{ VTABLE::BGSParticleObjectCloneTask };

		// override (IOTask)
		~BGSParticleObjectCloneTask() override;  // 00
		void Run() override;                     // 02
		void Finish() override;                  // 03
		void Process() override;                 // 05

		// members
		void*                 modelHandle;  // 40
		std::uint32_t         flags;        // 48
		NiPointer<NiAVObject> clone;        // 50
		std::uint32_t         unk58;        // 58
	};
	static_assert(sizeof(BGSParticleObjectCloneTask) == 0x60);

	/**
	 * A QueuedFile of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) QueuedNamedFile :
		public QueuedFile  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::QueuedNamedFile };
		static constexpr auto VTABLE{ VTABLE::QueuedNamedFile };

		// override (QueuedFile)
		~QueuedNamedFile() override;                                         // 00
		bool GetDescription(char* a_buffer, std::uint32_t a_size) override;  // 01

		// members
		std::uint8_t unk60[0x8];  // 60
	};
	static_assert(sizeof(QueuedNamedFile) == 0x68);

	/**
	 * The level of detail, 0 to 2, a model at a place is loaded with: by its distance from the camera less its
	 * radius. 2 while the player's flag for it is set.
	 */
	[[nodiscard]] inline std::uint32_t GetDesiredDegradeLevel(const NiPoint3& a_position, float a_radius)
	{
		using func_t = decltype(&GetDesiredDegradeLevel);
		static REL::Relocation<func_t> func{ REL::RelocationID(363807, 2229495) };  // VR: verified
		return func(a_position, a_radius);
	}
}
