#pragma once

#include "RE/Bethesda/BSBTreeFile.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSResource.h"
#include "RE/Bethesda/BSResource/Location.h"
#include "RE/Bethesda/BSResource/Stream.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSmallIndexScatterTable.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE::BSResource
{
	class ArchiveFoundStreamCB;
	class Location;

	struct ArchiveRegisteredEvent;
	struct NameFoundEvent;

	namespace Archive2
	{
		// A file opened in an archive.
		class StreamOpenedEvent
		{
		public:
			// members
			BSFixedString streamName;     // 00
			BSFixedString sourceName;     // 08
			std::uint64_t startOffset;    // 10
			std::uint32_t sizeInArchive;  // 18
		};
		static_assert(sizeof(StreamOpenedEvent) == 0x20);
	}

	// No code found in the four exes sends this event: its source is made, registered with and destroyed, nothing more. Crossing
	// 27 cells on 1.11.240 sent none. Don't wait for it.
	inline void RegisterArchiveStreamOpenedEventSink(BSTEventSink<Archive2::StreamOpenedEvent>* a_sink)
	{
		using func_t = decltype(&RegisterArchiveStreamOpenedEventSink);
		static REL::Relocation<func_t> func{ REL::RelocationID(317011, 2269297) };  // VR: checked
		return func(a_sink);
	}

	inline void UnregisterArchiveStreamOpenedEventSink(BSTEventSink<Archive2::StreamOpenedEvent>* a_sink)
	{
		using func_t = decltype(&UnregisterArchiveStreamOpenedEventSink);
		static REL::Relocation<func_t> func{ REL::RelocationID(1194613, 2269298) };  // VR: checked
		return func(a_sink);
	}
}

namespace RE::BSResource::Archive2
{
	class DataReader
	{
	public:
		class DataLoader
		{
		public:
			// members
			MemoryManager::AutoScrapBuffer buffer;           // 00
			BSTSmartPointer<Stream>        stream;           // 08
			std::uint64_t                  initialPosition;  // 10
			std::uint64_t                  position;         // 18
			std::uint64_t                  ioBufferPos;      // 20
			std::uint64_t                  ioBufferEnd;      // 28

			/**
			 * Copies a_size bytes from position on into a_buffer, refilling buffer from a_stream (1 MiB reads at position)
			 * when it runs out. kUnsupported when the stream can't read at a position.
			 */
			ErrorCode GetData(BSTSmartPointer<Stream>& a_stream, void* a_buffer, std::uint64_t a_size)
			{
				using func_t = decltype(&DataLoader::GetData);
				static REL::Relocation<func_t> func{ REL::RelocationID(1266849, 2269402) };  // VR: tested
				return func(this, a_stream, a_buffer, a_size);
			}
		};
		static_assert(sizeof(DataLoader) == 0x30);

		class StringLoader :
			public DataLoader  // 000
		{
		public:
			char          currentString[260];   // 030
			std::uint32_t totalStrings;         // 134
			std::uint32_t nextStringIndex;      // 138
			std::uint16_t currentStringLength;  // 13C

			/**
			 * Reads the next name (a 2-byte length, then its characters) into currentString while nextStringIndex is below
			 * totalStrings.
			 */
			ErrorCode NextString(BSTSmartPointer<Stream>& a_stream)
			{
				using func_t = decltype(&StringLoader::NextString);
				static REL::Relocation<func_t> func{ REL::RelocationID(1101812, 2269409) };  // VR: tested
				return func(this, a_stream);
			}
		};
		static_assert(sizeof(StringLoader) == 0x140);

		// members
		BSTSmartPointer<Stream> stream;        // 00
		DataLoader*             dataLoader;    // 08
		StringLoader*           stringLoader;  // 10
		std::uint32_t           totalFiles;    // 18

		/**
		 * Puts both loaders back at their start (the string loader at string 0) and reads the first name.
		 */
		ErrorCode Reset()
		{
			using func_t = decltype(&DataReader::Reset);
			static REL::Relocation<func_t> func{ REL::RelocationID(609032, 2269267) };  // VR: tested
			return func(this);
		}

