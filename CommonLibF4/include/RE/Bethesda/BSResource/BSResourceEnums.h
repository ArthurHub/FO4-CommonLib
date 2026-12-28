#pragma once

namespace RE::BSResource
{
	enum class ErrorCode : std::uint32_t
	{
		kNone = 0,
		kNotExist = 1,
		kInvalidPath = 2,
		kFileError = 3,
		kInvalidType = 4,
		kMemoryError = 5,
		kBusy = 6,
		kInvalidParam = 7,
		kUnsupported = 8
	};

	enum class SeekMode
	{
		kSet = 0,
		kCurrent = 1,
		kEnd = 2
	};

	struct FileID
	{
	public:
		[[nodiscard]] bool operator==(const FileID&) const noexcept = default;

		// members
		std::uint32_t file = 0;  // 0
		std::uint32_t ext = 0;   // 4
	};
	static_assert(sizeof(FileID) == 0x8);

	struct ID :
		public FileID  // 0
	{
	public:
		[[nodiscard]] bool operator==(const ID&) const noexcept = default;

		// Sets the ID to the one of a path relative to Data (file, extension and folder hashed apart). Start from an empty ID: a
		// path without a folder leaves the folder's hash as it was, and an empty path writes nothing.
		void GenerateFromPath(const char* a_path)
		{
			using func_t = void (*)(ID&, const char*);
			static REL::Relocation<func_t> func{ REL::RelocationID(570861, 2269259) };  // VR: verified
			return func(*this, a_path);
		}

		// members
		std::uint32_t dir = 0;  // 8
	};
	static_assert(sizeof(ID) == 0xC);

	struct Info
	{
	public:
		// members
		REX::W32::FILETIME modifyTime;  // 00
		REX::W32::FILETIME createTime;  // 08
		std::uint64_t      fileSize;    // 10
	};
	static_assert(sizeof(Info) == 0x18);
}
