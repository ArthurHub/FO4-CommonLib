#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkIndexedTransformSet :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkIndexedTransformSet };
		static constexpr auto VTABLE{ VTABLE::hkIndexedTransformSet };

		// members
		std::uint8_t unk10[0x58];  // 10
	};
	static_assert(sizeof(hkIndexedTransformSet) == 0x68);
}
