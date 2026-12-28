#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSResource/BSResourceEnums.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSThread.h"

namespace RE
{
	class BSSystemFileAsyncFunctor;

	class BSEventFlag;
	class BSSystemFile;

	namespace BSSystemFileStreamer
	{
		struct ID
		{
		public:
			// members
			std::uint32_t id;  // 0
		};
		static_assert(sizeof(ID) == 0x4);

		/**
		 * The engine's I/O streamer: a thread pool that reads files a BSFile reads through it. Its members are not
		 * mapped: only GetSingleton gives one.
		 */
		class Streamer
		{
		public:
			class PhysicalReadThread;
			class ControlThread;
			class StreamerThread;
			/**
			 * The streamer, made on the first call.
			 */
			[[nodiscard]] static Streamer* GetSingleton()
			{
				using func_t = decltype(&Streamer::GetSingleton);
				static REL::Relocation<func_t> func{ REL::RelocationID(1357335, 2268836) };  // VR: tested
				return func();
			}

			/**
			 * Starts the streamer's threads and buffers, or stops and frees them; nothing when it is so already. Main's
			 * startup turns it on: off, a BSFile that reads through it can't read.
			 */
			void Enable(bool a_enable)
			{
				using func_t = decltype(&Streamer::Enable);
				static REL::Relocation<func_t> func{ REL::RelocationID(1577815, 2268829) };  // VR: tested
				return func(this, a_enable);
			}

			/**
			 * Gives a_path its ID in a_id: the one it has, or the next free one. Nothing while the streamer is off.
			 */
			void RegisterPath(ID& a_id, const BSFixedString& a_path)
			{
				using func_t = decltype(&Streamer::RegisterPath);
				static REL::Relocation<func_t> func{ REL::RelocationID(238598, 2268837) };  // VR: tested
				return func(this, a_id, a_path);
			}

			/**
			 * Queues a read of a_size bytes at a_offset of a_file (its path a_id) into a_buffer at a_priority: with a_cache in
			 * 64 KB blocks (1.10.163 and VR through the other Request, 1.10.984 and 1.11.x inline), without it whole, through the
			 * other Request. a_signal counts the blocks done, a_blocks gets their number, a_read the bytes. False when nothing
			 * was queued.
			 */
			bool Request(BSSystemFile* a_file, ID& a_id, void* a_buffer, std::uint64_t a_size, std::uint64_t a_offset, std::uint32_t a_priority,
				std::uint32_t* a_signal, std::uint32_t& a_blocks, std::uint64_t* a_read, bool a_cache, BSEventFlag* a_event)
			{
				using func_t = bool (Streamer::*)(BSSystemFile*, ID&, void*, std::uint64_t, std::uint64_t, std::uint32_t, std::uint32_t*, std::uint32_t&, std::uint64_t*, bool, BSEventFlag*);
				static REL::Relocation<func_t> func{ REL::RelocationID(1472527, 2268842) };  // VR: checked
				return func(this, a_file, a_id, a_buffer, a_size, a_offset, a_priority, a_signal, a_blocks, a_read, a_cache, a_event);
			}

			/**
			 * Queues one block of the read the other Request splits: a_size bytes at a_offset of a_file into a_buffer;
			 * a_signal counts it done, a_read gets the bytes. False when it wasn't queued.
			 */
			bool Request(BSSystemFile* a_file, ID& a_id, void* a_buffer, std::uint64_t a_size, std::uint64_t a_offset, std::uint32_t a_priority,
				std::uint32_t* a_signal, std::uint64_t* a_read, bool a_cache, BSEventFlag* a_event)
			{
				using func_t = bool (Streamer::*)(BSSystemFile*, ID&, void*, std::uint64_t, std::uint64_t, std::uint32_t, std::uint32_t*, std::uint64_t*, bool, BSEventFlag*);
				static REL::Relocation<func_t> func{ REL::RelocationID(646993, 2268843) };  // VR: checked
				return func(this, a_file, a_id, a_buffer, a_size, a_offset, a_priority, a_signal, a_read, a_cache, a_event);
			}

