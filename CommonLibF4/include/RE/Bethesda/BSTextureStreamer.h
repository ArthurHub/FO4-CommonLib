#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSResource.h"

namespace RE
{
	namespace BSTextureStreamer
	{
		/**
		 * One texture whose finer mips are read: the texture, the file's parts, the state. Its fields are not mapped.
		 */
		struct TextureRequest;

		class LocalHeap
		{
		public:
			struct FreeBlock;

			// members
			std::byte*    memoryBase;       // 00
			FreeBlock*    freeList;         // 08
			std::uint32_t freeBlocks;       // 10
			std::uint32_t allocatedBlocks;  // 14
		};
		static_assert(sizeof(LocalHeap) == 0x18);

		struct ChunkDesc
		{
		public:
			// members
			std::uint64_t dataFileOffset;    // 00
			std::uint32_t size;              // 08
			std::uint32_t uncompressedSize;  // 0C
			std::uint16_t mipFirst;          // 10
			std::uint16_t mipLast;           // 12
			std::uint32_t padding;           // 14
		};
		static_assert(sizeof(ChunkDesc) == 0x18);

		/**
		 * A streamed texture's description header. 1.11.x widens dataFileIndex to 2 bytes, which moves every field after
		 * it (1.11.x 2277293 and 2275461): the members are 1.10.x's and VR's, the Get functions read the running game's.
		 */
		struct TextureDescHeader
		{
		public:
			/**
			 * The first chunk's description, GetChunkOffset() bytes after the header.
			 */
			[[nodiscard]] ChunkDesc* QChunkA() noexcept
			{
				return reinterpret_cast<ChunkDesc*>(reinterpret_cast<std::byte*>(this) + GetChunkOffset());
			}

			[[nodiscard]] std::uint16_t GetDataFileIndex() const noexcept
			{
				return REL::Module::IsAE() ? REL::RelocateMember<const std::uint16_t>(this, 0xC) : dataFileIndex;
			}

			[[nodiscard]] std::uint8_t GetChunkCount() const noexcept
			{
				return REL::RelocateMemberIf<const std::uint8_t>(REL::Module::IsAE(), this, 0xE, 0xD);
			}

			[[nodiscard]] std::uint16_t GetChunkOffset() const noexcept
			{
				return REL::RelocateMemberIf<const std::uint16_t>(REL::Module::IsAE(), this, 0x10, 0xE);
			}

			// members, 1.10.x's and VR's
			BSResource::ID id;             // 00
			std::uint8_t   dataFileIndex;  // 0C - 1.11.x: a std::uint16_t
			std::uint8_t   chunkCount;     // 0D - 1.11.x: 0E
			std::uint16_t  chunkOffset;    // 0E - 1.11.x: 10
		};
		static_assert(sizeof(TextureDescHeader) == 0x10);

		template <class T>
		struct NativeDesc :
			public TextureDescHeader  // 00
		{
		public:
			/**
			 * The description's info: at 18 on 1.11.x, whose header is longer (1.11.x 2277293 reads the TextureHeader there).
			 */
			[[nodiscard]] T&       GetInfo() noexcept { return REL::RelocateMemberIf<T>(REL::Module::IsAE(), this, 0x18, 0x10); }
			[[nodiscard]] const T& GetInfo() const noexcept { return REL::RelocateMemberIf<const T>(REL::Module::IsAE(), this, 0x18, 0x10); }

			// members, 1.10.x's and VR's
			T             info;        // 10 - 1.11.x: 18
			ChunkDesc     chunks[4];   // ??
			BSFixedString streamName;  // ??
		};

		class Manager;

		/**
		 * The thread that reads the streamed textures. Made at the start, one for the game.
		 */
		[[nodiscard]] inline Manager* GetManager()
		{
			static REL::Relocation<Manager**> data{ REL::VariantID(1467591, 2704215, 0x6057270) };  // VR: checked
			return *data;
		}

		/**
		 * What Renderer::StreamingTextureUpgrade asks the streamer to read.
		 */
		struct ChunkReadDesc
		{
		public:
			// members
			std::uint32_t* sizes;          // 00
			void*          buffer;         // 08
			std::uint16_t  chunkCount;     // 10
			std::uint16_t  dataFileIndex;  // 12
			std::uint16_t  firstChunk;     // 14
			std::uint16_t  lastChunk;      // 16
		};
		static_assert(sizeof(ChunkReadDesc) == 0x18);

		/**
		 * The texture streamer: its thread, its queue of requests and the index of the textures in the archives. Its size
		 * isn't settled.
		 */
		class Manager
		{
		public:
			/**
			 * Reads and unpacks the parts of a texture's file a request is for. The first argument, the streamer, isn't
			 * read.
			 */
			static void LoadChunks(void* a_unused, TextureRequest* a_request)
			{
				using func_t = decltype(&Manager::LoadChunks);
				static REL::Relocation<func_t> func{ REL::RelocationID(979945, 2275550) };  // VR: checked
				return func(a_unused, a_request);
			}

			/**
			 * Starts to read the parts of a texture's file a request is for, each at the request's priority. The
			 * streamer's thread waits for them.
			 */
			void StartStreamingChunks(TextureRequest* a_request)
			{
				using func_t = decltype(&Manager::StartStreamingChunks);
				static REL::Relocation<func_t> func{ REL::RelocationID(844246, 2275576) };  // VR: checked
				return func(this, a_request);
			}
		};

		/**
		 * A texture file that is being read, loose or from an archive. Its fields are not mapped.
		 */
		class Stream
		{
		public:
		};

		/**
		 * Reads the mips of a texture's file into memory the graphics card's texture is filled from.
		 */
		inline void ReadMipsToTexture(Stream& a_stream, void* a_buffer)
		{
			using func_t = decltype(&ReadMipsToTexture);
			static REL::Relocation<func_t> func{ REL::RelocationID(916914, 0) };  // VR: checked
			return func(a_stream, a_buffer);
		}
	}
}
