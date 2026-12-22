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

		/**
		 * Opens a_path (a path the OS takes) with the access and open modes the engine's BSSystemFile uses. Returns
		 * the engine's error code, 0 when the file is open. Disk Cache Enable hooks it.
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
		 * Closes the file's handle and resets the object.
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
