#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkReferencedObject;
	struct hkxAttribute;

	struct hkxAttribute
	{
	public:
		enum class Hint : std::int32_t
		{
			kNone = 0,
			kIgnore = 1,
			kTransform = 2,
			kScale = 4,
			kTransformAndScale = 6,
			kFlip = 8
		};

		// members
		hkStringPtr         name;   // 00
		hkReferencedObject* value;  // 08
	};
	static_assert(sizeof(hkxAttribute) == 0x10);

	struct hkxAttributeGroup
	{
	public:
		// members
		hkStringPtr           name;        // 00
		hkArray<hkxAttribute> attributes;  // 08
	};
	static_assert(sizeof(hkxAttributeGroup) == 0x18);
}
