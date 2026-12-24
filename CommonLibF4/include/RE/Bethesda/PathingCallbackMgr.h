#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	struct BSPathEvent;

	namespace GameScript
	{
		/**
		 * A BSTEventSink of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) PathingCallbackMgr :
			public BSTEventSink<BSPathEvent>,                       // 00
			public BSTSingletonSDM<GameScript::PathingCallbackMgr>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__PathingCallbackMgr };
			static constexpr auto VTABLE{ VTABLE::GameScript__PathingCallbackMgr };

			// members
			std::uint8_t unk09[0x3F];  // 09
		};
		static_assert(sizeof(PathingCallbackMgr) == 0x48);
	}
}
