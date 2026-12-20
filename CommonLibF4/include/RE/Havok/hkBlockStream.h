#pragma once

#include "RE/Havok/hkArray.h"

namespace RE
{
	class hkBlockStreamAllocator;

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
	}

	template <class T>
	class hkBlockStream :
		public hkBlockStreamBase::Stream  // 00
	{
	public:
		class Writer;
	};
}
