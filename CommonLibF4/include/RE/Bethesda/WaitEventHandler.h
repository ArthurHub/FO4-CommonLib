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
		class __declspec(novtable) WaitEventHandler :
			public BSTEventSink<TESWaitStartEvent>,               // 00
			public BSTEventSink<TESWaitStopEvent>,                // 08
			public BSTSingletonSDM<GameScript::WaitEventHandler>  // 10
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__WaitEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__WaitEventHandler };

			// members
			std::uint8_t unk11[0x2F];  // 11
		};
		static_assert(sizeof(WaitEventHandler) == 0x40);
	}
}