			/**
			 * Queues a prefetch of a_size bytes at a_offset of a_file (its path a_id) at a_priority. 1.10.984 and 1.11.x
			 * have no function of their own: there BSSystemFileStreamer::RequestAt holds it.
			 */
			bool RequestAt(BSSystemFile* a_file, ID& a_id, std::uint64_t a_size, std::uint64_t a_offset, std::uint32_t a_priority, BSEventFlag* a_event)
			{
				using func_t = decltype(&Streamer::RequestAt);
				static REL::Relocation<func_t> func{ REL::RelocationID(366945, 0) };  // VR: checked
				return func(this, a_file, a_id, a_size, a_offset, a_priority, a_event);
			}

			/**
			 * Waits until *a_signal reaches a_count (a Request's blocks), on a_event when given.
			 */
			void WaitOnSignalCount(std::uint32_t* a_signal, std::uint32_t a_count, bool a_useLock, BSEventFlag* a_event)
			{
				using func_t = decltype(&Streamer::WaitOnSignalCount);
				static REL::Relocation<func_t> func{ REL::RelocationID(316643, 2268849) };  // VR: checked
				return func(this, a_signal, a_count, a_useLock, a_event);
			}

			/**
			 * One part of a file in the streamer's memory. Its fields are not mapped.
			 */
			struct Slot;

			/**
			 * Where the table has a page of a file, or the free place it would go to. a_page is the offset by the page
			 * size. The caller holds the streamer's lock. No twin was found on 1.10.984 and later.
			 */
			[[nodiscard]] Slot** FindSlot(std::uint32_t a_fileID, std::uint64_t a_page)
			{
				using func_t = decltype(&Streamer::FindSlot);
				static REL::Relocation<func_t> func{ REL::RelocationID(351502, 0) };  // VR: checked
				return func(this, a_fileID, a_page);
			}

			/**
			 * The loop of the streamer's control thread: orders the waiting reads and hands them to the reading thread,
			 * until the streamer stops.
			 */
			void RunControl()
			{
				using func_t = decltype(&Streamer::RunControl);
				static REL::Relocation<func_t> func{ REL::VariantID(166931, 2268844, 0x1BCCD20) };  // VR: checked
				return func(this);
			}

			/**
			 * The loop of the streamer's reading thread: reads the pages the control thread asks for, until the streamer
			 * stops.
			 */
			void RunPhysicalRead()
			{
				using func_t = decltype(&Streamer::RunPhysicalRead);
				static REL::Relocation<func_t> func{ REL::VariantID(854720, 2268845, 0x1BCD560) };  // VR: checked
				return func(this);
			}

			// members
			void*                                    vtable;                    // 00
			BSTHashMap<BSFixedString, std::uint32_t> registeredPaths;           // 08
			BSTArray<std::uint64_t>                  fileVersions;              // 38
			BSReadWriteLock                          fileVersionLock;           // 50
			std::uint8_t                             controlThread[0x60];       // 58 - a ControlThread
			std::uint8_t                             physicalReadThread[0x60];  // B8 - a PhysicalReadThread
			BSEventFlag                              controlHasWork;            // 118
			BSEventFlag                              physicalHasWork;           // 120
			BSEventFlag                              controlEndPhase;           // 128
			BSCriticalSection                        registerLock;              // 130
			BSCriticalSection                        enableLock;                // 158
			BSCriticalSection                        signalWaitLock;            // 180
			std::uint64_t                            servicedFromCache;         // 1A8 - this and the next three count the reads
			std::uint64_t                            misses;                    // 1B0
			std::uint64_t                            pinHits;                   // 1B8
			std::uint64_t                            pinMisses;                 // 1C0
			std::uint64_t                            uncacheRequestID;          // 1C8
			std::uint64_t                            uncachedHandledID;         // 1D0
			void*                                    controlRequestQueue;       // 1D8
			void*                                    physicalRequestQueue;      // 1E0
			void*                                    completedPhysicalQueue;    // 1E8
			void*                                    cacheEntries;              // 1F0
			void*                                    cacheTable;                // 1F8
			std::uint8_t                             unk200[0x30];              // 200
			void*                                    pageMemory;                // 230
			char*                                    pageMemoryNext;            // 238
			char*                                    pageMemoryEnd;             // 240
			void*                                    activeControl;             // 248
			void*                                    priorityTree;              // 250
			void*                                    lowestPriority;            // 258
			void*                                    fileTree;                  // 260
			std::uint32_t                            currentID;                 // 268
			std::uint32_t                            threadEventTls;            // 26C
			std::uint32_t                            hotEntryCount;             // 270
			bool                                     run;                       // 274
			bool                                     enabled;                   // 275
			bool                                     signaledForWait;           // 276
		};
		static_assert(sizeof(Streamer) == 0x278);

