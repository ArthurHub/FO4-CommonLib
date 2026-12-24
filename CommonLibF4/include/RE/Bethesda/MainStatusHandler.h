#pragma once

#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	namespace EffectArchetypes
	{
		/**
		 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<MainStatus::StageEvent>.
		 */
		class __declspec(novtable) MainStatusHandler :
			public BSTEventSink<MainStatus::StageEvent>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::EffectArchetypes__MainStatusHandler };
			static constexpr auto VTABLE{ VTABLE::EffectArchetypes__MainStatusHandler };
		};
		static_assert(sizeof(MainStatusHandler) == 0x8);
	}

	namespace Workshop
	{
		/**
		 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<MainStatus::StageEvent>.
		 */
		class __declspec(novtable) MainStatusHandler :
			public BSTEventSink<MainStatus::StageEvent>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__MainStatusHandler };
			static constexpr auto VTABLE{ VTABLE::Workshop__MainStatusHandler };
		};
		static_assert(sizeof(MainStatusHandler) == 0x8);
	}
}