		/**
		 * Reads a_size bytes from the data loader through stream.
		 */
		ErrorCode GetData(void* a_buffer, std::uint64_t a_size)
		{
			using func_t = decltype(&DataReader::GetData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1220664, 2269268) };  // VR: tested
			return func(this, a_buffer, a_size);
		}

		/**
		 * Reads the next name through the string loader; kUnsupported when the reader has none.
		 */
		ErrorCode NextString()
		{
			using func_t = decltype(&DataReader::NextString);
			static REL::Relocation<func_t> func{ REL::RelocationID(515639, 2269269) };  // VR: verified
			return func(this);
		}

		/**
		 * The string loader's current name (currentString, currentStringLength characters long); null without one.
		 */
		[[nodiscard]] const char* QCurrentString()
		{
			using func_t = decltype(&DataReader::QCurrentString);
			static REL::Relocation<func_t> func{ REL::RelocationID(1392933, 2269270) };  // VR: tested
			return func(this);
		}

		/**
		 * The current name's length; 0 without a string loader.
		 */
		[[nodiscard]] std::uint16_t QCurrentStringLength()
		{
			using func_t = decltype(&DataReader::QCurrentStringLength);
			static REL::Relocation<func_t> func{ REL::VariantID(688727, 2269271, 0x1BEEAB0) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(DataReader) == 0x20);

	class RegisteredEvent
	{
	public:
		// members
		DataReader    reader;          // 00
		ID            nameID;          // 20
		const char*   nameText;        // 30
		std::uint32_t contentsFormat;  // 38
		std::uint32_t fileCount;       // 3C
	};
	static_assert(sizeof(RegisteredEvent) == 0x40);

	struct ClearRegistryEvent
	{
	public:
	};
	static_assert(std::is_empty_v<ClearRegistryEvent>);

	class __declspec(novtable) Index :
		public BSTEventSink<RegisteredEvent>,    // 0000
		public BSTEventSink<ClearRegistryEvent>  // 0008
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__Archive2__Index };
		static constexpr auto VTABLE{ VTABLE::BSResource__Archive2__Index };

		class Pager;
		struct NameIDAccess;

		// override (BSTEventSink<RegisteredEvent>, BSTEventSink<ClearRegistryEvent>)
		BSEventNotifyControl ProcessEvent(const RegisteredEvent& a_event, BSTEventSource<RegisteredEvent>* a_source) override;        // 01
		BSEventNotifyControl ProcessEvent(const ClearRegistryEvent& a_event, BSTEventSource<ClearRegistryEvent>* a_source) override;  // 01 of the table at 08

		// The ID of ProcessEvent(ClearRegistryEvent), which empties the index: Daytripper hooks it for its extended archive limit.
		static constexpr REL::RelocationID ProcessClearRegistryEventID{ 366360, 2269413 };  // VR: checked

