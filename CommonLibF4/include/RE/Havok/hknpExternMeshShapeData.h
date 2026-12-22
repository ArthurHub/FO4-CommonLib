#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hknpExternMeshShapeData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpExternMeshShapeData };
		static constexpr auto VTABLE{ VTABLE::hknpExternMeshShapeData };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(hknpExternMeshShapeData) == 0x60);
}
