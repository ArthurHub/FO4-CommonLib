#pragma once

#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	namespace BSCoreMessage
	{
		struct Event;

		// The engine's message source (BSTSingletonImplicit<BSCoreMessage::MessageSource>), which the game's warnings
		// handler listens to.
		inline void RegisterSink(BSTEventSink<Event>* a_sink)
		{
			using func_t = decltype(&RegisterSink);
			static REL::Relocation<func_t> func{ REL::VariantID(288873, 2268011, 0x1B98600, 4491259) };  // VR: checked
			return func(a_sink);
		}

		inline void UnregisterSink(BSTEventSink<Event>* a_sink)
		{
			using func_t = decltype(&UnregisterSink);
			static REL::Relocation<func_t> func{ REL::VariantID(22627, 2268012, 0x1B98630, 4491260) };  // VR: checked
			return func(a_sink);
		}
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
