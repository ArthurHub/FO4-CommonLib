#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkReferencedObject;

	class hkRootLevelContainer
	{
	public:
		struct NamedVariant
		{
		public:
			// members
			hkStringPtr         name;       // 00
			hkStringPtr         className;  // 08
			hkReferencedObject* variant;    // 10
		};
		static_assert(sizeof(NamedVariant) == 0x18);

		// members
		hkArray<NamedVariant> namedVariants;  // 00
	};
	static_assert(sizeof(hkRootLevelContainer) == 0x10);
}
