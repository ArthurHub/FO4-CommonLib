#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDScreenModel :
		public BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>,  // 00
		public BSTSingletonSDM<HUDScreenModel>                     // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDScreenModel };
		static constexpr auto VTABLE{ VTABLE::HUDScreenModel };

		// members
		std::uint8_t unk09[0x17];  // 09
	};
	static_assert(sizeof(HUDScreenModel) == 0x20);
}
