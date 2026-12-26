#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	struct hkbStateChooser :
		public hkReferencedObject  // 00
	{
	public:
	};
	static_assert(sizeof(hkbStateChooser) == 0x10);
}
