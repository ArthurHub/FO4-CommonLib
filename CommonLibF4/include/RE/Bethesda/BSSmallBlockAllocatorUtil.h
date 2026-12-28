#pragma once

namespace RE
{
	class BSSmallBlockAllocator;

	namespace BSSmallBlockAllocatorUtil
	{
		/**
		 * A pool of blocks of one size.
		 */
		class __declspec(novtable) UserPoolBase
		{
		public:
			static constexpr auto RTTI{ RTTI::BSSmallBlockAllocatorUtil__UserPoolBase };
			static constexpr auto VTABLE{ VTABLE::BSSmallBlockAllocatorUtil__UserPoolBase };

			// add
			virtual ~UserPoolBase();  // 00

			/**
			 * A block of the pool. MemoryManager picks the pool by size.
			 */
			[[nodiscard]] void* BaseAllocate()
			{
				using func_t = decltype(&UserPoolBase::BaseAllocate);
				static REL::Relocation<func_t> func{ REL::RelocationID(674967, 2268154) };  // VR: checked
				return func(this);
			}

			/**
			 * Gives a block back.
			 */
			void BaseDeallocate(void* a_block)
			{
				using func_t = decltype(&UserPoolBase::BaseDeallocate);
				static REL::Relocation<func_t> func{ REL::RelocationID(1552278, 2268155) };  // VR: checked
				return func(this, a_block);
			}

			// members
			std::uint8_t           unk08[0x1C];     // 08 - the pages and how many blocks they have
			std::uint32_t          blockSize;       // 24
			BSSmallBlockAllocator* allocator;       // 28 - null: the pool gets its blocks elsewhere
			std::uint32_t          spareBlocks;     // 30 - an empty page is given back when this many blocks are free besides it
			std::uint32_t          batchModeCount;  // 34 - how often batch mode is on (BSRenderPass::EnableBatchAllocMode); FreeBlockPage is told whether it is
		};
		static_assert(sizeof(UserPoolBase) == 0x38);
	}

	namespace BSGraphics
	{
		/**
		 * The allocator behind the pools of the renderer's small resources. It adds no fields.
		 */
		struct ResourceCacheAllocator
		{};
		static_assert(std::is_empty_v<ResourceCacheAllocator>);
	}
}