		/**
		 * The index of the archive a_name names in dataFiles, or the count when it isn't there.
		 */
		[[nodiscard]] std::uint32_t GetDataFileIndex(const ID& a_name)
		{
			using func_t = decltype(&Index::GetDataFileIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(721459, 2269403) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * Puts a_stream in dataFiles[a_index] and its async stream in asyncDataFiles; at the end of the list (a_index ==
		 * dataFileCount) it also records a_name in dataFileNameIDs and nameTable and counts the file.
		 */
		void AddDataFile(BSTSmartPointer<Stream>& a_stream, const ID& a_name, std::uint32_t a_index)
		{
			using func_t = decltype(&Index::AddDataFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(270048, 2269366) };  // VR: checked
			return func(this, a_stream, a_name, a_index);
		}

		/**
		 * Adds the entries of an archive's a_reader (a_reader.totalFiles names and records) to the tree, as files of data
		 * file a_index. It runs while an archive registers: called on a registered archive, it adds its entries again.
		 */
		ErrorCode AddDataFromReader(DataReader& a_reader, std::uint32_t a_index)
		{
			using func_t = decltype(&Index::AddDataFromReader);
			static REL::Relocation<func_t> func{ REL::RelocationID(960903, 2269367) };  // VR: checked
			return func(this, a_reader, a_index);
		}

		struct Chunk
		{
		public:
			// members
			std::uint64_t dataFileOffset = 0;    // 00
			std::uint32_t compressedSize = 0;    // 08
			std::uint32_t uncompressedSize = 0;  // 0C
		};
		static_assert(sizeof(Chunk) == 0x10);

		struct Loose
		{
		public:
			// members
			Location*     location = nullptr;  // 00
			BSFixedString nameText;            // 08
		};
		static_assert(sizeof(Loose) == 0x10);

		/**
		 * An entry's fixed part. 1.11.x widens dataFileIndex to 2 bytes for its 1024 data files, which moves every field
		 * after it (Entry::operator=, 1.10.984 and 1.11.x 2269351): the members are 1.10.x's and VR's, the Get functions
		 * read the running game's.
		 */
		struct EntryHeader
		{
		public:
			[[nodiscard]] bool IsChunk() const noexcept { return GetChunkOffsetOrType() != 0; }
			[[nodiscard]] bool IsLoose() const noexcept { return GetChunkOffsetOrType() == 0; }

			[[nodiscard]] std::uint16_t GetDataFileIndex() const noexcept
			{
				return REL::Module::IsAE() ? REL::RelocateMember<const std::uint16_t>(this, 0xC) : dataFileIndex;
			}

			[[nodiscard]] std::uint8_t GetChunkCount() const noexcept
			{
				return REL::RelocateMemberIf<const std::uint8_t>(REL::Module::IsAE(), this, 0xE, 0xD);
			}

			[[nodiscard]] std::uint16_t GetChunkOffsetOrType() const noexcept
			{
				return REL::RelocateMemberIf<const std::uint16_t>(REL::Module::IsAE(), this, 0x10, 0xE);
			}

			// members, 1.10.x's and VR's
			ID            nameID;                 // 00
			std::uint8_t  dataFileIndex = 0;      // 0C - 1.11.x: a std::uint16_t
			std::uint8_t  chunkCount = 0;         // 0D - 1.11.x: 0E
			std::uint16_t chunkOffsetOrType = 0;  // 0E - 1.11.x: 10
		};
		static_assert(sizeof(EntryHeader) == 0x10);

		/**
		 * An entry of the index: its chunk or loose file and its name. 1.11.x's is 0x30, with the union at 18 and
		 * stringName at 28: GetChunk, GetLoose and GetStringName read the running game's.
		 */
		class Entry :
			public EntryHeader  // 00
		{
		public:
			~Entry()
			{
				if (this->IsLoose()) {
					GetLoose().~Loose();
				} else {
					GetChunk().~Chunk();
				}
			}

			[[nodiscard]] Chunk&               GetChunk() noexcept { return REL::RelocateMemberIf<Chunk>(REL::Module::IsAE(), this, 0x18, 0x10); }
			[[nodiscard]] const Chunk&         GetChunk() const noexcept { return REL::RelocateMemberIf<const Chunk>(REL::Module::IsAE(), this, 0x18, 0x10); }
			[[nodiscard]] Loose&               GetLoose() noexcept { return REL::RelocateMemberIf<Loose>(REL::Module::IsAE(), this, 0x18, 0x10); }
			[[nodiscard]] const Loose&         GetLoose() const noexcept { return REL::RelocateMemberIf<const Loose>(REL::Module::IsAE(), this, 0x18, 0x10); }
			[[nodiscard]] BSFixedString&       GetStringName() noexcept { return REL::RelocateMemberIf<BSFixedString>(REL::Module::IsAE(), this, 0x28, 0x20); }
			[[nodiscard]] const BSFixedString& GetStringName() const noexcept { return REL::RelocateMemberIf<const BSFixedString>(REL::Module::IsAE(), this, 0x28, 0x20); }

			// members, 1.10.x's and VR's
			union
			{
				Chunk     chunk;
				Loose     loose;
				std::byte buffer[std::max(sizeof(Chunk), sizeof(Loose))] = {};
			};                         // 10
			BSFixedString stringName;  // 20
		};
		static_assert(sizeof(Entry) == 0x28);

		class CursorWithEntry :
			public BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16>::Cursor  // 000
		{
		public:
			// members
			Entry e;  // 148
		};
		static_assert(sizeof(CursorWithEntry) == 0x170);

		/**
		 * A member on the running game, as GetMember(&Index::dataFileCount). 1.11.x has room for 1024 data files, so read
		 * directly the members behind dataFiles are 1.10.x's and VR's only, and an array returned here is its first 256.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T Index::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T Index::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.x's and VR's offsets
		BSTSmallIndexScatterTable<ID, NameIDAccess>                           nameTable;             // 0010
		BSTSmartPointer<Stream>                                               dataFiles[256];        // 0030
		BSTSmartPointer<AsyncStream>                                          asyncDataFiles[256];   // 0830
		ID                                                                    dataFileNameIDs[256];  // 1030
		std::uint32_t                                                         dataFileCount;         // 1C30
		BSBTreeFile::BPTree<Pager, BSBTreeFile::PGFSEDL<Entry, ID, 4096>, 16> tr;                    // 1C38
		BSReadWriteLock                                                       lock;                  // 1C58

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			if (!REL::Module::IsAE() || offset < 0x830) {
				return offset;
			}
			return offset + (offset < 0x1030 ? 0x1800 : offset < 0x1C30 ? 0x3000 :
																		  0x5400);
		}
	};
	static_assert(sizeof(Index) == 0x1C60);

	class __declspec(novtable) ReaderStream :
		public Stream  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__Archive2__ReaderStream };
		static constexpr auto VTABLE{ VTABLE::BSResource__Archive2__ReaderStream };

		struct PlatformContext;
		struct StandardContext;

		ReaderStream() { stl::emplace_vtable<ReaderStream>(this); }

		// override
		ErrorCode DoOpen() override  // 01
		{
			using func_t = decltype(&ReaderStream::DoOpen);
			static REL::Relocation<func_t> func{ REL::VariantID(762048, 2269280, 0x1BEFA40) };
			return func(this);
		}

		void DoClose() override  // 02
		{
			using func_t = decltype(&ReaderStream::DoClose);
			static REL::Relocation<func_t> func{ REL::VariantID(109149, 2269285, 0x1BEFD50) };
			return func(this);
		}

		std::uint64_t DoGetKey() const override  // 03
		{
			using func_t = decltype(&ReaderStream::DoGetKey);
			static REL::Relocation<func_t> func{ REL::VariantID(772817, 2269288, 0x1BF0090) };
			return func(this);
		}

		void DoClone(BSTSmartPointer<Stream>& a_result) const override  // 05
		{
			using func_t = decltype(&ReaderStream::DoClone);
			static REL::Relocation<func_t> func{ REL::VariantID(855081, 2269279, 0x1BEF9D0) };
			return func(this, a_result);
		}

		ErrorCode DoRead(void* a_buffer, std::uint64_t a_bytes, std::uint64_t& a_read) const override  // 06
		{
			using func_t = decltype(&ReaderStream::DoRead);
			static REL::Relocation<func_t> func{ REL::VariantID(1359347, 2269281, 0x1BEFBB0) };
			return func(this, a_buffer, a_bytes, a_read);
		}

		ErrorCode DoWrite(const void*, std::uint64_t, std::uint64_t& a_write) const override  // 08
		{
			a_write = 0;
			return ErrorCode::kUnsupported;
		}

		ErrorCode DoSeek(std::int64_t a_offset, SeekMode a_whence, std::uint64_t& a_pos) const override  // 09
		{
			using func_t = decltype(&ReaderStream::DoSeek);
			static REL::Relocation<func_t> func{ REL::VariantID(1000164, 2269282, 0x1BEFC50) };
			return func(this, a_offset, a_whence, a_pos);
		}

		ErrorCode DoPrefetchAll(std::uint32_t a_priority) const override  // 0E
		{
			using func_t = decltype(&ReaderStream::DoPrefetchAll);
			static REL::Relocation<func_t> func{ REL::VariantID(1518821, 2269284, 0x1BEFD10) };  // VR: checked
			return func(this, a_priority);
		}

		bool DoGetName(BSFixedString& a_result) const override  // 0F
		{
			a_result = GetMember(&ReaderStream::name);
			return a_result.size() != 0;
		}

		ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream>& a_result) const override  // 10
		{
			using func_t = decltype(&ReaderStream::DoCreateAsync);
			static REL::Relocation<func_t> func{ REL::VariantID(893405, 2269287, 0x1BEFDE0) };
			return func(this, a_result);
		}

		bool DoGetIsFromArchive() const override { return true; }  // 13

		[[nodiscard]] bool IsCompressedStandard() const noexcept { return HasFlags(0x100); }
		[[nodiscard]] bool IsCompressedPlatform() const noexcept { return HasFlags(0x200); }
		[[nodiscard]] bool IsCompressed() const noexcept { return HasFlags(0x300); }
		[[nodiscard]] bool CtxInFullRead() const noexcept { return HasFlags(0x400); }
		[[nodiscard]] bool CtxInScrapHeap() const noexcept { return HasFlags(0x800); }
		[[nodiscard]] bool CtxMultiplexed() const noexcept { return HasFlags(0x1000); }
		[[nodiscard]] bool HasEmbeddedName() const noexcept { return HasFlags(0x2000); }

		/**
		 * The platform codec's context: kUnsupported on PC, where DoOpen falls back to the standard (zlib) one.
		 */
		ErrorCode CreatePlatformContext()
		{
			using func_t = decltype(&ReaderStream::CreatePlatformContext);
			static REL::Relocation<func_t> func{ REL::VariantID(1160929, 2269739, 0x1C0C280) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the standard (zlib) decompression context in standardCtx for a compressed file: on the scrap heap or the
		 * heap, by the flags.
		 */
		ErrorCode CreateStandardContext()
		{
			using func_t = decltype(&ReaderStream::CreateStandardContext);
			static REL::Relocation<func_t> func{ REL::VariantID(945273, 2269290, 0x1BF00D0) };  // VR: tested
			return func(this);
		}

		/**
		 * Does nothing on PC (no platform context is made).
		 */
		void DestroyPlatformContext()
		{
			using func_t = decltype(&ReaderStream::DestroyPlatformContext);
			static REL::Relocation<func_t> func{ REL::RelocationID(190441, 2721101) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends and frees the standard decompression context and clears standardCtx.
		 */
		void DestroyStandardContext()
		{
			using func_t = decltype(&ReaderStream::DestroyStandardContext);
			static REL::Relocation<func_t> func{ REL::RelocationID(1249784, 2269293) };  // VR: tested
			return func(this);
		}

		/**
		 * DoRead's path for a standard-compressed file: decompresses a_bytes into a_buffer (null skips them), a_read the
		 * bytes given.
		 */
		ErrorCode StandardRead(void* a_buffer, std::uint64_t a_bytes, std::uint64_t& a_read)
		{
			using func_t = decltype(&ReaderStream::StandardRead);
			static REL::Relocation<func_t> func{ REL::RelocationID(1183873, 2269291) };  // VR: tested
			return func(this, a_buffer, a_bytes, a_read);
		}

		/**
		 * Moves a standard-compressed file a_bytes forward by decompressing them (StandardRead into no buffer). a_pos is the
		 * context's count of the bytes seeks skipped, which StandardRead doesn't move: the position in the file only when
		 * nothing else read from it. DoSeek takes this for a forward seek from the current position.
		 */
		ErrorCode StandardSeek(std::uint64_t a_bytes, std::uint64_t& a_pos)
		{
			using func_t = decltype(&ReaderStream::StandardSeek);
			static REL::Relocation<func_t> func{ REL::VariantID(199515, 2269292, 0x1BF0450) };  // VR: tested
			return func(this, a_bytes, a_pos);
		}

		/**
		 * A member on the running game, as GetMember(&ReaderStream::name). StreamBase is 8 larger on 1.11.x, so a member of this
		 * class read directly is 1.10.x's and VR's only.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T ReaderStream::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T ReaderStream::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.x's and VR's offsets
		BSTSmartPointer<Stream> source;  // 10
		union
		{
			StandardContext* standardCtx = nullptr;
			PlatformContext* platformCtx;
		};                                              // 18
		const std::uint64_t startOffset = 0;            // 20
		BSFixedString       name;                       // 28
		std::uint32_t       currentRelativeOffset = 0;  // 30
		std::uint32_t       compressedSize = 0;         // 34
		std::uint32_t       uncompressedSize = 0;       // 38
		std::uint32_t       flags = 0;                  // 3C

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsAE() && offset >= 0x10 ? 0x8 : 0);
		}

		/**
		 * Whether any of these flags is set. They are given as 1.10.x has them: 1.11.x's data file index is two bits
		 * longer, and the flags above it are two bits up.
		 */
		[[nodiscard]] bool HasFlags(std::uint32_t a_flags) const noexcept
		{
			return (GetMember(&ReaderStream::flags) & (REL::Module::IsAE() ? a_flags << 2 : a_flags)) != 0;
		}
	};
	static_assert(sizeof(ReaderStream) == 0x40);

	class __declspec(novtable) AsyncReaderStream :
		public AsyncStream  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__Archive2__AsyncReaderStream };
		static constexpr auto VTABLE{ VTABLE::BSResource__Archive2__AsyncReaderStream };

		AsyncReaderStream() { stl::emplace_vtable<AsyncReaderStream>(this); }

		// override
		ErrorCode DoOpen() override  // 01
		{
			using func_t = decltype(&AsyncReaderStream::DoOpen);
			static REL::Relocation<func_t> func{ REL::VariantID(1401160, 2269387, 0x1BF79B0) };
			return func(this);
		}

		void DoClose() override  // 02
		{
			using func_t = decltype(&AsyncReaderStream::DoClose);
			static REL::Relocation<func_t> func{ REL::VariantID(883012, 2269380, 0x1BF78F0) };
			return func(this);
		}

		void DoClone(
			BSTSmartPointer<AsyncStream>& a_result) const override  // 05
		{
			using func_t = decltype(&AsyncReaderStream::DoClone);
			static REL::Relocation<func_t> func{ REL::VariantID(803750, 2269379, 0x1BF7840) };
			return func(this, a_result);
		}

		ErrorCode DoStartRead(
			void*         a_buffer,
			std::uint64_t a_bytes,
			std::uint64_t a_offset) const override  // 06
		{
			using func_t = decltype(&AsyncReaderStream::DoStartRead);
			static REL::Relocation<func_t> func{ REL::VariantID(1215072, 2269395, 0x1BF7A90) };
			return func(this, a_buffer, a_bytes, a_offset);
		}

		ErrorCode DoStartPacketAlignedBufferedRead(
			PacketAlignedBuffer* a_buffer,
			std::uint64_t        a_bytes,
			std::uint64_t        a_offset) const override  // 07
		{
			using func_t = decltype(&AsyncReaderStream::DoStartPacketAlignedBufferedRead);
			static REL::Relocation<func_t> func{ REL::VariantID(603387, 2269394, 0x1BF7A40) };
			return func(this, a_buffer, a_bytes, a_offset);
		}

		ErrorCode DoStartWrite(
			const void*,
			std::uint64_t,
			std::uint64_t) const override  // 08
		{
			return ErrorCode::kUnsupported;
		}

		ErrorCode DoTruncate(
			std::uint64_t) const override  // 09
		{
			return ErrorCode::kUnsupported;
		}

		ErrorCode DoWait(
			std::uint64_t& a_transferred,
			bool           a_block) override  // 0B
		{
			using func_t = decltype(&AsyncReaderStream::DoWait);
			static REL::Relocation<func_t> func{ REL::VariantID(244066, 2269399, 0x1BF7AE0) };
			return func(this, a_transferred, a_block);
		}

		using AsyncStream::GetMember;

		/**
		 * AsyncStream::GetMember() for this class's own members, as GetMember(&AsyncReaderStream::source).
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T AsyncReaderStream::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T AsyncReaderStream::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.x's and VR's offsets
		BSTSmartPointer<AsyncStream> source;                   // 18
		std::uint64_t                startOffset = 0;          // 20
		PacketAlignedBuffer*         currentBuffer = nullptr;  // 28
		BSFixedString                nameText;                 // 30

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsAE() && offset >= 0x10 ? 0x8 : 0);
		}
	};
	static_assert(sizeof(AsyncReaderStream) == 0x38);

	class Manager;

	/**
	 * The index of the general archives (GNRL) and what reads them. Made at the start, one for the game.
	 */
	[[nodiscard]] inline Manager* GetManager()
	{
		static REL::Relocation<Manager**> data{ REL::VariantID(455726, 2703380, 0x5C5E928) };  // VR: checked
		return *data;
	}

	/**
	 * Reads an archive's directory. Its fields are not mapped.
	 */
	class BSALoader
	{
	public:
		/**
		 * The constructor, which reads the archive's header. With a_namesOnly it reads the names in it only.
		 */
		[[nodiscard]] BSALoader* ctor(BSTSmartPointer<BSResource::Stream>& a_stream, bool a_namesOnly)
		{
			using func_t = decltype(&BSALoader::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(485331, 2269339) };  // VR: checked
			return func(this, a_stream, a_namesOnly);
		}
	};

	/**
	 * Allocates from the scrap heap for the inflater. The first argument isn't read.
	 */
	[[nodiscard]] inline void* scrapAlloc(void* a_unused, std::uint32_t a_count, std::uint32_t a_size)
	{
		using func_t = decltype(&scrapAlloc);
		static REL::Relocation<func_t> func{ REL::RelocationID(1081395, 2269320) };  // VR: checked
		return func(a_unused, a_count, a_size);
	}
}

namespace RE::BSResource
{
	// Turns a resource ID into a name: 1.11.x only. The converters form a list (the global head's old value goes in
	// previous when one is installed).
	class __declspec(novtable) IDToStringConverter
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__IDToStringConverter };

		virtual ~IDToStringConverter();  // 00

		// add
		virtual bool Unk_01(const ID& a_id, void* a_name) = 0;  // 01

		// members
		IDToStringConverter* previous;  // 08
	};
	static_assert(sizeof(IDToStringConverter) == 0x10);

	// The archives' ID converter: 1.11.x only, one static instance.
	class __declspec(novtable) ArchiveIDConverter :
		public IDToStringConverter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSResource__ArchiveIDConverter };
		static constexpr auto VTABLE{ VTABLE::BSResource__ArchiveIDConverter };

		virtual ~ArchiveIDConverter();  // 00

		// override (IDToStringConverter): looks a_id up in the archives' index and writes the entry's name into a_name, a
		// 260-character static string (not declared); false when the index lacks it
		bool Unk_01(const ID& a_id, void* a_name) override;  // 01
	};
	static_assert(sizeof(ArchiveIDConverter) == 0x10);

