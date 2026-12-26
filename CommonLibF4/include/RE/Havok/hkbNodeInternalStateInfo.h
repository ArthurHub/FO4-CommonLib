#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkReferencedObject;
	class hkbReferencedGeneratorSyncInfo;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbNodeInternalStateInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbNodeInternalStateInfo };
		static constexpr auto VTABLE{ VTABLE::hkbNodeInternalStateInfo };

		// members
		hkRefPtr<hkbReferencedGeneratorSyncInfo> syncInfo;               // 10
		hkStringPtr                              name;                   // 18
		hkRefPtr<hkReferencedObject>             internalState;          // 20
		std::uint16_t                            nodeId;                 // 28
		hkBool                                   hasActivateBeenCalled;  // 2A
		hkBool                                   isModifierEnabled;      // 2B
	};
	static_assert(sizeof(hkbNodeInternalStateInfo) == 0x30);
}
