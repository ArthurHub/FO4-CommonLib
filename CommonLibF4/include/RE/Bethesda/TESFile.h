#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSSystemFile.h"
#include "RE/Bethesda/BSSystemFileAsyncFunctor.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTList.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/NetImmerse/NiFile.h"

struct _SYSTEMTIME;  // NOLINT(bugprone-reserved-identifier)

namespace RE
{
	class Archive;

	class BSSystemFile;

	enum class CHUNK_ID;
	enum class ENUM_FORM_ID;
	// What went wrong in a plugin file's last operation (TESFile::lastError).
	enum class TES_RETURN_CODE
	{
		kNone = 0x0,
		kNotFound = 0x1,
		kNoFile = 0x2,
		kNoForm = 0x3,
		kNoChunk = 0x4,
		kNoID = 0x5,
		kBadFile = 0x6,
		kBadID = 0x7,
		kFormOpen = 0x8,
		kFileOpen = 0x9,
		kWriteFailure = 0xA,
		kInvalidFile = 0xB,
		kFileInUse = 0xC,
		kCreateFailure = 0xD
	};

	class TESForm;
	class TESObjectCELL;

	struct FORM_GROUP;
	struct TESBitArrayFile;

	union _ULARGE_INTEGER;  // NOLINT(bugprone-reserved-identifier)

