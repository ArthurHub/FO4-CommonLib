#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkReferencedObjectLock :
		public hkReferencedObject,                  // 00
		public hkSingleton<hkReferencedObjectLock>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkReferencedObjectLock };
		static constexpr auto VTABLE{ VTABLE::hkReferencedObjectLock };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkReferencedObjectLock) == 0x50);
}
