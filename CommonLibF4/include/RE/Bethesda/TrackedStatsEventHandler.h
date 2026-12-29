#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	namespace GameScript
	{
		/**
		 * A BSTEventSink of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) TrackedStatsEventHandler :
			public BSTEventSink<TESTrackedStatsEvent>,                    // 00
			public BSTSingletonSDM<GameScript::TrackedStatsEventHandler>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::GameScript__TrackedStatsEventHandler };
			static constexpr auto VTABLE{ VTABLE::GameScript__TrackedStatsEventHandler };

			// members
			std::uint8_t unk09[0x0F];  // 09
			BSSpinLock   unk18;        // 18
			std::uint8_t unk20[0x30];  // 20
		};
		static_assert(sizeof(TrackedStatsEventHandler) == 0x50);
	}
}
