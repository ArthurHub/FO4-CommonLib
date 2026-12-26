#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMemoryRouter.h"

namespace RE
{
	/**
	 * An array whose first storage is on Havok's own stack of the calling thread (its hkMemoryRouter's), as the engine's
	 * functions take them. It has to die in the function and on the thread that made it, before anything taken from that
	 * stack earlier. When it outgrows its first capacity it goes on in the container heap.
	 */
	template <class T>
	class hkLocalArray :
		public hkArray<T>  // 00
	{
	public:
		explicit hkLocalArray(std::int32_t a_capacity) :
			initialCapacity(a_capacity)
		{
			static_assert(std::is_trivially_destructible_v<T>);
			localMemory = static_cast<T*>(hkMemoryRouter::GetInstance().GetStack().BlockAlloc(BlockSize()));
			this->_data = localMemory;
			this->_capacityAndFlags = static_cast<std::int32_t>(static_cast<std::uint32_t>(a_capacity) | this->kDontDeallocateFlag);
		}

		~hkLocalArray()
		{
			this->clear_and_deallocate();
			hkMemoryRouter::GetInstance().GetStack().BlockFree(localMemory, BlockSize());
		}

		hkLocalArray(const hkLocalArray&) = delete;
		hkLocalArray& operator=(const hkLocalArray&) = delete;

		/**
		 * Whether it outgrew its first storage.
		 */
		[[nodiscard]] bool WasReallocated() const noexcept { return this->_data != localMemory; }

		// members
		T*           localMemory;      // 10
		std::int32_t initialCapacity;  // 18

	private:
		/**
		 * The stack's block for the first capacity: the engine rounds it up to 128 bytes, and frees it by the same size.
		 */
		[[nodiscard]] std::int32_t BlockSize() const noexcept { return static_cast<std::int32_t>((static_cast<std::uint32_t>(initialCapacity) * sizeof(T) + 0x7F) & ~static_cast<std::size_t>(0x7F)); }
	};
	static_assert(sizeof(hkLocalArray<std::uint32_t>) == 0x20);
}
