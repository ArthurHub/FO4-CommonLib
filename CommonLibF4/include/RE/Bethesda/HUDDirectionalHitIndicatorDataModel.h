#pragma once

#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDDirectionalHitIndicatorDataModel :
		public BSTEventSink<HUDModeEvent>,  // 00
		public BSTEventSink<TESHitEvent>    // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDDirectionalHitIndicatorDataModel };
		static constexpr auto VTABLE{ VTABLE::HUDDirectionalHitIndicatorDataModel };

		// members
		std::uint8_t unk10[0x68];  // 10
	};
	static_assert(sizeof(HUDDirectionalHitIndicatorDataModel) == 0x78);
}
