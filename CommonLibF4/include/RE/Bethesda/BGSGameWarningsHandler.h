#pragma once

#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	namespace BSCoreMessage
	{
		struct Event;
	}

	namespace BGSGameWarningsHandler
	{
		/**
		 * A BSTEventSink of the engine's. It adds no fields to BSTEventSink<BSCoreMessage::Event>.
		 */
		class __declspec(novtable) GameWarningsSink :
			public BSTEventSink<BSCoreMessage::Event>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSGameWarningsHandler__GameWarningsSink };
			static constexpr auto VTABLE{ VTABLE::BGSGameWarningsHandler__GameWarningsSink };
		};
		static_assert(sizeof(GameWarningsSink) == 0x8);
	}
}
