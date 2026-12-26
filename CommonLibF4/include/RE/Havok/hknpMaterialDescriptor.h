#pragma once

#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hknpRefMaterial;

	struct hknpMaterialDescriptor
	{
	public:
		// members
		hkStringPtr      name;        // 00
		hknpRefMaterial* material;    // 08
		std::uint16_t    materialId;  // 10
	};
	static_assert(sizeof(hknpMaterialDescriptor) == 0x18);
}
