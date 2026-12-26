#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCameraVariablesChangedCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCameraVariablesChangedCommand };
		static constexpr auto VTABLE{ VTABLE::hkbCameraVariablesChangedCommand };

		// members
		hkArray<hkStringPtr> cameraVariableFloatNames;   // 10
		hkArray<float>       cameraFloatValues;          // 20
		hkArray<hkStringPtr> cameraVariableVectorNames;  // 30
		hkArray<hkVector4f>  cameraVectorValues;         // 40
	};
	static_assert(sizeof(hkbCameraVariablesChangedCommand) == 0x50);
}
