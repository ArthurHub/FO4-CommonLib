#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbTransitionEffect.h"

namespace RE
{
	class hkbProjectStringData;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbProjectData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbProjectData };
		static constexpr auto VTABLE{ VTABLE::hkbProjectData };

		// members
		hkVector4f                                          worldUpWS;         // 10
		hkRefPtr<hkbProjectStringData>                      stringData;        // 20
		hkEnum<hkbTransitionEffect::EventMode, std::int8_t> defaultEventMode;  // 28
	};
	static_assert(sizeof(hkbProjectData) == 0x30);
}
