#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbClipGenerator.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbClipGeneratorInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbClipGeneratorInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbClipGeneratorInternalState };

		// members
		hkQsTransformf                  extractedMotion;                     // 10
		hkArray<hkbClipGenerator::Echo> echos;                               // 40
		float                           localTime;                           // 50
		float                           time;                                // 54
		float                           previousUserControlledTimeFraction;  // 58
		std::int32_t                    bufferSize;                          // 5C
		hkBool                          atEnd;                               // 60
		hkBool                          ignoreStartTime;                     // 61
		hkBool                          pingPongBackward;                    // 62
	};
	static_assert(sizeof(hkbClipGeneratorInternalState) == 0x70);
}
