#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCameraVariablesChangedCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCameraVariablesChangedCommand };
		static constexpr auto VTABLE{ VTABLE::hkbCameraVariablesChangedCommand };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkbCameraVariablesChangedCommand) == 0x50);
}