		/**
		 * Wakes the streamer's thread.
		 */
		inline void Signal()
		{
			using func_t = decltype(&Signal);
			static REL::Relocation<func_t> func{ REL::RelocationID(1450714, 2268796) };  // VR: checked
			return func();
		}
	}

	class BSSystemFile
	{
	public:
		struct Info
		{
		public:
			// members
			REX::W32::FILETIME accessTime;  // 00
			REX::W32::FILETIME modifyTime;  // 08
			REX::W32::FILETIME createTime;  // 10
			std::size_t        fileSize;    // 18
		};
		static_assert(sizeof(Info) == 0x20);

		// Where DoSeek's offset counts from: SetFilePointerEx's move methods, passed on as they are.
		enum class SeekMode : std::uint32_t
		{
			kBegin,
			kCurrent,
			kEnd
		};

		/**
		 * Opens a_path (a path the OS takes) with the access and open modes the engine's BSSystemFile uses. Returns
		 * the engine's error code, 0 when the file is open. Disk Cache Enable hooks it. a_accessMode 0 read, 1 read-write,
		 * 2 write; a_openMode 0 or 1 an existing file (1 creates it when missing and appends), 2 create always, 3
		 * truncate, 4 create new. a_unk4 is unused.
		 */
		[[nodiscard]] std::uint32_t DoOpen(const char* a_path, std::uint32_t a_accessMode, std::uint32_t a_openMode, std::uint64_t a_unk4)
		{
			using func_t = decltype(&BSSystemFile::DoOpen);
			static REL::Relocation<func_t> func{ REL::RelocationID(165043, 2268775) };  // VR: tested
			return func(this, a_path, a_accessMode, a_openMode, a_unk4);
		}

		/**
		 * The file's size in a_size; returns the engine's error code, 0 on success.
		 */
		[[nodiscard]] std::uint32_t DoGetSize(std::uint64_t& a_size)
		{
			using func_t = decltype(&BSSystemFile::DoGetSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(548877, 2268782) };  // VR: tested
			return func(this, a_size);
		}

		/**
		 * Writes what the OS buffers for the file to disk; returns the engine's error code, 0 on success.
		 */
		[[nodiscard]] std::uint32_t DoFlush()
		{
			using func_t = decltype(&BSSystemFile::DoFlush);
			static REL::Relocation<func_t> func{ REL::RelocationID(1160236, 2268783) };  // VR: tested
			return func(this);
		}

		/**
		 * Reads up to a_size bytes at the file's position into a_buffer; a_read gets the bytes read. Returns the
		 * engine's error code, 0 on success (6 when the file isn't open).
		 */
		[[nodiscard]] std::uint32_t DoRead(void* a_buffer, std::uint64_t a_size, std::uint64_t& a_read)
		{
			using func_t = decltype(&BSSystemFile::DoRead);
			static REL::Relocation<func_t> func{ REL::RelocationID(762885, 2268776) };  // VR: tested
			return func(this, a_buffer, a_size, a_read);
		}

