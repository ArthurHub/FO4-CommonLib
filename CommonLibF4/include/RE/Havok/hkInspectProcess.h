#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkProcess.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVariant.h"

namespace RE
{
	class hkVisualDebugger;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkInspectProcess :
		public hkReferencedObject,  // 00
		public hkProcess            // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkInspectProcess };
		static constexpr auto VTABLE{ VTABLE::hkInspectProcess };

		// members
		hkArray<hkVariant> autoUpdateObjects;  // 40
		hkVisualDebugger*  visualDebugger;     // 50
		void*              cache;              // 58 - a hkPlatformObjectWriter::Cache
	};
	static_assert(sizeof(hkInspectProcess) == 0x60);
}
