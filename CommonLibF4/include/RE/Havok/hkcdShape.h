#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkcdShapeType.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkcdShape :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdShape };
		static constexpr auto VTABLE{ VTABLE::hkcdShape };

		// members
		hkEnum<hkcdShapeType::ShapeTypeEnum, std::uint8_t>                   type;                // 10
		hkEnum<hkcdShapeDispatchType::ShapeDispatchTypeEnum, std::uint8_t>   dispatchType;        // 11
		std::uint8_t                                                         bitsPerKey;          // 12
		hkEnum<hkcdShapeInfoCodecType::ShapeInfoCodecTypeEnum, std::uint8_t> shapeInfoCodecType;  // 13
	};
	static_assert(sizeof(hkcdShape) == 0x18);
}
