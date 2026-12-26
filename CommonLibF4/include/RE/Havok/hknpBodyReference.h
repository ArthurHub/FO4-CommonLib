#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpBodyReference :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBodyReference };
		static constexpr auto VTABLE{ VTABLE::hknpBodyReference };

		// members
		std::uint32_t id;  // 10
	};
	static_assert(sizeof(hknpBodyReference) == 0x18);
}
