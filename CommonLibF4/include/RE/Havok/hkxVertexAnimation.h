#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkxVertexBuffer.h"
#include "RE/Havok/hkxVertexDescription.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxVertexAnimation :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxVertexAnimation };
		static constexpr auto VTABLE{ VTABLE::hkxVertexAnimation };

		struct UsageMap
		{
		public:
			// members
			hkEnum<hkxVertexDescription::DataUsage, std::uint16_t> use;            // 00
			std::uint8_t                                           useIndexOrig;   // 02
			std::uint8_t                                           useIndexLocal;  // 03
		};
		static_assert(sizeof(UsageMap) == 0x4);

		// members
		float                 time;            // 10
		hkxVertexBuffer       vertData;        // 18
		hkArray<std::int32_t> vertexIndexMap;  // A0
		hkArray<UsageMap>     componentMap;    // B0
	};
	static_assert(sizeof(hkxVertexAnimation) == 0xC0);
}
