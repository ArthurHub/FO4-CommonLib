#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkRemoteObjectClientSideListener.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBehaviorClient :
		public hkReferencedObject,               // 00
		public hkRemoteObjectClientSideListener  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBehaviorClient };
		static constexpr auto VTABLE{ VTABLE::hkbBehaviorClient };

		// members
		std::uint8_t unk18[0x70];  // 18
	};
	static_assert(sizeof(hkbBehaviorClient) == 0x88);
}
