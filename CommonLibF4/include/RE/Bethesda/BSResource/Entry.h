#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSTMessageQueue.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	namespace BSResource
	{
		class IEntryDB;
		class Location;
		class Stream;

		template <class T>
		class EntryDB;

		struct DAP
		{
		public:
		};
		static_assert(std::is_empty_v<DAP>);

		class EntryBase
		{
		public:
			// members
			ID                            name;    // 00
			BSTAtomicValue<std::uint32_t> ctrl;    // 0C
			BSTSmartPointer<Stream>       stream;  // 10
		};
		static_assert(sizeof(EntryBase) == 0x18);

		class EntryDBBaseUtil
		{
		public:
			static bool ReleaseEntryAction(EntryBase* a_entry)
			{
				using func_t = decltype(&EntryDBBaseUtil::ReleaseEntryAction);
				static REL::Relocation<func_t> func{ REL::RelocationID(777279, 2269463) };
				return func(a_entry);
			}

			// The request a database's request step hands back to its caller (a dword the actions set to 0 or 1).
			enum class RequestAction : std::uint32_t
			{
			};

			/**
			 * The request step of the entry state machine (ctrl's top bits): counts a request on a_entry and asks its stream
			 * to prefetch at a_priority << 8 | resourcePriorityBase. Sets a_action; returns the engine's step code: 6 when it is or was
			 * requested or is being loaded, 0 when it is loaded, 1 when there is nowhere to load it from.
			 */
			std::uint32_t RequestEntryAction(EntryBase* a_entry, RequestAction& a_action, std::uint32_t a_priority)
			{
				using func_t = decltype(&EntryDBBaseUtil::RequestEntryAction);
				static REL::Relocation<func_t> func{ REL::RelocationID(807736, 2269457) };  // VR: checked
				return func(this, a_entry, a_action, a_priority);
			}

			/**
			 * The demand step: makes a_entry's stream for a_name from rootLocation (GetOrCreateEntryStream) into a_stream when
			 * the entry's state lets it, and sets a_action. kNone when the entry is taken for loading or loaded already, kNotExist when
			 * there is no stream for it.
			 */
			ErrorCode DemandEntryAction(const char* a_name, EntryBase* a_entry, BSTSmartPointer<Stream>& a_stream, RequestAction& a_action, bool a_searchIfNoStream)
			{
				using func_t = decltype(&EntryDBBaseUtil::DemandEntryAction);
				static REL::Relocation<func_t> func{ REL::RelocationID(1125456, 2269458) };  // VR: checked
				return func(this, a_name, a_entry, a_stream, a_action, a_searchIfNoStream);
			}

			/**
			 * Puts a_entry's state bits (ctrl's top five) to 0x30000000 after a demand, keeping the low 27 bits.
			 */
			static void PostDemandEntryAction(EntryBase* a_entry)
			{
				using func_t = decltype(&EntryDBBaseUtil::PostDemandEntryAction);
				static REL::Relocation<func_t> func{ REL::RelocationID(127278, 2269459) };  // VR: tested
				return func(a_entry);
			}

			/**
			 * Finds a_entry's file by its name ID in the archives' index, else makes the stream for a_name from a_location; sets
			 * a_stream and a_entry's stream. kInvalidPath for a null name.
			 */
			[[nodiscard]] static ErrorCode GetOrCreateEntryStream(EntryBase* a_entry, const char* a_name, Location* a_location, BSTSmartPointer<Stream>& a_stream)
			{
				using func_t = decltype(&EntryDBBaseUtil::GetOrCreateEntryStream);
				static REL::Relocation<func_t> func{ REL::RelocationID(33727, 2269460) };  // VR: tested
				return func(a_entry, a_name, a_location, a_stream);
			}

			/**
			 * The queued-load step: skips a dead entry when allowDeadLoadSkipping is set, else makes its stream for a_name from
			 * rootLocation into a_stream. Returns the engine's step code (0, 1, 2). Never comes back for an entry nothing has
			 * requested (state bits 0).
			 */
			std::uint32_t LoadEntryFromQueueAction(const char* a_name, EntryBase* a_entry, BSTSmartPointer<Stream>& a_stream, bool a_skipIfBusy)
			{
				using func_t = decltype(&EntryDBBaseUtil::LoadEntryFromQueueAction);
				static REL::Relocation<func_t> func{ REL::RelocationID(990737, 2269461) };  // VR: checked
				return func(this, a_name, a_entry, a_stream, a_skipIfBusy);
			}

			/**
			 * Drops one load count of a_entry: at the last one its ctrl becomes 0x40000000 (loaded) and it returns true, else
			 * the state bits become 0x30000000 with the count less one.
			 */
			static bool PostLoadEntryFromQueueAction(EntryBase* a_entry)
			{
				using func_t = decltype(&EntryDBBaseUtil::PostLoadEntryFromQueueAction);
				static REL::Relocation<func_t> func{ REL::RelocationID(431227, 2269462) };  // VR: tested
				return func(a_entry);
			}

			/**
			 * Marks a_entry for a user-created resource (state 0x20000000) when it is free (state 0 or 0x50000000) and returns
			 * 1; 0 for a loaded entry (0x30000000, 0x40000000), 6 for one in another state. It waits while the state is 0x70000000.
			 */
			static std::uint32_t RequestUserCreateAction(EntryBase* a_entry)
			{
				using func_t = std::uint32_t (*)(EntryBase*);
				static REL::Relocation<func_t> func{ REL::RelocationID(684115, 2269464) };  // VR: tested
				return func(a_entry);
			}

			/**
			 * Takes a_entry for a user-created resource (state bits 0xA0000000) from states 0, 0x10000000, 0x20000000 and
			 * 0x50000000 and returns true; false for a loaded entry. It waits while the state is 0x70000000.
			 */
			static bool DemandUserCreateAction(EntryBase* a_entry)
			{
				using func_t = decltype(&EntryDBBaseUtil::DemandUserCreateAction);
				static REL::Relocation<func_t> func{ REL::RelocationID(670273, 2269466) };  // VR: tested
				return func(a_entry);
			}

			/**
			 * Fails a_entry's load: ctrl 0x30000000 (demanded, no count) becomes 0x40000000 and it returns true; a free or
			 * requested entry gets state bits 0x50000000 (failed), false.
			 */
			static bool TryFailEntryAction(EntryBase* a_entry)
			{
				using func_t = decltype(&EntryDBBaseUtil::TryFailEntryAction);
				static REL::Relocation<func_t> func{ REL::RelocationID(483469, 2269467) };  // VR: tested
				return func(a_entry);
			}

			/**
			 * As TryFailEntryAction, but flushes a_db's loads (FlushLoads up to priority 7) while a_entry is requested or being
			 * loaded, until it settles.
			 */
			static bool ForceWaitAction(EntryBase* a_entry, IEntryDB& a_db)
			{
				using func_t = decltype(&EntryDBBaseUtil::ForceWaitAction);
				static REL::Relocation<func_t> func{ REL::RelocationID(30639, 2269468) };  // VR: tested
				return func(a_entry, a_db);
			}

			/**
			 * Waits until a_entry is settled (state 0, 0x30000000, 0x40000000 or 0x50000000), with a_flush flushing a_db's
			 * loads up to a_maxPriority meanwhile. True at once for a settled entry.
			 */
			static bool WaitForEntry(EntryBase* a_entry, bool a_flush, std::uint32_t a_maxPriority, IEntryDB& a_db)
			{
				using func_t = decltype(&EntryDBBaseUtil::WaitForEntry);
				static REL::Relocation<func_t> func{ REL::RelocationID(1067358, 2269469) };  // VR: tested
				return func(a_entry, a_flush, a_maxPriority, a_db);
			}

			// members
			Location*     rootLocation;           // 00
			std::uint32_t resourcePriorityBase;   // 08
			bool          allowDeadLoadSkipping;  // 0C
		};
		static_assert(sizeof(EntryDBBaseUtil) == 0x10);

		template <class T>
		class EntryQueue
		{
		public:
			// members
			BSNonReentrantSpinLock lock;  // 00
			T*                     head;  // 08
			T**                    tail;  // 10
		};
		static_assert(sizeof(EntryQueue<void>) == 0x18);

		template <class T, std::uint32_t SIZE>
		class EntryBucketQueue
		{
		public:
			// members
			EntryQueue<T>          buckets[SIZE];  // 00
			volatile std::uint32_t step;           // ??
		};
		static_assert(sizeof(EntryBucketQueue<void, 8>) == 0xC8);

		class IEntryDB
		{
		public:
			class NotifyLoadDone
			{
			public:
				virtual ~NotifyLoadDone();  // 00

				// add
				virtual void operator()() = 0;  // 01
			};
			static_assert(sizeof(NotifyLoadDone) == 0x08);

			class PostFlushNotify
			{
			public:
				virtual ~PostFlushNotify();  // 00

				// add
				virtual bool DoOnNotify() = 0;    // 01
				virtual void DoOnFinalize() = 0;  // 02

				/**
				 * Moves state from 0 to 1 (atomically); false when the notify had left state 0 already.
				 */
				bool TryAbort()
				{
					using func_t = decltype(&PostFlushNotify::TryAbort);
					static REL::Relocation<func_t> func{ REL::RelocationID(185584, 2269442) };  // VR: tested
					return func(this);
				}

				/**
				 * Sets state to 2, after a fence: the flush dropped the notify.
				 */
				void Aborted()
				{
					using func_t = decltype(&PostFlushNotify::Aborted);
					static REL::Relocation<func_t> func{ REL::RelocationID(1062797, 2269443) };  // VR: tested
					return func(this);
				}

				// members
				std::uint32_t    state;  // 08
				PostFlushNotify* next;   // 10
			};
			static_assert(sizeof(PostFlushNotify) == 0x18);

			virtual ~IEntryDB();  // 00

			// add
			virtual void          CancelLoads() = 0;                                                     // 01
			virtual void          FlushReleases() = 0;                                                   // 02
			virtual bool          DoLoadIfSameOrBetter(std::uint32_t a_priority) = 0;                    // 03
			virtual void          DoMergeLoadsFromTo(std::uint32_t a_from, std::uint32_t a_to) = 0;      // 04
			virtual std::uint32_t UserFlush(NotifyLoadDone* a_notify, std::uint32_t a_maxPriority) = 0;  // 05

			/**
			 * Whether a_id names a file in the resource directory the entry databases load from. It reads no database:
			 * the engine's member ignores its object.
			 */
			[[nodiscard]] static bool ExistsIn(const ID& a_id)
			{
				using func_t = bool(IEntryDB*, const ID&);
				static REL::Relocation<func_t*> func{ REL::RelocationID(596797, 2269448) };  // VR: tested
				return func(nullptr, a_id);
			}

			/**
			 * Whether the calling thread is the primary loading thread (the one the engine named with
			 * SetPrimaryLoadingThreadID).
			 */
			[[nodiscard]] static bool QIsPrimaryLoadingThread()
			{
				using func_t = decltype(&IEntryDB::QIsPrimaryLoadingThread);
				static REL::Relocation<func_t> func{ REL::RelocationID(22851, 2269454) };  // VR: tested
				return func();
			}

			/**
			 * Whether a thread may wait for a load: a primary loading thread is set and the calling thread isn't it.
			 */
			[[nodiscard]] static bool QCanRequestWait()
			{
				using func_t = decltype(&IEntryDB::QCanRequestWait);
				static REL::Relocation<func_t> func{ REL::RelocationID(1339336, 2269456) };  // VR: tested
				return func();
			}

			/**
			 * Queues a_notify (its state reset) to run after the database's next flush at a_priority (0 to 7).
			 */
			void RegisterPostFlushNotify(PostFlushNotify* a_notify, std::uint32_t a_priority)
			{
				using func_t = decltype(&IEntryDB::RegisterPostFlushNotify);
				static REL::Relocation<func_t> func{ REL::VariantID(1314977, 2269446, 0x1BEC5D0) };  // VR: tested
				return func(this, a_notify, a_priority);
			}

			/**
			 * Runs the notifications queued at a_priority (0 to 7).
			 */
			void FlushPostFlushNotify(std::uint32_t a_priority)
			{
				using func_t = decltype(&IEntryDB::FlushPostFlushNotify);
				static REL::Relocation<func_t> func{ REL::RelocationID(942017, 2269450) };  // VR: tested
				return func(this, a_priority);
			}

			/**
			 * Finishes the database's queued loads up to a_maxPriority through UserFlush, calling a_notify when they are
			 * done, then its post-flush notifications.
			 */
			std::uint32_t FlushLoads(NotifyLoadDone* a_notify, std::uint32_t a_maxPriority)
			{
				using func_t = decltype(&IEntryDB::FlushLoads);
				static REL::Relocation<func_t> func{ REL::RelocationID(144037, 2269451) };  // VR: tested
				return func(this, a_notify, a_maxPriority);
			}

			/**
			 * Runs DoLoadIfSameOrBetter(a_priority) and returns its answer; when that is false and a_flushNotifies is set, it goes
			 * through the eight post-flush queues and calls the request-queued callback after each one that had notifications.
			 */
			bool LoadIfSameOrBetter(std::uint32_t a_priority, bool a_flushNotifies)
			{
				using func_t = decltype(&IEntryDB::LoadIfSameOrBetter);
				static REL::Relocation<func_t> func{ REL::RelocationID(742090, 2269452) };  // VR: tested
				return func(this, a_priority, a_flushNotifies);
			}

			/**
			 * Runs DoMergeLoadsFromTo(a_from, a_to), then joins the post-flush queues of priorities 1 to a_from - a_to into a_to's
			 * queue (the exes count from priority 1, not from a_to + 1). Nothing moves unless a_from > a_to.
			 */
			void MergePrioritiesFromTo(std::uint32_t a_from, std::uint32_t a_to)
			{
				using func_t = decltype(&IEntryDB::MergePrioritiesFromTo);
				static REL::Relocation<func_t> func{ REL::RelocationID(769488, 2269449) };  // VR: tested
				return func(this, a_from, a_to);
			}

			/**
			 * The stream for a_name into a_result: the index's when it has the name (kNone), else a_location's DoCreateStream,
			 * and the location that made it goes into the index for later calls. A loose file's name is relative to Data\:
			 * GlobalPaths finds it, GlobalLocations doesn't. It reads no database (the engine's member ignores it).
			 */
			[[nodiscard]] static ErrorCode GetOrCreateStream(const char* a_name, Location& a_location, BSTSmartPointer<Stream>& a_result)
			{
				using func_t = ErrorCode(IEntryDB*, const char*, Location&, BSTSmartPointer<Stream>&);
				static REL::Relocation<func_t*> func{ REL::VariantID(1488112, 2269447, 0x1BEC610) };  // VR: verified
				return func(nullptr, a_name, a_location, a_result);
			}

			/**
			 * Names the primary loading thread by its thread ID (QIsPrimaryLoadingThread compares with it). The engine sets it
			 * at startup.
			 */
			static void SetPrimaryLoadingThreadID(std::uint32_t a_threadID)
			{
				using func_t = decltype(&IEntryDB::SetPrimaryLoadingThreadID);
				static REL::Relocation<func_t> func{ REL::RelocationID(900836, 2269455) };  // VR: tested
				return func(a_threadID);
			}

			using RequestQueuedCB = void (*)();

			/**
			 * The callback the loaders call after they queue requests: the engine's empty NoOpRequestQueuedCB until
			 * SetRequestQueuedCB installs another (the engine does at startup).
			 */
			[[nodiscard]] static RequestQueuedCB GetRequestQueuedCB()
			{
				static REL::Relocation<RequestQueuedCB*> callback{ REL::RelocationID(557457, 2661445) };  // VR: tested
				return *callback;
			}

			/**
			 * Installs a_callback as the request-queued callback; returns the one it replaces.
			 */
			static RequestQueuedCB SetRequestQueuedCB(RequestQueuedCB a_callback)
			{
				using func_t = decltype(&IEntryDB::SetRequestQueuedCB);
				static REL::Relocation<func_t> func{ REL::RelocationID(993825, 2269453) };  // VR: tested
				return func(a_callback);
			}

			// members
			EntryBucketQueue<PostFlushNotify, 8> postFlushNotifyQueue;
		};
		static_assert(sizeof(IEntryDB) == 0xD0);

		template <class T_Type, class T_EntryDBTraitsCArgs>
		class Entry :
			public EntryBase
		{
		public:
			using U_Type = T_Type;
			using U_EntryDBTraitsCArgs = T_EntryDBTraitsCArgs;

			// members
			Entry<T_Type, T_EntryDBTraitsCArgs>* next;   // 00
			T_Type                               data;   // ??
			std::uint32_t                        flags;  // ??
		};

		template <class T_DBTraits, class T_EntryDB>
		class EntryDBTraits
		{
		public:
			using U_DBTraits = T_DBTraits;
			using U_EntryDB = T_EntryDB;

			class CArgs
			{
			public:
				// members
				T_DBTraits::ArgsType args;  // 00
				BSFixedString        name;  // ??
			};
		};
		static_assert(std::is_empty_v<EntryDBTraits<void, void>>);

		template <class T_Type, class T_EntryDBTraitsCArgs, class T_DAP, std::uint32_t T_SIZE>
		class EntryCacheTraits
		{
		public:
			using U_Entry = Entry<T_Type, T_EntryDBTraitsCArgs>;
		};
		static_assert(std::is_empty_v<EntryCacheTraits<void, void, void, 0>>);

		template <class T_EntryCacheTraits>
		class alignas(0x80) REntryCache
		{
		public:
			using U_EntryCacheTraits = T_EntryCacheTraits;

			// members
			BSTAtomicValue<std::uint32_t> ctrl;            // 00
			T_EntryCacheTraits::U_Entry** table;           // 08
			std::uint32_t                 tableSize;       // 10
			std::uint32_t                 tombstoneCount;  // 14
			std::uint32_t                 active;          // 18
			std::uint32_t                 maxActive;       // 1C
			std::uint32_t                 misses;          // 20
		};

		template <class T_Entry, class T_EntryDB>
		class RHandleType
		{
		public:
			using U_Entry = T_Entry;
			using U_EntryDB = T_EntryDB;

			// members
			T_Entry* entry;  // 00
		};

		template <class T_RHandleType, std::uint32_t T_SIZE>
		class StreamerTraits
		{
		public:
			using U_RHandleType = T_RHandleType;

			struct RBTNodeAccess
			{
			public:
			};
			static_assert(std::is_empty_v<RBTNodeAccess>);

			struct StreamRequest
			{
			public:
				// members
				std::uint64_t   keyHigh;         // 00
				std::uint64_t   keyLow;          // 08
				StreamRequest*  left;            // 10
				StreamRequest*  right;           // 18
				StreamRequest** root;            // 20
				std::uint64_t   parentAndBlack;  // 28
				StreamRequest** tableSlot;       // 30
				void*           entry;           // 38
			};
			static_assert(sizeof(StreamRequest) == 0x40);

			struct StreamRequestKey
			{
			public:
				// members
				const StreamRequest* req;  // 00
			};
			static_assert(sizeof(StreamRequestKey) == 0x08);
		};
		static_assert(std::is_empty_v<StreamerTraits<void, 0>>);

		/**
		 * The loads a database has queued, by priority. T_SIZE is how many requests it holds; each database has its own number
		 * (its DBTraits' kMaxRequests). A request's index in queue.data is its arguments' index in cargs.
		 */
		template <class T_RHandleType, std::uint32_t T_SIZE>
		class alignas(0x80) Streamer
		{
		public:
			using U_RHandleType = T_RHandleType;
			using StreamRequest = typename StreamerTraits<T_RHandleType, T_SIZE>::StreamRequest;

			// members
			StreamRequest*                                               table[T_SIZE * 2];  // 00
			BSTLocklessQueue::ObjMultiProdCons<StreamRequest, T_SIZE, 0> queue;              // ??
			typename T_RHandleType::U_Entry::U_EntryDBTraitsCArgs        cargs[T_SIZE];      // ??
			BSNonReentrantSpinLock                                       schedProtect;       // ??
			alignas(0x40) StreamRequest rescheduleSearchRequest;                             // ??
			BSTAtomicValue<std::uint32_t> IDGen;                                             // ??
			StreamRequest*                root;                                              // ??
			StreamRequest*                lowest;                                            // ??
			StreamRequest*                tombstone;                                         // ??
			std::uint32_t                 tableActive;                                       // ??
		};

		/**
		 * T_EntryDBTraits::U_DBTraits says how large the database is: kMaxRequests is how many loads its streamer holds,
		 * kReleaseBuckets how many queues its releases are spread over.
		 */
		template <class T_EntryDBTraits>
		class EntryDBBase :
			public EntryDBBaseUtil,
			public T_EntryDBTraits::U_DBTraits
		{
		public:
			// members
			REntryCache<EntryCacheTraits<typename T_EntryDBTraits::U_DBTraits::U_Type, typename T_EntryDBTraits::CArgs, DAP, 64>>                                                                                 cache;         // 00
			Streamer<RHandleType<Entry<typename T_EntryDBTraits::U_DBTraits::U_Type, typename T_EntryDBTraits::CArgs>, EntryDB<typename T_EntryDBTraits::U_DBTraits>>, T_EntryDBTraits::U_DBTraits::kMaxRequests> streamer;      // ?? : 80
			EntryBucketQueue<Entry<typename T_EntryDBTraits::U_DBTraits::U_Type, typename T_EntryDBTraits::CArgs>, T_EntryDBTraits::U_DBTraits::kReleaseBuckets>                                                  releaseQueue;  // ??
		};

		template <class T_DBTraits>
		class EntryDB :
			public IEntryDB,
			public EntryDBBase<EntryDBTraits<T_DBTraits, BSResource::EntryDB<T_DBTraits>>>,
			public BSTSingletonSDM<EntryDB<T_DBTraits>>
		{
		public:
			virtual ~EntryDB();  // 00

			// override (IEntryDB)
			virtual void          CancelLoads() override;                                                     // 01
			virtual void          FlushReleases() override;                                                   // 02
			virtual bool          DoLoadIfSameOrBetter(std::uint32_t a_priority) override;                    // 03
			virtual void          DoMergeLoadsFromTo(std::uint32_t a_from, std::uint32_t a_to) override;      // 04
			virtual std::uint32_t UserFlush(NotifyLoadDone* a_notify, std::uint32_t a_maxPriority) override;  // 05
		};
	}
}