		/**
		 * Reads up to a_size bytes at a_offset into a_buffer (an OVERLAPPED read: the file's position isn't used);
		 * a_read gets the bytes read, 0 at the end of the file. Returns the engine's error code, 0 on success.
		 */
		[[nodiscard]] std::uint32_t DoReadAt(void* a_buffer, std::uint64_t a_size, std::uint64_t a_offset, std::uint64_t& a_read)
		{
			using func_t = decltype(&BSSystemFile::DoReadAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(669649, 2268777) };  // VR: tested
			return func(this, a_buffer, a_size, a_offset, a_read);
		}

		/**
		 * Writes a_size bytes of a_buffer at the file's position; a_written gets the bytes written. Returns the
		 * engine's error code, 0 on success (6 when the file isn't open).
		 */
		[[nodiscard]] std::uint32_t DoWrite(const void* a_buffer, std::uint64_t a_size, std::uint64_t& a_written)
		{
			using func_t = decltype(&BSSystemFile::DoWrite);
			static REL::Relocation<func_t> func{ REL::RelocationID(44004, 2268778) };  // VR: tested
			return func(this, a_buffer, a_size, a_written);
		}

		/**
		 * Writes a_size bytes of a_buffer at a_offset (an OVERLAPPED write: the file's position isn't used); a_written
		 * gets the bytes written. Returns the engine's error code, 0 on success.
		 */
		[[nodiscard]] std::uint32_t DoWriteAt(const void* a_buffer, std::uint64_t a_size, std::uint64_t a_offset, std::uint64_t& a_written)
		{
			using func_t = decltype(&BSSystemFile::DoWriteAt);
			static REL::Relocation<func_t> func{ REL::VariantID(1533283, 2268779, 0x1BC72A0) };  // VR: tested
			return func(this, a_buffer, a_size, a_offset, a_written);
		}

		/**
		 * Moves the file's position a_offset bytes from a_mode's origin; a_position gets the new position. Returns the
		 * engine's error code, 0 on success (6 when the file isn't open).
		 */
		[[nodiscard]] std::uint32_t DoSeek(std::int64_t a_offset, SeekMode a_mode, std::uint64_t& a_position)
		{
			using func_t = decltype(&BSSystemFile::DoSeek);
			static REL::Relocation<func_t> func{ REL::RelocationID(907957, 2268780) };  // VR: verified
			return func(this, a_offset, a_mode, a_position);
		}

		/**
		 * Ends the file at its position (SetEndOfFile). Returns the engine's error code, 0 on success.
		 */
		[[nodiscard]] std::uint32_t DoSetEndOfFile()
		{
			using func_t = decltype(&BSSystemFile::DoSetEndOfFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(814778, 2268781) };  // VR: tested
			return func(this);
		}

		/**
		 * Cuts a_bytes off the file's end: seeks a_bytes back from the end, then DoSetEndOfFile; the position stays at
		 * the new end. Returns the engine's error code, 0 on success.
		 */
		[[nodiscard]] std::uint32_t DoTruncate(std::uint64_t a_bytes)
		{
			using func_t = decltype(&BSSystemFile::DoTruncate);
			static REL::Relocation<func_t> func{ REL::RelocationID(593166, 2268759) };  // VR: tested
			return func(this, a_bytes);
		}

		/**
		 * The file's times and size in a_info (a size of 0 when it can't be read). Returns the engine's error code,
		 * 0 on success.
		 */
		[[nodiscard]] std::uint32_t DoGetInfo(Info& a_info)
		{
			using func_t = decltype(&BSSystemFile::DoGetInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(1492212, 2268786) };  // VR: tested
			return func(this, a_info);
		}

		/**
		 * Renames a_from to a_to (paths the OS takes). When a_to exists, a_keepExisting fails with 6; otherwise a_to
		 * is deleted and the rename tried again. Returns the engine's error code, 0 on success.
		 */
		static std::uint32_t RenameFile(const char* a_from, const char* a_to, bool a_keepExisting)
		{
			using func_t = decltype(&BSSystemFile::RenameFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(444412, 2268773) };  // VR: tested
			return func(a_from, a_to, a_keepExisting);
		}

