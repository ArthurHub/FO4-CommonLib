#pragma once

#include "RE/Havok/hkMap.h"
#include "RE/Havok/hknpShape.h"

namespace RE
{
	/**
	 * The base of the shapes made of parts, which a shape key names.
	 */
	class __declspec(novtable) hknpCompositeShape :
		public hknpShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompositeShape };
		static constexpr auto VTABLE{ VTABLE::hknpCompositeShape };

		// members
		hknpSparseCompactMap<std::uint16_t> edgeWeldingMap;     // 30
		std::uint32_t                       shapeTagCodecInfo;  // 58
	};
	static_assert(offsetof(hknpCompositeShape, edgeWeldingMap) == 0x30);
	static_assert(sizeof(hknpCompositeShape) == 0x60);
}
