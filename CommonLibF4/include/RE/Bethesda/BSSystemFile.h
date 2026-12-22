#pragma once

namespace RE
{
	namespace BSSystemFileStreamer
	{
		struct ID
		{
		public:
			// members
			std::uint32_t id;  // 0
		};
		static_assert(sizeof(ID) == 0x4);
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
			static REL::Relocation<func_t> func{ REL::RelocationID(165043, 2268775) };  // VR: checked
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1160236, 2268783) };  // VR: checked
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
			static REL::Relocation<func_t> func{ REL::RelocationID(907957, 2268780) };  // VR: tested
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
			static REL::Relocation<func_t> func{ REL::RelocationID(524201, 2268774) };  // VR: tested
			return func(a_path, a_created, a_accessed, a_modified);
		}

		/**
		 * Marks the object invalid (flags 1, file -1) without closing its handle: a caller that owns the handle closes it
		 * first.
		 */
		void Invalidate()
		{
			using func_t = decltype(&BSSystemFile::Invalidate);
			static REL::Relocation<func_t> func{ REL::RelocationID(765915, 2268760) };  // VR: checked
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

		// members
		std::uint32_t flags;  // 00
		void*         file;   // 08
	};
	static_assert(sizeof(BSSystemFile) == 0x10);
}
