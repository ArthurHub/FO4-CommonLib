#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkxVertexDescription.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxVertexBuffer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkxVertexBuffer };

		struct VertexData
		{
		public:
			// members
			hkArray<std::uint32_t> vectorData;    // 00
			hkArray<std::uint32_t> floatData;     // 10
			hkArray<std::uint32_t> uint32Data;    // 20
			hkArray<std::uint16_t> uint16Data;    // 30
			hkArray<std::uint8_t>  uint8Data;     // 40
			std::uint32_t          numVerts;      // 50
			std::uint32_t          vectorStride;  // 54
			std::uint32_t          floatStride;   // 58
			std::uint32_t          uint32Stride;  // 5C
			std::uint32_t          uint16Stride;  // 60
			std::uint32_t          uint8Stride;   // 64
		};
		static_assert(sizeof(VertexData) == 0x68);

		// members
		VertexData           data;  // 10
		hkxVertexDescription desc;  // 78
	};
	static_assert(sizeof(hkxVertexBuffer) == 0x88);
}