	class __declspec(novtable) BSFile :
		public NiFile  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFile };
		static constexpr auto VTABLE{ VTABLE::BSFile };

		class PageCache;

		// add
		virtual bool          Open(bool a_unk1, bool a_unk2);           // 09
		virtual bool          OpenByFilePointer(BSSystemFile* a_file);  // 0A
		virtual std::uint64_t GetSize();                                // 0B
		// MSVC lays overloads out in the reverse of their order here, which is the game's
		virtual std::uint32_t ReadString(BSStringT<wchar_t>& a_string, std::uint64_t a_maxLength);   // 0D
		virtual std::uint32_t ReadString(BSStringT<char>& a_string, std::uint64_t a_maxLength);      // 0C
		virtual std::uint64_t GetLine(char* a_buffer, std::uint64_t a_bufferSize, wchar_t a_delim);  // 0E
		// MSVC lays overloads out in the reverse of their order here, which is the game's
		virtual std::uint32_t WriteString(const BSStringT<wchar_t>& a_string, bool a_binary);  // 10
		virtual std::uint32_t WriteString(const BSStringT<char>& a_string, bool a_binary);     // 0F
		virtual bool          Exist();                                                         // 11

		/**
		 * Closes the file and frees its buffer.
		 */
		void Close()
		{
			using func_t = decltype(&BSFile::Close);
			static REL::Relocation<func_t> func{ REL::RelocationID(940676, 2268937) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives the file a read buffer of a_size bytes; false when it can't.
		 */
		[[nodiscard]] bool ChangeBufferSize(std::uint64_t a_size)
		{
			using func_t = decltype(&BSFile::ChangeBufferSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(581658, 2268938) };  // VR: tested
			return func(this, a_size);
		}

		/**
		 * Asks the streamer to read a_size bytes at a_offset ahead; false when the file isn't read through it.
		 */
		[[nodiscard]] bool Prefetch(std::uint64_t a_offset, std::uint64_t a_size, std::uint32_t a_priority)
		{
			using func_t = decltype(&BSFile::Prefetch);
			static REL::Relocation<func_t> func{ REL::RelocationID(710441, 2268954) };  // VR: tested
			return func(this, a_offset, a_size, a_priority);
		}

		/**
		 * Sets the page cache the file reads through and the file's load-order index in it (basePageOffset).
		 * TESFile::SetCompileIndex calls it with the game's plugin page cache.
		 */
		void SetPageCache(BSTSmartPointer<PageCache>& a_pageCache, std::uint8_t a_compileIndex)
		{
			using func_t = decltype(&BSFile::SetPageCache);
			static REL::Relocation<func_t> func{ REL::VariantID(1228290, 2268955, 0x1BD5530) };  // VR: tested
			return func(this, a_pageCache, a_compileIndex);
		}

		/**
		 * Frees the read buffer and allocates one of a_size bytes (bufferAllocSize), none for 0; the read state (pos,
		 * bufferReadSize) is left as it is. ChangeBufferSize resets it.
		 */
		void AllocateBuffer(std::uint64_t a_size)
		{
			using func_t = decltype(&BSFile::AllocateBuffer);
			static REL::Relocation<func_t> func{ REL::RelocationID(1014032, 2268959) };  // VR: verified
			return func(this, a_size);
		}

		/**
		 * Sets good from the system file's state (good after no error or error 3). A good file with a bufferAllocSize but no
		 * buffer gets one; a size of -1 makes it the file's size and reads the whole file in. A BSFile made to read isn't
		 * open until its first read (DoRead calls Open), so before that this sets good false.
		 */
		void CheckIsGood()
		{
			using func_t = decltype(&BSFile::CheckIsGood);
			static REL::Relocation<func_t> func{ REL::RelocationID(762126, 2268958) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets streamerPriority, and reads the file through the I/O streamer (readThroughStreamer) from now on, or no more.
		 * On: only a file opened to read, while the streamer is enabled; it registers the file's name (pathID).
		 */
		void EnableReadThroughStreamer(bool a_enable, std::uint32_t a_priority)
		{
			using func_t = decltype(&BSFile::EnableReadThroughStreamer);
			static REL::Relocation<func_t> func{ REL::RelocationID(515710, 2268935) };  // VR: tested
			return func(this, a_enable, a_priority);
		}

		/**
		 * The read DoRead takes for a file read through the streamer or a page cache: up to a_size bytes at the file's
		 * position into a_buffer, through the read buffer. Returns the bytes read, 0 for a file that isn't good;
		 * trueFilePos is the caller's to move on. The file must be open (Open): DoRead opens it before it calls this.
		 */
		std::uint64_t ReadUsingExtraFeatures(void* a_buffer, std::uint64_t a_size)
		{
			using func_t = decltype(&BSFile::ReadUsingExtraFeatures);
			static REL::Relocation<func_t> func{ REL::RelocationID(696568, 2268956) };  // VR: tested
			return func(this, a_buffer, a_size);
		}

		/**
		 * Writes a_string's characters, with a_withNull its terminating null too. Returns the bytes written.
		 */
		std::uint64_t WriteString(const BSFixedStringCS& a_string, bool a_withNull)
		{
			using func_t = std::uint64_t (BSFile::*)(const BSFixedStringCS&, bool);
			static REL::Relocation<func_t> func{ REL::VariantID(1535595, 2268948, 0x1BD51A0) };  // VR: tested
			return func(this, a_string, a_withNull);
		}

		/**
		 * Writes a_string's wide characters, with a_withNull its terminating null too. Returns the characters written.
		 */
		std::uint64_t WriteString(const BSFixedStringWCS& a_string, bool a_withNull)
		{
			using func_t = std::uint64_t (BSFile::*)(const BSFixedStringWCS&, bool);
			static REL::Relocation<func_t> func{ REL::VariantID(46290, 2268947, 0x1BD5130) };  // VR: tested
			return func(this, a_string, a_withNull);
		}

		// members
		bool                       useAuxBuffer;         // 050
		std::byte*                 auxBuffer;            // 058
		std::int32_t               auxTrueFilePos;       // 060
		std::uint32_t              auxBufferMinIndex;    // 064
		std::uint32_t              auxBufferMaxIndex;    // 068
		char                       fileName[260];        // 06C
		std::size_t                result;               // 170
		std::size_t                ioSize;               // 178
		std::size_t                trueFilePos;          // 180
		std::size_t                fileSize;             // 188
		bool                       virtualAlloc;         // 190
		BSTSmartPointer<PageCache> pageCache;            // 198
		BSSystemFileStreamer::ID   pathID;               // 1A0
		std::uint32_t              streamerPriority;     // 1A4
		std::int8_t                basePageOffset;       // 1A8
		bool                       readThroughStreamer;  // 1A9
	};
	static_assert(sizeof(BSFile) == 0x1B0);

	struct FORM
	{
	public:
		// members
		std::uint32_t form;            // 00
		std::uint32_t length;          // 04
		std::uint32_t flags;           // 08
		TESFormID     formID;          // 0C
		std::uint32_t versionControl;  // 10
		std::uint16_t formVersion;     // 14
		std::uint16_t vcVersion;       // 16
	};
	static_assert(sizeof(FORM) == 0x18);

	struct FILE_HEADER
	{
	public:
		// members
		float         version;     // 0
		std::uint32_t formCount;   // 4
		std::uint32_t nextFormID;  // 8
	};
	static_assert(sizeof(FILE_HEADER) == 0xC);

	class TESFile
	{
	public:
		struct InteriorCellOffsetDataStruct;

		enum class RecordFlag
		{
			kNone = 0,
			kMaster = 1 << 0,
			kAltered = 1 << 1,
			kChecked = 1 << 2,
			kActive = 1 << 3,
			kOptimizedFile = 1 << 4,
			kTempIDOwner = 1 << 5,
			kDelocalized = 1 << 7,
			kPrecalcDataOnly = 1 << 8,
			kSmallFile = 1 << 9
		};

		[[nodiscard]] std::uint8_t     GetCompileIndex() const noexcept { return compileIndex; }
		[[nodiscard]] std::string_view GetFilename() const noexcept { return { filename }; }
		[[nodiscard]] std::uint16_t    GetSmallFileCompileIndex() const noexcept { return smallFileCompileIndex; }
		[[nodiscard]] bool             IsActive() const noexcept { return GetCompileIndex() != 0xFF; }
		[[nodiscard]] bool             IsLight() const noexcept { return flags.all(RecordFlag::kSmallFile); };

		[[nodiscard]] bool CloseTES(bool a_forceClose)
		{
			using func_t = decltype(&TESFile::CloseTES);
			static REL::Relocation<func_t> func{ REL::RelocationID(766555, 2192491) };
			return func(this, a_forceClose);
		}

		[[nodiscard]] bool GetChunkData(void* a_data, std::uint32_t a_maxSize)
		{
			using func_t = bool (TESFile::*)(void*, uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(188910, 2192538) };
			return func(this, a_data, a_maxSize);
		}

		[[nodiscard]] bool GetChunkData(char* a_data)
		{
			return GetChunkData(a_data, 0);
		}

		[[nodiscard]] bool IsFormInMod(TESFormID a_formID) const
		{
			if (!IsLight() && (a_formID >> 24) == compileIndex) {
				return true;
			}
			if (IsLight() && (a_formID >> 24) == 0xFE && ((a_formID & 0x00FFF000) >> 12) == smallFileCompileIndex) {
				return true;
			}
			return false;
		}

		/**
		 * The file that owns a form ID, from the engine's map of owned form IDs (RemoveFromOwnedIDMap takes a file's
		 * out of it); null when no file owns it.
		 */
		[[nodiscard]] static TESFile* GetFileForTempID(TESFormID a_formID)
		{
			using func_t = decltype(&TESFile::GetFileForTempID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1520500, 2192573) };  // VR: tested
			return func(a_formID);
		}

		/**
		 * Makes a_file the owner of a_formID in the engine's map of owned form IDs (GetFileForTempID answers it) and sets
		 * the file's kTempIDOwner flag; RemoveFromOwnedIDMap takes the file's IDs out again.
		 */
		static void AddToOwnedIDMap(TESFormID a_formID, TESFile* a_file)
		{
			using func_t = decltype(&TESFile::AddToOwnedIDMap);
			static REL::Relocation<func_t> func{ REL::VariantID(843085, 2192571, 0x139DB0) };  // VR: tested
			return func(a_formID, a_file);
		}

		[[nodiscard]] std::uint32_t GetTESChunk()
		{
			using func_t = decltype(&TESFile::GetTESChunk);
			static REL::Relocation<func_t> func{ REL::RelocationID(641361, 2192536) };
			return func(this);
		}

		[[nodiscard]] bool NextChunk()
		{
			using func_t = decltype(&TESFile::NextChunk);
			static REL::Relocation<func_t> func{ REL::RelocationID(1252764, 2192537) };
			return func(this);
		}

		[[nodiscard]] bool NextForm(bool a_skipIgnored)
		{
			using func_t = decltype(&TESFile::NextForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(644374, 2192527) };
			return func(this, a_skipIgnored);
		}

		[[nodiscard]] bool NextGroup()
		{
			using func_t = decltype(&TESFile::NextGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(339855, 2192522) };
			return func(this);
		}

		[[nodiscard]] bool OpenTES(char* a_path, const char* a_filename, NiFile::OpenMode a_accessMode, bool a_lock)
		{
			using func_t = bool (TESFile::*)(char*, const char*, NiFile::OpenMode, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(728465, 2192490) };
			return func(this, a_path, a_filename, a_accessMode, a_lock);
		}

		[[nodiscard]] bool OpenTES(NiFile::OpenMode a_accessMode, bool a_lock)
		{
			return OpenTES(path, filename, a_accessMode, a_lock);
		}

		// Address Library IDs of the loader's functions ESL and plugin-limit mods hook (FalloutVRESL, Daytripper).
		static constexpr REL::RelocationID AddToDataHandlerID{ 63159, 2714705 };              // VR: checked
		static constexpr REL::RelocationID GetThreadSafeFileForThreadID{ 1004882, 2192565 };  // VR: checked
		static constexpr REL::RelocationID LoadTESInfoID{ 883999, 2192494 };                  // VR: checked
		static constexpr REL::RelocationID ReadFormHeaderID{ 1583129, 2192562 };              // VR: checked
		static constexpr REL::RelocationID RemoveFromOwnedIDMapID{ 722648, 2192574 };         // VR: checked
		static constexpr REL::VariantID    SetCompileIndexID{ 861150, 2192513, 0x1371A0 };    // VR: checked
		static constexpr REL::RelocationID SetDependenciesCheckedID{ 702680, 2192511 };       // VR: checked

		/**
		 * Adds the file to TESDataHandler's file lists, and a checked file to the compiled files (AddCompiledFile). It runs
		 * while the game loads its data files: a file the handler lists already is left as it is.
		 */
		void AddToDataHandler()
		{
			using func_t = decltype(&TESFile::AddToDataHandler);
			static REL::Relocation<func_t> func{ REL::RelocationID(63159, 2714705) };  // VR: tested
			return func(this);
		}

		/**
		 * Frees the copies GetThreadSafeFileForThread made of this file. Only safe while no other thread reads one:
		 * the loader's background threads read cells through them.
		 */
		void ClearThreadSafeFiles()
		{
			using func_t = decltype(&TESFile::ClearThreadSafeFiles);
			static REL::Relocation<func_t> func{ REL::RelocationID(742356, 2192559) };  // VR: tested
			return func(this);
		}

		/**
		 * Moves the read position to a_form's record in this file; false when the file has no record for it.
		 */
		[[nodiscard]] bool FindForm(TESForm* a_form)
		{
			using func_t = decltype(&TESFile::FindForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(1324254, 2192521) };  // VR: tested
			return func(this, a_form);
		}

		/**
		 * Reads the current chunk's data as a string into a_string. Always true: with an empty chunk, or none, a_string is
		 * left as it was.
		 */
		[[nodiscard]] bool GetChunkString(BSFixedString& a_string)
		{
			using func_t = decltype(&TESFile::GetChunkString);
			static REL::Relocation<func_t> func{ REL::VariantID(1477692, 2192540, 0x1386E0) };  // VR: tested
			return func(this, a_string);
		}

		/**
		 * The offset of an interior cell's record in this file, from the file's offset table; 0 when it has none.
		 * The table holds the interior cells this file overrides: a cell's own file keeps the offset in the cell.
		 */
		[[nodiscard]] std::uint32_t GetInteriorOffsetForCell(TESObjectCELL* a_cell)
		{
			using func_t = decltype(&TESFile::GetInteriorOffsetForCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(442045, 2192496) };  // VR: tested
			return func(this, a_cell);
		}

		/**
		 * The current record's form type (ENUM_FORM_ID), from the record's signature. It reads the record's header
		 * first when none is read yet.
		 */
		[[nodiscard]] std::uint32_t GetTESForm()
		{
			using func_t = decltype(&TESFile::GetTESForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(868686, 2192530) };  // VR: tested
			return func(this);
		}

		/**
		 * The file to read this plugin through on the calling thread: the file itself (its root, for a copy) on the
		 * main thread, otherwise that thread's copy, made with a buffer of a_bufferSize bytes when it has none. It
		 * opens the file first when it is closed.
		 */
		[[nodiscard]] TESFile* GetThreadSafeFile(std::uint32_t a_bufferSize)
		{
			using func_t = decltype(&TESFile::GetThreadSafeFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(1287817, 2192556) };  // VR: tested
			return func(this, a_bufferSize);
		}

		/**
		 * The copy of this file thread a_threadID reads through, made (with a buffer of a_bufferSize bytes) when it
		 * has none. The copy's threadSafeParent is this file; ClearThreadSafeFiles frees the copies.
		 */
		[[nodiscard]] TESFile* GetThreadSafeFileForThread(std::uint32_t a_threadID, std::uint32_t a_bufferSize)
		{
			using func_t = decltype(&TESFile::GetThreadSafeFileForThread);
			static REL::Relocation<func_t> func{ REL::RelocationID(1004882, 2192565) };  // VR: tested
			return func(this, a_threadID, a_bufferSize);
		}

		/**
		 * Reads the file's header record (TES4: version, masters, flags) into this file; a_parentFile may be null (the
		 * engine reads its interiorCellOffsetData). It runs while the game loads its data files: called later, it breaks the loaded data. FalloutVRESL hooks it to read the ESL flag on VR.
		 */
		[[nodiscard]] TES_RETURN_CODE LoadTESInfo(TESFile* a_parentFile)
		{
			using func_t = decltype(&TESFile::LoadTESInfo);
			static REL::Relocation<func_t> func{ REL::RelocationID(883999, 2192494) };  // VR: checked
			return func(this, a_parentFile);
		}

		/**
		 * Reads the header of the chunk at the read position into currentchunkID and actualChunkSize; false at the
		 * end of the record.
		 */
		[[nodiscard]] bool ReadChunkHeader()
		{
			using func_t = decltype(&TESFile::ReadChunkHeader);
			static REL::Relocation<func_t> func{ REL::RelocationID(780539, 2192563) };  // VR: tested
			return func(this);
		}

		/**
		 * Reads the header of the record at the read position into currentform; false at the end of the file.
		 */
		[[nodiscard]] bool ReadFormHeader()
		{
			using func_t = decltype(&TESFile::ReadFormHeader);
			static REL::Relocation<func_t> func{ REL::RelocationID(1583129, 2192562) };  // VR: tested
			return func(this);
		}

		/**
		 * Takes the file's forms out of the map of form IDs the files own. It runs while the game loads its data files: called later, it breaks the loaded data.
		 */
		void RemoveFromOwnedIDMap()
		{
			using func_t = decltype(&TESFile::RemoveFromOwnedIDMap);
			static REL::Relocation<func_t> func{ REL::RelocationID(722648, 2192574) };  // VR: tested
			return func(this);
		}

		/**
		 * Gives the file its load-order index: compileIndex and the top byte of the next form ID. It runs while the game loads its data files: called later, it breaks the loaded data.
		 */
		void SetCompileIndex(std::uint8_t a_index)
		{
			using func_t = decltype(&TESFile::SetCompileIndex);
			static REL::Relocation<func_t> func{ REL::VariantID(861150, 2192513, 0x1371A0) };  // VR: tested
			return func(this, a_index);
		}

		/**
		 * Marks the file's masters checked (kChecked), and theirs; false when one is missing or of a newer version than the
		 * game knows. The file's own mark is its caller's to set. A file that is itself of a newer version loses that mark and
		 * kActive, and is answered with true. It runs while the game loads its data files: called later, it breaks the loaded data.
		 */
		[[nodiscard]] bool SetDependenciesChecked()
		{
			using func_t = decltype(&TESFile::SetDependenciesChecked);
			static REL::Relocation<func_t> func{ REL::RelocationID(702680, 2192511) };  // VR: checked
			return func(this);
		}

		/**
		 * Moves the read position to a_offset (a record's offset in the file) and reads that record's header;
		 * false when there is no record there.
		 */
		[[nodiscard]] bool SetOffset(std::uint32_t a_offset)
		{
			using func_t = decltype(&TESFile::SetOffset);
			static REL::Relocation<func_t> func{ REL::RelocationID(71020, 2192532) };  // VR: tested
			return func(this, a_offset);
		}

		/**
		 * Whether the header's active flag (kActive) is set: the engine's GetActive. IsActive() says whether the file
		 * has a load-order index.
		 */
		[[nodiscard]] bool GetActive() const noexcept
		{
			return flags.all(RecordFlag::kActive);
		}

		/**
		 * The current chunk's offset in the file: the record's (fileoffset), past its 0x18-byte header, plus formoffset.
		 * SetOffsetChunk takes it to come back to the chunk.
		 */
		[[nodiscard]] std::uint32_t GetOffsetChunk() const noexcept
		{
			return fileoffset + static_cast<std::uint32_t>(sizeof(FORM)) + formoffset;
		}

		/**
		 * The current record's data decompressed (decompressedFormBuffer), decompressing it first when the buffer is
		 * empty.
		 */
		[[nodiscard]] char* GetDecompressedBuffer()
		{
			using func_t = decltype(&TESFile::GetDecompressedBuffer);
			static REL::Relocation<func_t> func{ REL::RelocationID(210219, 2192560) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets a_cell's record offset in the file's interior cell offset table (interiorCellOffsetData, which must
		 * exist), adding an entry for the cell's form ID when it has none. GetInteriorOffsetForCell reads it.
		 */
		void SetInteriorOffsetForCell(TESObjectCELL* a_cell, std::uint32_t a_offset)
		{
			using func_t = decltype(&TESFile::SetInteriorOffsetForCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(867076, 2192498) };  // VR: tested
			return func(this, a_cell, a_offset);
		}

		/**
		 * Sets a_cell's temporary-references offset in the file's interior cell offset table (interiorCellOffsetData,
		 * which must exist), adding an entry for the cell's form ID when it has none.
		 */
		void SetTempOffsetForCell(TESObjectCELL* a_cell, std::uint32_t a_offset)
		{
			using func_t = decltype(&TESFile::SetTempOffsetForCell);
			static REL::Relocation<func_t> func{ REL::RelocationID(1492843, 2192497) };  // VR: tested
			return func(this, a_cell, a_offset);
		}

		/**
		 * True for a master file (the header's master flag): .esm and .esl files, and plugins flagged as masters.
		 */
		[[nodiscard]] bool IsMaster() const noexcept
		{
			return flags.all(RecordFlag::kMaster);
		}

		/**
		 * True while the file has a file on disk open: the engine's TESFile::IsOpen.
		 */
		[[nodiscard]] bool IsOpen() const noexcept
		{
			return file != nullptr;
		}

		/**
		 * Gives a_formID, a form ID local to this file (its top byte the master index), this file's load order index:
		 * 0xFE, the light file's index and the low 12 bits for a light file; the compile index in the top byte otherwise.
		 */
		void AdjustFormIDFileIndex(TESFormID& a_formID) const noexcept
		{
			a_formID &= 0x00FFFFFF;
			if (IsLight()) {
				a_formID = 0xFE000000 | (static_cast<TESFormID>(smallFileCompileIndex) << 12) | (a_formID & 0xFFF);
			} else {
				a_formID |= static_cast<TESFormID>(compileIndex) << 24;
			}
		}

		/**
		 * The file a_index names in this file's own list: 0 is the file itself, 1 to masterCount its masters (from
		 * masterPtrs, null before the masters are resolved); null past the last master.
		 */
		[[nodiscard]] TESFile* GetIndexFile(std::uint32_t a_index) const noexcept
		{
			if (a_index > masterCount) {
				return nullptr;
			}
			if (a_index == 0) {
				return const_cast<TESFile*>(this);
			}
			return masterPtrs ? masterPtrs[a_index - 1] : nullptr;
		}

		/**
		 * The file a thread-safe copy was made from, following the parents to the first: null for a file that is no copy.
		 */
		[[nodiscard]] TESFile* GetThreadSafeParent() const noexcept
		{
			auto* parent = threadSafeParent;
			while (parent && parent->threadSafeParent) {
				parent = parent->threadSafeParent;
			}
			return parent;
		}

		[[nodiscard]] bool IsChecked() const noexcept { return flags.all(RecordFlag::kChecked); }
		[[nodiscard]] bool IsDelocalized() const noexcept { return flags.all(RecordFlag::kDelocalized); }
		[[nodiscard]] bool IsOptimizedFile() const noexcept { return flags.all(RecordFlag::kOptimizedFile); }

		/**
		 * Marks the file checked, as the load order's check box does; unchecking also clears kActive.
		 */
		void SetChecked(bool a_checked) noexcept
		{
			if (a_checked) {
				flags.set(RecordFlag::kChecked);
			} else {
				flags.reset(RecordFlag::kChecked, RecordFlag::kActive);
			}
		}

		/**
		 * Fills masterPtrs from a_files, the loaded files, by the names in masters; false when a master isn't among them.
		 * It runs while the game loads its data files and makes a thread's copy of a file: called later on a loaded
		 * file, it replaces the list the loaded data was read with. Hook GenIndexTableID instead.
		 */
		bool GenIndexTable(BSSimpleList<TESFile*>* a_files, bool a_unk2)
		{
			using func_t = decltype(&TESFile::GenIndexTable);
			static REL::Relocation<func_t> func{ GenIndexTableID };
			return func(this, a_files, a_unk2);
		}

		static constexpr REL::RelocationID GenIndexTableID{ 1371515, 2192502 };  // VR: checked

		/**
		 * Moves to the next record (past a group's header, or past the current record), reads its header and gives
		 * true; false at the end of the file.
		 */
		bool GetNextForm()
		{
			using func_t = decltype(&TESFile::GetNextForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(975757, 2192528) };  // VR: tested
			return func(this);
		}

		/**
		 * Moves to the chunk at a_offset (an offset in the file, inside the current record) and reads its header; false
		 * when it is past the record (the current form is cleared then), for a compressed record, or on a read error.
		 */
		bool SetOffsetChunk(std::uint32_t a_offset)
		{
			using func_t = decltype(&TESFile::SetOffsetChunk);
			static REL::Relocation<func_t> func{ REL::RelocationID(668866, 2192533) };  // VR: tested
			return func(this, a_offset);
		}

		/**
		 * Goes back to the start of the file and clears the current form; with a_readHeader it reads the header record
		 * (TES4) and its first chunk.
		 */
		void TESRewind(bool a_readHeader)
		{
			using func_t = decltype(&TESFile::TESRewind);
			static REL::Relocation<func_t> func{ REL::RelocationID(1096742, 2192525) };  // VR: tested
			return func(this, a_readHeader);
		}

		/**
		 * Goes back to the current record's first chunk and reads its header; false when there is none.
		 */
		bool TESRewindChunk()
		{
			using func_t = decltype(&TESFile::TESRewindChunk);
			static REL::Relocation<func_t> func{ REL::RelocationID(737725, 2192526) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes a_size bytes to a file open for writing; kWriteFailure (also in lastError) when fewer were written.
		 */
		TES_RETURN_CODE EasyWrite(const void* a_data, std::uint32_t a_size)
		{
			using func_t = decltype(&TESFile::EasyWrite);
			static REL::Relocation<func_t> func{ REL::RelocationID(445237, 2192566) };  // VR: tested
			return func(this, a_data, a_size);
		}

		/**
		 * Closes the innermost open group of a file open for writing: writes the group's size into its header, then
		 * CloseGroup.
		 */
		void EndGroup()
		{
			using func_t = decltype(&TESFile::EndGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(128940, 2192518) };  // VR: tested
			return func(this);
		}

		/**
		 * Drops the innermost group from the file's list of open groups (groups), without writing anything.
		 */
		void CloseGroup()
		{
			using func_t = decltype(&TESFile::CloseGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(194999, 2192520) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets compileIndex to 0xFF, no load-order index (the engine's ClearCompileIndex, which VR inlines).
		 */
		void ClearCompileIndex() noexcept
		{
			compileIndex = 0xFF;
		}

		/**
		 * Writes a chunk of a_size bytes of a_data to the form record a file open for writing has open (an XXXX chunk
		 * first for more than 0xFFFF bytes). kWriteFailure (also in lastError) when not all were written.
		 */
		TES_RETURN_CODE AddChunk(CHUNK_ID a_chunkID, const void* a_data, std::uint32_t a_size)
		{
			using func_t = decltype(&TESFile::AddChunk);
			static REL::Relocation<func_t> func{ REL::VariantID(824665, 2192545, 0x1389F0) };  // VR: tested
			return func(this, a_chunkID, a_data, a_size);
		}

		/**
		 * Writes a_form's saved record to a file open for writing: the groups it belongs in (StartAndEndGroupsForForm),
		 * then the save buffer a form's save filled at the file's end, which it frees.
		 */
		TES_RETURN_CODE AddTESForm(TESForm* a_form)
		{
			using func_t = decltype(&TESFile::AddTESForm);
			static REL::Relocation<func_t> func{ REL::VariantID(852041, 2192542, 0x1387B0) };  // VR: tested
			return func(this, a_form);
		}

		/**
		 * Gives the open file a read buffer of a_size bytes (bufferAllocSize): -3 the size a setting gives in MB, -2
		 * 64 KB, -1 64 KB for most files. The BSFile caps its own buffer at the file's size (at least 0x2800 bytes) unless
		 * it reads through the streamer or a page cache. False when the BSFile can't have it.
		 */
		bool ChangeBufferSize(std::int32_t a_size)
		{
			using func_t = decltype(&TESFile::ChangeBufferSize);
			static REL::Relocation<func_t> func{ REL::RelocationID(352143, 2192567) };  // VR: tested
			return func(this, a_size);
		}

		/**
		 * Frees the master name lists (masters, mastersData) and their names.
		 */
		void ClearMasterLists()
		{
			using func_t = decltype(&TESFile::ClearMasterLists);
			static REL::Relocation<func_t> func{ REL::VariantID(1471546, 2192564, 0x139570) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends the form record StartForm opened in a file open for writing: writes its header again with the data's
		 * size (saveform), then moves to the file's end. kWriteFailure (also in lastError) on a short write.
		 */
		TES_RETURN_CODE CloseForm()
		{
			using func_t = decltype(&TESFile::CloseForm);
			static REL::Relocation<func_t> func{ REL::VariantID(1249821, 2192546, 0x138B20) };  // VR: tested
			return func(this);
		}

		/**
		 * Copies the current record into a_buffer of a_size bytes: its 0x18-byte header (currentform), then its data read
		 * at fileoffset + 0x18. fileoffset is the record's offset, which the record seekers set and GetFormAtOffset
		 * doesn't. Returns the bytes copied, 0 when it doesn't fit, nothing could be read or the read was short.
		 */
		std::uint32_t CopyCurrentFormToBuffer(void* a_buffer, std::uint32_t a_size)
		{
			using func_t = decltype(&TESFile::CopyCurrentFormToBuffer);
			static REL::Relocation<func_t> func{ REL::VariantID(388792, 2192535, 0x138270) };  // VR: tested
			return func(this, a_buffer, a_size);
		}

		/**
		 * Reads and inflates the current record's data into decompressedFormBuffer, for a record flagged compressed
		 * (0x40000); other records are left alone. The chunk readers call it.
		 */
		void DecompressCurrentForm()
		{
			using func_t = decltype(&TESFile::DecompressCurrentForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(116758, 2192561) };  // VR: tested
			return func(this);
		}

		/**
		 * Destroys and frees every TESFile in a_files and empties the list (TESDataHandler's teardown).
		 */
		static void DeleteFileList(BSSimpleList<TESFile*>* a_files)
		{
			using func_t = decltype(&TESFile::DeleteFileList);
			static REL::Relocation<func_t> func{ REL::RelocationID(423950, 2192555) };  // VR: tested
			return func(a_files);
		}

		/**
		 * Closes the file (CloseTES(false)) and deletes it from disk (path, then filename); true when it was deleted.
		 */
		bool DeleteTES()
		{
			using func_t = decltype(&TESFile::DeleteTES);
			static REL::Relocation<func_t> func{ REL::VariantID(739156, 2192492, 0x135800) };  // VR: tested
			return func(this);
		}

		/**
		 * The file's creation time (fileInfo), as local time; false when it can't be converted.
		 */
		bool GetCreateTime(::_SYSTEMTIME* a_time)
		{
			using func_t = decltype(&TESFile::GetCreateTime);
			static REL::Relocation<func_t> func{ REL::VariantID(1119444, 2192499, 0x1363B0) };  // VR: tested
			return func(this, a_time);
		}

		/**
		 * The form type of the record at a_offset (its signature's), reading its header there; kNONE when there is no
		 * record. It gives no form.
		 */
		ENUM_FORM_ID GetFormAtOffset(std::uint32_t a_offset)
		{
			using func_t = decltype(&TESFile::GetFormAtOffset);
			static REL::Relocation<func_t> func{ REL::VariantID(1359382, 2192534, 0x138220) };  // VR: tested
			return func(this, a_offset);
		}

		/**
		 * The file's last write time (fileInfo), as local time; false when it can't be converted.
		 */
		bool GetLastWriteTime(::_SYSTEMTIME* a_time)
		{
			using func_t = decltype(&TESFile::GetLastWriteTime);
			static REL::Relocation<func_t> func{ REL::VariantID(1292259, 2192500, 0x1363F0) };  // VR: tested
			return func(this, a_time);
		}

		/**
		 * With no current record: reads the record header at the file's position (ReadFormHeader) and its first chunk's
		 * header (ReadChunkHeader). A current record is left as it is.
		 */
		void GetTESFormNoRet()
		{
			using func_t = decltype(&TESFile::GetTESFormNoRet);
			static REL::Relocation<func_t> func{ REL::VariantID(696543, 2192529, 0x137EE0) };  // VR: tested
			return func(this);
		}

		/**
		 * The form type the engine's map of transient form IDs holds for a_formID; kNONE when it has none.
		 */
		[[nodiscard]] static ENUM_FORM_ID GetTypeForTransientFormID(std::uint32_t a_formID)
		{
			using func_t = decltype(&TESFile::GetTypeForTransientFormID);
			static REL::Relocation<func_t> func{ REL::RelocationID(338460, 2192569) };  // VR: tested
			return func(a_formID);
		}

		/**
		 * Gives a_form the current record's form type, flags and form ID, and this file as its source (TESForm::SetFile);
		 * it reads the record's header first when there is no current record. The form's own load reads the chunks.
		 */
		void LoadForm(TESForm* a_form)
		{
			using func_t = decltype(&TESFile::LoadForm);
			static REL::Relocation<func_t> func{ REL::VariantID(1183915, 2192544, 0x138950) };  // VR: tested
			return func(this, a_form);
		}

		/**
		 * GenIndexTable on a_files, then whether every master in masterPtrs is checked (kChecked); false for a file
		 * without masters. GenIndexTable's warning holds: run it on a loaded file only on a copy.
		 */
		bool MastersChecked(BSSimpleList<TESFile*>* a_files)
		{
			using func_t = decltype(&TESFile::MastersChecked);
			static REL::Relocation<func_t> func{ REL::VariantID(1465159, 2192501, 0x136430) };  // VR: tested
			return func(this, a_files);
		}

		/**
		 * Puts a copy of the group header a_group first in groups, the open groups of a file open for writing; it
		 * writes nothing. The group's file offset (past the header) is the caller's to set.
		 */
		void OpenGroup(FORM* a_group)
		{
			using func_t = decltype(&TESFile::OpenGroup);
			static REL::Relocation<func_t> func{ REL::RelocationID(913214, 2192519) };  // VR: tested
			return func(this, a_group);
		}

		/**
		 * Makes a_file the file's open BSFile (file), with fileoffset its position and filesize its size.
		 */
		void SetFile(BSFile* a_file)
		{
			using func_t = decltype(&TESFile::SetFile);
			static REL::Relocation<func_t> func{ REL::VariantID(396485, 2192558, 0x138FB0, 4476853) };  // VR: tested
			return func(this, a_file);
		}

		/**
		 * Copies a_name into filename; false for null or a name of MAX_PATH characters or more.
		 */
		bool SetFilename(const char* a_name)
		{
			using func_t = decltype(&TESFile::SetFilename);
			static REL::Relocation<func_t> func{ REL::VariantID(240622, 2192541, 0x138760) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * Closes the open groups of a file open for writing that a_form doesn't belong in (writing their sizes) and
		 * writes the headers of the groups it belongs in that aren't open. Nothing for the header form (TES4).
		 */
		void StartAndEndGroupsForForm(TESForm* a_form)
		{
			using func_t = decltype(&TESFile::StartAndEndGroupsForForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(73993, 2192523) };  // VR: tested
			return func(this, a_form);
		}

		/**
		 * Starts a_form's record in a file open for writing: its groups (StartAndEndGroupsForForm), then a header with
		 * its type, flags and form ID at the file's end (saveform). CloseForm ends it. kWriteFailure on a short write.
		 */
		TES_RETURN_CODE StartForm(TESForm* a_form)
		{
			using func_t = decltype(&TESFile::StartForm);
			static REL::Relocation<func_t> func{ REL::VariantID(931577, 2192543, 0x138860) };  // VR: tested
			return func(this, a_form);
		}

		/**
		 * Whether a_file may load a temporary form ID: no file owns the ID, or a_file does. False when another file
		 * owns it.
		 */
		[[nodiscard]] static bool GetTempIDCanLoadFromFile(std::uint32_t a_formID, TESFile* a_file)
		{
			using func_t = decltype(&TESFile::GetTempIDCanLoadFromFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(1268081, 2192572) };  // VR: checked
			return func(a_formID, a_file);
		}

		// members
		REX::EnumSet<TES_RETURN_CODE, std::int32_t> lastError;                        // 000
		TESFile*                                    threadSafeParent;                 // 008
		BSTHashMap<std::uint32_t, TESFile*>         threadSafeFileMap;                // 010
		BSTSmartPointer<BSFile::PageCache>          pageCache;                        // 040
		BSFile*                                     lockedFile;                       // 048
		BSFile*                                     file;                             // 050
		TESBitArrayFile*                            formUserDataBitArray;             // 058
		TESBitArrayFile*                            formVersionBitArray;              // 060
		TESBitArrayFile*                            formIDBitArray;                   // 068
		char                                        filename[REX::W32::MAX_PATH];     // 070
		char                                        path[REX::W32::MAX_PATH];         // 174
		char*                                       buffer;                           // 278
		std::uint32_t                               bufferAllocSize;                  // 280
		std::uint32_t                               firstCellOffset;                  // 284
		std::uint32_t                               currCellOffset;                   // 288
		TESObjectCELL*                              currCell;                         // 290
		std::uint32_t                               currRefOffset;                    // 298
		FORM                                        currentform;                      // 29C
		REX::EnumSet<CHUNK_ID, std::int32_t>        currentchunkID;                   // 2B4
		std::uint32_t                               actualChunkSize;                  // 2B8
		std::uint32_t                               filesize;                         // 2BC
		std::uint32_t                               fileoffset;                       // 2C0
		std::uint32_t                               formoffset;                       // 2C4
		std::uint32_t                               chunkoffset;                      // 2C8
		FORM                                        saveform;                         // 2CC
		std::uint32_t                               saveformoffset;                   // 2E4
		std::uint32_t                               savechunkoffset;                  // 2E8
		BSSimpleList<FORM_GROUP*>                   groups;                           // 2F0
		bool                                        hasGroups;                        // 300
		BSSystemFile::Info                          fileInfo;                         // 308
		FILE_HEADER                                 fileHeaderInfo;                   // 328
		REX::EnumSet<RecordFlag, std::uint32_t>     flags;                            // 334
		BSSimpleList<char*>                         masters;                          // 338
		BSSimpleList<_ULARGE_INTEGER*>              mastersData;                      // 348
		std::uint32_t                               masterCount;                      // 358
		TESFile**                                   masterPtrs;                       // 360
		REX::W32::FILETIME                          deletedFormTime;                  // 368
		std::uint8_t                                compileIndex;                     // 370
		std::uint16_t                               smallFileCompileIndex;            // 372
		BSStringT<char>                             createdBy;                        // 378
		BSStringT<char>                             summary;                          // 388
		char*                                       decompressedFormBuffer;           // 398
		std::uint32_t                               decompressedFormBufferSize;       // 3A0
		void*                                       reservedDecompressionBuffer;      // 3A8
		std::uint32_t                               reservedDecompressionBufferSize;  // 3B0
		BSTArray<InteriorCellOffsetDataStruct>*     interiorCellOffsetData;           // 3B8
	};
	static_assert(sizeof(TESFile) == 0x3C0);

	/**
	 * A BSFile of the engine's.
	 */
	class __declspec(novtable) ArchiveFile :
		public BSFile  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ArchiveFile };
		static constexpr auto VTABLE{ VTABLE::ArchiveFile };

		// members
		Archive*     archive;        // 1B0 - counted
		std::int64_t archiveOffset;  // 1B8
	};
	static_assert(sizeof(ArchiveFile) == 0x1C0);

	/**
	 * A ArchiveFile of the engine's.
	 */
	class __declspec(novtable) CompressedArchiveFile :
		public ArchiveFile  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CompressedArchiveFile };
		static constexpr auto VTABLE{ VTABLE::CompressedArchiveFile };

		// members
		void*         zStream;                     // 1C0
		char*         uncompressedBuffer;          // 1C8
		std::uint64_t uncompressedFileSize;        // 1D0
		std::uint64_t uncompressedBufferSize;      // 1D8
		std::uint64_t uncompressedBufferPosition;  // 1E0
		std::uint64_t uncompressedBufferReadSize;  // 1E8
	};
	static_assert(sizeof(CompressedArchiveFile) == 0x1F0);

	/**
	 * Only what is nested in it is declared.
	 */
	class BSFile::PageCache
	{
	public:
		class PhysReadType;

		/**
		 * Asks the streamer for a part of a file ahead of its use. The size comes before the offset.
		 */
		void PrefetchAt(BSSystemFile& a_file, std::uint8_t a_stream, const BSSystemFileStreamer::ID& a_id, std::uint64_t a_size, std::uint64_t a_offset, std::uint32_t a_priority)
		{
			using func_t = decltype(&PageCache::PrefetchAt);
			static REL::Relocation<func_t> func{ REL::RelocationID(491130, 2268930) };  // VR: checked
			return func(this, a_file, a_stream, a_id, a_size, a_offset, a_priority);
		}

		/**
		 * The destructor: gives the pages back to the system and closes the file. The smart pointers' release calls
		 * it, then frees the memory.
		 */
		void dtor()
		{
			using func_t = decltype(&PageCache::dtor);
			static REL::Relocation<func_t> func{ REL::RelocationID(719458, 2268966) };  // VR: checked
			return func(this);
		}
	};

	/**
	 * A BSSystemFileAsyncFunctor of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSFile::PageCache::PhysReadType :
		public BSSystemFileAsyncFunctor  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFile__PageCache__PhysReadType };
		static constexpr auto VTABLE{ VTABLE::BSFile__PageCache__PhysReadType };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(BSFile::PageCache::PhysReadType) == 0x38);
}