	/**
	* Opens an archive in a location and registers it with the index (RegisteredEvent).
	*/
	inline void Register(const char* a_name, Location* a_location, ArchiveFoundStreamCB* a_callback)
	{
		using func_t = decltype(&Register);
		static REL::Relocation<func_t> func{ REL::RelocationID(1566228, 2269272) };  // VR: checked
		return func(a_name, a_location, a_callback);
	}

	// Archive2's manager holds the sources of Archive2::RegisteredEvent, ArchiveRegisteredEvent and ClearRegistryEvent;
	// the name finder holds NameFoundEvent's.
	inline void RegisterArchive2RegisteredEvent(BSTEventSink<Archive2::RegisteredEvent>* a_sink)
	{
		using func_t = decltype(&RegisterArchive2RegisteredEvent);
		static REL::Relocation<func_t> func{ REL::RelocationID(144263, 2269295) };  // VR: tested
		return func(a_sink);
	}

	inline void UnregisterArchive2RegisteredEvent(BSTEventSink<Archive2::RegisteredEvent>* a_sink)
	{
		using func_t = decltype(&UnregisterArchive2RegisteredEvent);
		static REL::Relocation<func_t> func{ REL::RelocationID(1021660, 2269296) };  // VR: tested
		return func(a_sink);
	}

