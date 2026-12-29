#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	namespace BSScript
	{
		/**
		 * A block the frames of a script stack lie in: its size, then that many bytes.
		 */
		class MemoryPage
		{
		public:
			F4_HEAP_REDEFINE_NEW(MemoryPage);

			// members
			std::uint32_t sizeInBytes;  // 0
			std::byte     memory[0];    // 4
		};
		static_assert(sizeof(MemoryPage) == 0x4);

		struct __declspec(novtable) IMemoryPagePolicy
		{
		public:
			static constexpr auto RTTI{ RTTI::BSScript__IMemoryPagePolicy };
			static constexpr auto VTABLE{ VTABLE::BSScript__IMemoryPagePolicy };

			enum class AllocationStatus
			{
				kSucceeded,
				kFailed,
				kOutOfMemory  // the stack waits for memory (Stack::State::kWaitingOnMemory)
			};
			enum class NewPageStrategy;

			virtual ~IMemoryPagePolicy() = default;  // 00

			// add
			virtual std::uint32_t    MaximumPageSize() const = 0;                                                                                       // 01
			virtual std::uint32_t    MaximumStackDepth() const = 0;                                                                                     // 02
			virtual AllocationStatus AllocatePage(std::uint32_t a_sizeInBytes, NewPageStrategy a_strategy, BSTAutoPointer<MemoryPage>& a_newPage) = 0;  // 03
			virtual AllocationStatus GetLargestAvailablePage(BSTAutoPointer<MemoryPage>& a_newPage) = 0;                                                // 04
			virtual void             DisposePage(BSTAutoPointer<MemoryPage>& a_oldPage) = 0;                                                            // 05
		};
		static_assert(sizeof(IMemoryPagePolicy) == 0x8);
	}
}
