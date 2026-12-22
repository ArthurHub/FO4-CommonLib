#pragma once

#include "RE/Bethesda/BSResource/Entry.h"
#include "RE/Bethesda/IOTask.h"

namespace RE
{
	/**
	 * A QueuedFile of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSQueuedResourceCollectionBase :
		public QueuedFile,                            // 00
		public BSResource::IEntryDB::PostFlushNotify  // 60
	{
	public:
		static constexpr auto RTTI{ RTTI::BSQueuedResourceCollectionBase };
		static constexpr auto VTABLE{ VTABLE::BSQueuedResourceCollectionBase };

		// add
		virtual void Unk_0D();  // 0D
		virtual void Unk_0E();  // 0E - BSQueuedResourceCollectionBase::DoOnCollectionFinished
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10
		virtual void Unk_11();  // 11
		virtual void Unk_12();  // 12
		virtual void Unk_13();  // 13
		virtual void Unk_14();  // 14

		// members
		std::uint8_t unk78[0x10];  // 78
	};
	static_assert(sizeof(BSQueuedResourceCollectionBase) == 0x88);
}