	inline void RegisterArchiveRegisteredEventSink(BSTEventSink<ArchiveRegisteredEvent>* a_sink)
	{
		using func_t = decltype(&RegisterArchiveRegisteredEventSink);
		static REL::Relocation<func_t> func{ REL::RelocationID(1340985, 2269261) };  // VR: tested
		return func(a_sink);
	}

	inline void UnregisterArchiveRegisteredEventSink(BSTEventSink<ArchiveRegisteredEvent>* a_sink)
	{
		using func_t = decltype(&UnregisterArchiveRegisteredEventSink);
		static REL::Relocation<func_t> func{ REL::RelocationID(809334, 2269262) };  // VR: tested
		return func(a_sink);
	}

	inline void RegisterClearArchiveRegistryEventSink(BSTEventSink<Archive2::ClearRegistryEvent>* a_sink)
	{
		using func_t = decltype(&RegisterClearArchiveRegistryEventSink);
		static REL::Relocation<func_t> func{ REL::RelocationID(928494, 2269299) };  // VR: tested
		return func(a_sink);
	}

	inline void UnregisterClearArchiveRegistryEventSink(BSTEventSink<Archive2::ClearRegistryEvent>* a_sink)
	{
		using func_t = decltype(&UnregisterClearArchiveRegistryEventSink);
		static REL::Relocation<func_t> func{ REL::RelocationID(223944, 2269300) };  // VR: tested
		return func(a_sink);
	}

