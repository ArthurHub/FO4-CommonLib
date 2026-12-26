#pragma once

namespace RE
{
	class hkMemoryAllocator;

	/**
	 * Hands out elements of one size from blocks of them. Not safe between threads by itself.
	 */
	class hkFreeList
	{
	public:
		struct Block
		{
		public:
			// members
			Block*        next;           // 00
			std::uint8_t* elementsAlloc;  // 08 - null when the elements are in the block's own allocation
			std::uint8_t* elements;       // 10
			std::uint64_t numElements;    // 18
		};
		static_assert(sizeof(Block) == 0x20);

		/**
		 * Whether an element can be had without a new block.
		 */
		[[nodiscard]] bool          IsFreeElementAvailable() const noexcept { return free || top < blockEnd; }
		[[nodiscard]] std::uint64_t GetNumUsedElements() const noexcept { return totalNumElements - numFreeElements; }

		// members
		void*              free;                  // 00 - the first free element; each starts with the next one's address
		std::uint64_t      elementSize;           // 08
		Block*             lastIncrementalBlock;  // 10
		Block*             activeBlocks;          // 18
		Block*             freeBlocks;            // 20
		std::uint64_t      blockSize;             // 28 - in bytes
		std::uint64_t      alignment;             // 30
		std::uint64_t      numBlockElements;      // 38
		std::uint8_t*      top;                   // 40 - the rest of the newest block, handed out when free is empty
		std::uint8_t*      blockEnd;              // 48
		hkMemoryAllocator* elementAllocator;      // 50
		hkMemoryAllocator* blockAllocator;        // 58
		std::uint64_t      totalNumElements;      // 60
		std::uint64_t      numFreeElements;       // 68
	};
	static_assert(sizeof(hkFreeList) == 0x70);
}