		/**
		 * Sets the times of the file at a_path (SetFileTime: a null time is left as it is). Returns the engine's error
		 * code, 0 on success.
		 */
		static std::uint32_t SetTime(const char* a_path, const REX::W32::FILETIME* a_created, const REX::W32::FILETIME* a_accessed, const REX::W32::FILETIME* a_modified)
		{
			using func_t = decltype(&BSSystemFile::SetTime);
			static REL::Relocation<func_t> func{ REL::RelocationID(524201, 2268774) };  // VR: verified
			return func(a_path, a_created, a_accessed, a_modified);
		}

		/**
		 * Marks the object invalid (flags 1, file -1) without closing its handle: a caller that owns the handle closes it
		 * first.
		 */
		void Invalidate()
		{
			using func_t = decltype(&BSSystemFile::Invalidate);
			static REL::Relocation<func_t> func{ REL::RelocationID(765915, 2268760) };  // VR: tested
			return func(this);
		}

		/**
		 * Deletes the file at a_path (a path the OS takes); 0 on success, the engine's error code 6 otherwise. Named as
		 * the engine's symbol is: Windows' DeleteFile macro renames DeleteFile.
		 */
		static std::uint32_t DeleteFileA(const char* a_path)
		{
			using func_t = decltype(&BSSystemFile::DeleteFileA);
			static REL::Relocation<func_t> func{ REL::RelocationID(976525, 2268771) };  // VR: tested
			return func(a_path);
		}

		/**
		 * Copies the file at a_from to a_to (paths the OS takes); with a_failIfExists it fails when a_to exists. 0 on
		 * success, the engine's error code 6 otherwise. Named as the engine's symbol is (Windows' CopyFile macro).
		 */
		static std::uint32_t CopyFileA(const char* a_from, const char* a_to, bool a_failIfExists)
		{
			using func_t = decltype(&BSSystemFile::CopyFileA);
			static REL::Relocation<func_t> func{ REL::VariantID(711174, 2268772, 0x1BC6E00) };  // VR: tested
			return func(a_from, a_to, a_failIfExists);
		}

		/**
		 * Closes the handle (CloseHandle) and leaves file and flags as they are; true when it closed. Invalidate resets
		 * them after.
		 */
		bool DoClose()
		{
			using func_t = decltype(&BSSystemFile::DoClose);
			static REL::Relocation<func_t> func{ REL::RelocationID(1398401, 2268787) };  // VR: tested
			return func(this);
		}

		/**
		 * Hands a failed file operation (a_operation, the engine's FileOperation; a_error its code) on a_path to the
		 * file-error callback, under its lock; the callback's answer, true when none is set.
		 */
		static bool InvokeErrorCallback(const char* a_path, std::uint32_t a_operation, std::int32_t a_error)
		{
			using func_t = decltype(&BSSystemFile::InvokeErrorCallback);
			static REL::Relocation<func_t> func{ REL::VariantID(686522, 2268758, 0x1BC68D0) };  // VR: tested
			return func(a_path, a_operation, a_error);
		}

		/**
		 * Starts a read, and calls the functor when it is done. The buffer and the functor have to live until then.
		 */
		[[nodiscard]] BSResource::ErrorCode DoReadAsync(void* a_buffer, std::uint64_t a_size, std::uint64_t a_offset, BSSystemFileAsyncFunctor& a_functor)
		{
			using func_t = decltype(&BSSystemFile::DoReadAsync);
			static REL::Relocation<func_t> func{ REL::RelocationID(894224, 2268784) };  // VR: checked
			return func(this, a_buffer, a_size, a_offset, a_functor);
		}

		/**
		 * Starts a write, and calls the functor when it is done. The buffer and the functor have to live until then.
		 */
		[[nodiscard]] BSResource::ErrorCode DoWriteAsync(const void* a_buffer, std::uint64_t a_size, std::uint64_t a_offset, BSSystemFileAsyncFunctor& a_functor)
		{
			using func_t = decltype(&BSSystemFile::DoWriteAsync);
			static REL::Relocation<func_t> func{ REL::RelocationID(1412169, 2268785) };  // VR: checked
			return func(this, a_buffer, a_size, a_offset, a_functor);
		}

