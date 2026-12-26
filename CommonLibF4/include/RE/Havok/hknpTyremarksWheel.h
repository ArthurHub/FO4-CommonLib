#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	struct hknpTyremarkPoint;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpTyremarksWheel :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpTyremarksWheel };
		static constexpr auto VTABLE{ VTABLE::hknpTyremarksWheel };

		// members
		std::int32_t               currentPosition;  // 10
		std::int32_t               numPoints;        // 14
		hkArray<hknpTyremarkPoint> tyremarkPoints;   // 18
	};
	static_assert(sizeof(hknpTyremarksWheel) == 0x28);
}
