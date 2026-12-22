#pragma once

#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMemorySnapshotProcess :
		public hkReferencedObject,  // 00
		public hkProcess            // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemorySnapshotProcess };
		static constexpr auto VTABLE{ VTABLE::hkMemorySnapshotProcess };
	};
	static_assert(sizeof(hkMemorySnapshotProcess) == 0x40);
}
