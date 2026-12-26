#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hknpMaterial.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpRefMaterial :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpRefMaterial };
		static constexpr auto VTABLE{ VTABLE::hknpRefMaterial };

		// members
		hknpMaterial material;  // 10
	};
	static_assert(sizeof(hknpRefMaterial) == 0x60);
}