		// members
		std::uint32_t flags;  // 00
		void*         file;   // 08
	};
	static_assert(sizeof(BSSystemFile) == 0x10);

	namespace BSSystemFileStreamer
	{
		/**
		 * A BSThread of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) Streamer::StreamerThread :
			public BSThread  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSSystemFileStreamer__Streamer__StreamerThread };
			static constexpr auto VTABLE{ VTABLE::BSSystemFileStreamer__Streamer__StreamerThread };

			// override (BSThread)
			~StreamerThread() override;  // 00

			// members
			std::uint8_t unk50[0x10];  // 50
		};
		static_assert(sizeof(Streamer::StreamerThread) == 0x60);

		/**
		 * A StreamerThread of the engine's. It adds no fields.
		 */
		class __declspec(novtable) Streamer::ControlThread :
			public BSSystemFileStreamer::Streamer::StreamerThread  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSSystemFileStreamer__Streamer__ControlThread };
			static constexpr auto VTABLE{ VTABLE::BSSystemFileStreamer__Streamer__ControlThread };
		};
		static_assert(sizeof(Streamer::ControlThread) == 0x60);

		/**
		 * A StreamerThread of the engine's. It adds no fields.
		 */
		class __declspec(novtable) Streamer::PhysicalReadThread :
			public BSSystemFileStreamer::Streamer::StreamerThread  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSSystemFileStreamer__Streamer__PhysicalReadThread };
			static constexpr auto VTABLE{ VTABLE::BSSystemFileStreamer__Streamer__PhysicalReadThread };
		};
		static_assert(sizeof(Streamer::PhysicalReadThread) == 0x60);
	}

	/**
	 * What the exe carries of zlib.
	 */
	namespace zlib
	{
		/**
		 * zlib 1.2.7's inflate, the exe's own copy: a_stream is a z_stream of 0x58 bytes that its inflateInit has set
		 * up.
		 */
		[[nodiscard]] inline std::int32_t inflate(void* a_stream, std::int32_t a_flush)
		{
			using func_t = decltype(&inflate);
			static REL::Relocation<func_t> func{ REL::RelocationID(224011, 2168026) };  // VR: checked
			return func(a_stream, a_flush);
		}

		/**
		 * zlib 1.2.7's inflateInit_: sets a z_stream up for inflate. a_version is "1.2.7", a_streamSize 0x58.
		 */
		[[nodiscard]] inline std::int32_t inflateInit_(void* a_stream, const char* a_version, std::int32_t a_streamSize)
		{
			using func_t = decltype(&inflateInit_);
			static REL::Relocation<func_t> func{ REL::RelocationID(598687, 2168030) };  // VR: tested
			return func(a_stream, a_version, a_streamSize);
		}

		/**
		 * inflateInit_ with the window's size: 8 to 15, negative for data without a header.
		 */
		[[nodiscard]] inline std::int32_t inflateInit2_(void* a_stream, std::int32_t a_windowBits, const char* a_version, std::int32_t a_streamSize)
		{
			using func_t = decltype(&inflateInit2_);
			static REL::Relocation<func_t> func{ REL::RelocationID(346092, 2168029) };  // VR: tested
			return func(a_stream, a_windowBits, a_version, a_streamSize);
		}

		/**
		 * Frees what inflateInit has made.
		 */
		inline std::int32_t inflateEnd(void* a_stream)
		{
			using func_t = decltype(&inflateEnd);
			static REL::Relocation<func_t> func{ REL::RelocationID(1144181, 2168028) };  // VR: tested
			return func(a_stream);
		}

		/**
		 * Makes a stream ready for new data, without freeing what it holds.
		 */
		inline std::int32_t inflateReset(void* a_stream)
		{
			using func_t = decltype(&inflateReset);
			static REL::Relocation<func_t> func{ REL::RelocationID(1555665, 2168031) };  // VR: tested
			return func(a_stream);
		}
	}
}
