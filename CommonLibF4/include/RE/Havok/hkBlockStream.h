#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	class hkBlockStreamAllocator;
	class hkThreadLocalBlockStreamAllocator;

	namespace hkBlockStreamBase
	{
		class Stream;

		struct Block
		{
		public:
			// members
			std::uint32_t           numElementsAndBytesUsed;  // 000
			std::int32_t            blockIndexInStream;       // 004
			Block*                  next;                     // 008
			hkBlockStreamAllocator* allocator;                // 010
			Stream*                 blockStream;              // 018
			std::byte               data[0x1000 - 0x20];      // 020
		};
		static_assert(sizeof(Block) == 0x1000);

		class Stream
		{
		public:
			// members
			hkBlockStreamAllocator*             allocator;                              // 00
			std::int32_t                        numTotalElements;                       // 08
			Stream*                             blockStreamPpu;                         // 10
			bool                                partiallyFreed;                         // 18
			bool                                zeroNewBlocks;                          // 19
			bool                                isLocked;                               // 1A
			bool                                spuWronglySentConsumedBlockStreamBack;  // 1B
			hkInplaceArrayAligned16<Block*, 24> blocks;                                 // 20
		};
		static_assert(sizeof(Stream) == 0x100);

		/**
		 * Consecutive elements of a stream: where they start and how many they are.
		 */
		struct Range
		{
		public:
			// members
			Block*        startBlock;         // 00
			std::uint16_t startByteOffset;    // 08 - in the block's data
			std::uint16_t startElementIndex;  // 0A - in the block
			std::int32_t  numElements;        // 0C
		};
		static_assert(sizeof(Range) == 0x10);

		/**
		 * A range that points on to the next one of the same cell.
		 */
		struct LinkedRange :
			public Range  // 00
		{
		public:
			// members
			LinkedRange*  next;   // 10
			std::uint64_t pad18;  // 18
		};
		static_assert(sizeof(LinkedRange) == 0x20);

		/**
		 * Reads the elements of a range one after another.
		 */
		struct Reader
		{
		public:
			// members
			Block*       block;                   // 00
			std::byte*   element;                 // 08 - the one being read, nullptr behind the last
			std::int32_t numElementsToRead;       // 10 - in the blocks after this one
			std::int32_t numElementsLeftInBlock;  // 14
		};
		static_assert(sizeof(Reader) == 0x18);

		/**
		 * Adds elements at the end of a stream. The block's own counts are only written when it is full or at the end, by
		 * Finalize: until then another reader does not see the last elements.
		 */
		class Writer
		{
		public:
			// members
			Stream*                            stream;        // 00
			Block*                             block;         // 08 - nullptr once finalized
			std::int32_t                       numBytesUsed;  // 10 - of the block
			std::int32_t                       numElements;   // 14 - in the block
			hkThreadLocalBlockStreamAllocator* allocator;     // 18
			std::uint64_t                      unk20;         // 20
		};
		static_assert(sizeof(Writer) == 0x28);
	}

	template <class T>
	class hkBlockStream :
		public hkBlockStreamBase::Stream  // 00
	{
	public:
		class Writer;
	};
}
