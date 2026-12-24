#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkDummySingleton :
		public hkReferencedObject,            // 00
		public hkSingleton<hkDummySingleton>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDummySingleton };
		static constexpr auto VTABLE{ VTABLE::hkDummySingleton };

		// add
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hkDummySingleton) == 0x10);
}