	inline void RegisterNameFoundEventSink(BSTEventSink<NameFoundEvent>* a_sink)
	{
		using func_t = decltype(&RegisterNameFoundEventSink);
		static REL::Relocation<func_t> func{ REL::RelocationID(103716, 2269502) };  // VR: tested
		return func(a_sink);
	}

	inline void UnregisterNameFoundEventSink(BSTEventSink<NameFoundEvent>* a_sink)
	{
		using func_t = decltype(&UnregisterNameFoundEventSink);
		static REL::Relocation<func_t> func{ REL::RelocationID(980997, 2269503) };  // VR: tested
		return func(a_sink);
	}
}

namespace RE
{
	namespace BSResource
	{
		/**
		 * An archive was opened and its files can be found (BSResource::Register).
		 */
		struct ArchiveRegisteredEvent
		{
		public:
			// members
			BSTSmartPointer<Stream> stream;  // 00
			const char*             name;    // 08
		};
		static_assert(sizeof(ArchiveRegisteredEvent) == 0x10);

		/**
		 * The files the game copies to its cache drive: one was checked, copied or found there.
		 */
		class CacheEvent
		{
		public:
			// members
			std::uint32_t type;      // 00 - 1 it is there, 3 it was there already, 4 copying starts
			const void*   name;      // 08
			float         progress;  // 10 - 0 to 100
			const void*   unk18;     // 18
		};
		static_assert(sizeof(CacheEvent) == 0x20);

