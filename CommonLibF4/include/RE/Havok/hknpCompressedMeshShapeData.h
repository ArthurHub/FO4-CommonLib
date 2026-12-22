#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hknpCompressedMeshShapeData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompressedMeshShapeData };
		static constexpr auto VTABLE{ VTABLE::hknpCompressedMeshShapeData };

		// members
		std::uint8_t unk10[0xC0];  // 10
	};
	static_assert(sizeof(hknpCompressedMeshShapeData) == 0xD0);
}
