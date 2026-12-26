#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkJobQueue;
	class hkTaskQueue;
	class hkTimerData;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkThreadPool :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkThreadPool };
		static constexpr auto VTABLE{ VTABLE::hkThreadPool };

		// add
		virtual void         ProcessJobQueue(hkJobQueue* a_jobQueue, std::int32_t a_firstJobType);                       // 04
		virtual void         ProcessTaskQueue(hkTaskQueue* a_taskQueue, std::int32_t a_waitingMode);                     // 05
		virtual bool         IsProcessing();                                                                             // 06
		virtual void         WaitForCompletion();                                                                        // 07
		virtual std::int32_t GetNumThreads() const;                                                                      // 08
		virtual void         SetNumThreads(std::int32_t a_numThreads);                                                   // 09
		virtual void         AppendTimerData(hkArrayBase<hkTimerData>& a_timerDataOut, hkMemoryAllocator& a_allocator);  // 0A
		virtual void         ClearTimerData();                                                                           // 0B
		virtual void         GcThreadMemoryOnNextCompletion();                                                           // 0C
	};
	static_assert(sizeof(hkThreadPool) == 0x10);

	/**
	 * A hkThreadPool of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) bhkThreadPool :
		public hkThreadPool  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::bhkThreadPool };
		static constexpr auto VTABLE{ VTABLE::bhkThreadPool };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(bhkThreadPool) == 0x38);
}
