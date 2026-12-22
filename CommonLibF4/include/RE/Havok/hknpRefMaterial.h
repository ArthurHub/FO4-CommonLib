#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpRefMaterial :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRefMaterial };
		static constexpr auto VTABLE{ VTABLE::hknpRefMaterial };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(hknpRefMaterial) == 0x60);
}
