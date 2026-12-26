#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	struct hknpMaterialDescriptor;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpMaterialPalette :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpMaterialPalette };
		static constexpr auto VTABLE{ VTABLE::hknpMaterialPalette };

		// members
		hkArray<hknpMaterialDescriptor> entries;  // 10
	};
	static_assert(sizeof(hknpMaterialPalette) == 0x20);
}