		/**
		 * A loose file or an archive's file was found.
		 */
		struct NameFoundEvent
		{
		public:
			// members
			const char* name;   // 00
			ID*         id;     // 08 - the name's hashes
			void*       unk10;  // 10
		};
		static_assert(sizeof(NameFoundEvent) == 0x18);
	}

	namespace BSResource
	{
		/**
		 * A Location of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) MemoryFileLocation :
			public BSResource::Location  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSResource__MemoryFileLocation };
			static constexpr auto VTABLE{ VTABLE::BSResource__MemoryFileLocation };

			// override (BSResource::Location)
			ErrorCode   DoCreateStream(const char* a_path, BSTSmartPointer<Stream>& a_result, Location*& a_location, bool a_writable, LocationTraverser* a_traverser) override;  // 03
			ErrorCode   DoTraversePrefix(char const* a_prefix, LocationTraverser& a_traverser) override;                                                                         // 05
			char const* DoGetName() const override;                                                                                                                              // 09

			// members
			std::uint8_t    unk10[0x30];  // 10
			BSReadWriteLock unk40;        // 40
			std::uint64_t   unk48;        // 48
		};
		static_assert(sizeof(MemoryFileLocation) == 0x50);
	}

	/**
	 * Opens the game's archives. Its fields are not mapped.
	 */
	class ArchiveManager
	{
	public:
		/**
		 * Opens the base game's archives, once at the start of the game: in the order of their names, after the list
		 * of invalidated files. False when one is missing.
		 */
		[[nodiscard]] static bool OpenMasterArchives()
		{
			using func_t = decltype(&ArchiveManager::OpenMasterArchives);
			static REL::Relocation<func_t> func{ REL::VariantID(879759, 2269015, 0x1BD9CD0) };  // VR: checked
			return func();
		}
	};
}
