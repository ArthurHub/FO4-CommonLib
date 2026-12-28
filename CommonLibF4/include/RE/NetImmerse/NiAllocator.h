#pragma once

#include "RE/Bethesda/BSLock.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) NiAllocator
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAllocator };
		static constexpr auto VTABLE{ VTABLE::NiAllocator };

		// add
		virtual ~NiAllocator();             // 00
		virtual void Allocate();            // 01 - PDB: BSNiAllocator::Allocate(unsigned___int64&,unsigned___int64&,NiMemEventType,bool,char*,int,char*)
		virtual void Deallocate();          // 02 - PDB: BSNiAllocator::Deallocate(void*,NiMemEventType,unsigned___int64)
		virtual void Reallocate();          // 03 - PDB: BSNiAllocator::Reallocate(void*,unsigned___int64&,unsigned___int64&,NiMemEventType,bool,unsigned___int64,char*,int,char*)
		virtual void AllocateExternal();    // 04 - PDB: BSNiAllocator::AllocateExternal(unsigned___int64&,unsigned___int64&,NiMemEventType,bool,char*,int,char*)
		virtual void DeallocateExternal();  // 05 - PDB: BSNiAllocator::DeallocateExternal(void*,NiMemEventType,unsigned___int64)
		virtual void ReallocateExternal();  // 06 - PDB: BSNiAllocator::ReallocateExternal(void*,unsigned___int64&,unsigned___int64&,NiMemEventType,bool,unsigned___int64,char*,int,char*)
		virtual void Initialize();          // 07 - PDB: NiStandardAllocator::Initialize(void)
		virtual void Shutdown();            // 08
		virtual void Unk_09();              // 09
	};
	static_assert(sizeof(NiAllocator) == 0x8);

	/**
	 * A NiAllocator of the engine's. It adds no fields to NiAllocator.
	 */
	class __declspec(novtable) BSNiAllocator :
		public NiAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNiAllocator };
		static constexpr auto VTABLE{ VTABLE::BSNiAllocator };
	};
	static_assert(sizeof(BSNiAllocator) == 0x8);

	/**
	 * A NiAllocator of the engine's. It adds no fields to NiAllocator.
	 */
	class __declspec(novtable) NiStandardAllocator :
		public NiAllocator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiStandardAllocator };
		static constexpr auto VTABLE{ VTABLE::NiStandardAllocator };
	};
	static_assert(sizeof(NiStandardAllocator) == 0x8);

	/**
	 * Gamebryo's fixed-size block allocator; only its chunk is declared.
	 */
	class NiFixedAllocator
	{
	public:
		struct Chunk;

		// members
		std::size_t       blockSize;        // 00
		std::uint8_t      numBlocks;        // 08 - in a chunk
		Chunk*            chunks;           // 10
		std::size_t       numChunks;        // 18
		std::size_t       maxNumChunks;     // 20
		Chunk*            allocChunk;       // 28
		Chunk*            deallocChunk;     // 30
		Chunk*            emptyChunk;       // 38
		BSCriticalSection criticalSection;  // 40
	};

	/**
	 * One chunk of a NiFixedAllocator: blocksAvailable free blocks of one size in data, each free block's first byte
	 * the index of the next free one. The allocator keeps them in an array at a stride of 0x10.
	 */
	struct NiFixedAllocator::Chunk
	{
	public:
		/**
		 * Allocates a_blocks blocks of a_blockSize bytes (NiExternalAlignedMalloc, 8-aligned), all free: block i's first
		 * byte is i + 1, firstAvailableBlock 0.
		 */
		void Init(std::size_t a_blockSize, std::uint8_t a_blocks)
		{
			using func_t = decltype(&Chunk::Init);
			static REL::Relocation<func_t> func{ REL::VariantID(777837, 2268650, 0x1BA6670) };  // VR: tested
			return func(this, a_blockSize, a_blocks);
		}

		// members
		std::uint8_t* data;                 // 00
		std::uint8_t  firstAvailableBlock;  // 08
		std::uint8_t  blocksAvailable;      // 09
	};
	static_assert(sizeof(NiFixedAllocator::Chunk) == 0x10);
}
