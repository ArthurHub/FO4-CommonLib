#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSFootstepManager :
		public BSTEventSink<MainStatus::StageEvent>,  // 00
		public BSTEventSource<BGSFootstepEvent>,      // 08
		public BSTSingletonSDM<BGSFootstepManager>    // 60
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSFootstepManager };
		static constexpr auto VTABLE{ VTABLE::BGSFootstepManager };

		// members
		std::uint8_t unk61[0x7];  // 61
	};
	static_assert(sizeof(BGSFootstepManager) == 0x68);
}
