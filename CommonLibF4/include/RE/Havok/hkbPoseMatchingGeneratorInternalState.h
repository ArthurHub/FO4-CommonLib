#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbPoseMatchingGeneratorInternalState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPoseMatchingGeneratorInternalState };
		static constexpr auto VTABLE{ VTABLE::hkbPoseMatchingGeneratorInternalState };

		// members
		std::int32_t currentMatch;                // 10
		std::int32_t bestMatch;                   // 14
		float        timeSinceBetterMatch;        // 18
		float        error;                       // 1C
		hkBool       resetCurrentMatchLocalTime;  // 20
	};
	static_assert(sizeof(hkbPoseMatchingGeneratorInternalState) == 0x28);
}
