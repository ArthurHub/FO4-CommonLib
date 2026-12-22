#pragma once

#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkInspectProcess :
		public hkReferencedObject,  // 00
		public hkProcess            // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkInspectProcess };
		static constexpr auto VTABLE{ VTABLE::hkInspectProcess };

		// members
		std::uint8_t unk40[0x20];  // 40
	};
	static_assert(sizeof(hkInspectProcess) == 0x60);
}
