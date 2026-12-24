#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Havok/hknpShapeTagCodec.h"

namespace RE
{
	/**
	 * A hknpShapeTagCodec of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpBSShapeCodec :
		public hknpShapeTagCodec,                 // 00
		public BSTSingletonSDM<hknpBSShapeCodec>  // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSShapeCodec };
		static constexpr auto VTABLE{ VTABLE::hknpBSShapeCodec };

		// members
		std::uint8_t unk19[0x7];  // 19
	};
	static_assert(sizeof(hknpBSShapeCodec) == 0x20);
}
