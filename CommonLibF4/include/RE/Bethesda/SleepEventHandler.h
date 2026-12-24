#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	namespace GameScript
	{
		/**
		 * A BSTEventSink of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) SleepEventHandler :
			public BSTEventSink<TESSleepStartEvent>,               // 00
			public BSTEventSink<TESSleepStopEvent>,                // 08
			public BSTSingletonSDM<GameScript::SleepEventHandler>  // 10
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__SleepEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__SleepEventHandler };

			// members
			std::uint8_t unk11[0x2F];  // 11
		};
		static_assert(sizeof(SleepEventHandler) == 0x40);
	}
}
