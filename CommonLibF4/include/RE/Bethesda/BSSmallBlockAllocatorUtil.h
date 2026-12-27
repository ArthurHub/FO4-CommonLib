#pragma once

namespace RE
{
	namespace BSSmallBlockAllocatorUtil
	{
		/**
		 * A class of the engine's. Its fields are not mapped.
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
			std::uint8_t unk08[0x30];  // 08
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
