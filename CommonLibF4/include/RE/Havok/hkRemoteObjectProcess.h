#pragma once

#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkRemoteObjectProcess :
		public hkReferencedObject,  // 00
		public hkProcess            // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkRemoteObjectProcess };
		static constexpr auto VTABLE{ VTABLE::hkRemoteObjectProcess };

		// members
		std::uint8_t unk40[0x10];  // 40
	};
	static_assert(sizeof(hkRemoteObjectProcess) == 0x50);
}
