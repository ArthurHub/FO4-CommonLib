#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkcdPlanarGeometryPlanesCollection :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarGeometryPlanesCollection };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarGeometryPlanesCollection };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkcdPlanarGeometryPlanesCollection) == 0x40);
}
