#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxMesh :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxMesh };
		static constexpr auto VTABLE{ VTABLE::hkxMesh };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkxMesh) == 0x30);
}
