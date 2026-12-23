#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	struct BGSHotloadCompletedEvent;

	/**
	 * A BSTEventSink of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) PlayerRegionState :
		public BSTEventSink<BGSActorCellEvent>,         // 00
		public BSTEventSink<BGSHotloadCompletedEvent>,  // 08
		public BSTSingletonSDM<PlayerRegionState>       // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerRegionState };
		static constexpr auto VTABLE{ VTABLE::PlayerRegionState };

		// members
		std::uint8_t unk11[0x67];  // 11
	};
	static_assert(sizeof(PlayerRegionState) == 0x78);
}
