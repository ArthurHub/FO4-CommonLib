#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/Main.h"

namespace RE
{
	namespace PowerArmorHUDUtils
	{
		/**
		 * A class of the engine's. It adds no fields. VR does not have it.
		 */
		class __declspec(novtable) MainStatusHandler :
			public BSTEventSink<MainStatus::StageEvent>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::PowerArmorHUDUtils__MainStatusHandler };
			static constexpr auto VTABLE{ VTABLE::PowerArmorHUDUtils__MainStatusHandler };

			// override (BSTEventSink<MainStatus::StageEvent>)
			~MainStatusHandler() override;                                                                                                        // 00
			BSEventNotifyControl ProcessEvent(const MainStatus::StageEvent& a_event, BSTEventSource<MainStatus::StageEvent>* a_source) override;  // 01
		};
		static_assert(sizeof(MainStatusHandler) == 0x8);
	}
}
