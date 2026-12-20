#pragma once

#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	class hkSlot;

	/**
	 * One of Havok's events: the list of the slots subscribed to it. The low two bits are set while it fires.
	 */
	class hkSignal
	{
	public:
		[[nodiscard]] bool HasSlots() const noexcept { return (slots.ptrAndInt & ~std::uint64_t{ 3 }) != 0; }

		// members
		hkPtrAndInt<hkSlot, std::uint32_t, 3> slots;  // 00
	};
	static_assert(sizeof(hkSignal) == 0x8);

	// The types of a signal's arguments are in its name only.
	struct hkSignal0 :
		public hkSignal  // 00
	{};

	template <class P0>
	struct hkSignal1 :
		public hkSignal  // 00
	{};
}
