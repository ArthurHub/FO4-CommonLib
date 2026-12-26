#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxIndexBuffer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxIndexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkxIndexBuffer };

		enum class IndexType : std::int8_t
		{
			kInvalid = 0,
			kTriList = 1,
			kTriStrip = 2,
			kTriFan = 3,
			kMaxId = 4
		};

		// members
		hkEnum<IndexType, std::int8_t> indexType;         // 10
		hkArray<std::uint16_t>         indices16;         // 18
		hkArray<std::uint32_t>         indices32;         // 28
		std::uint32_t                  vertexBaseOffset;  // 38
		std::uint32_t                  length;            // 3C
	};
	static_assert(sizeof(hkxIndexBuffer) == 0x40);
}
