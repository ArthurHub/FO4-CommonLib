#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * A BSTEventSink of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSSynchronizedAnimationInstance :
		public BSTEventSink<BSTransformDeltaEvent>,  // 00
		public BSIntrusiveRefCounted                 // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSSynchronizedAnimationInstance };
		static constexpr auto VTABLE{ VTABLE::BGSSynchronizedAnimationInstance };

		// members
		std::uint8_t unk0C[0xB4];  // 0C
	};
	static_assert(sizeof(BGSSynchronizedAnimationInstance) == 0xC0);
}
