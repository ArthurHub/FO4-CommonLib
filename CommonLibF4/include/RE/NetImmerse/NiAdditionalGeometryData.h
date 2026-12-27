#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiAdditionalGeometryData :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAdditionalGeometryData };
		static constexpr auto VTABLE{ VTABLE::NiAdditionalGeometryData };

		// members
		std::uint32_t revisionID;        // 10
		std::uint16_t vertexCount;       // 14
		std::uint8_t  dataStreamCount;   // 16
		std::uint8_t  unk17;             // 17
		void*         dataStreams;       // 18
		std::uint8_t  dataBlocks[0x18];  // 20 - an array of pointers
	};
	static_assert(sizeof(NiAdditionalGeometryData) == 0x38);
}
