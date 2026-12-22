#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxMeshSection :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxMeshSection };
		static constexpr auto VTABLE{ VTABLE::hkxMeshSection };

		// members
		std::uint8_t unk10[0x60];  // 10
	};
	static_assert(sizeof(hkxMeshSection) == 0x70);
}
