#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCharacterSteppedInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterSteppedInfo };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterSteppedInfo };

		// members
		std::uint64_t           characterId;                // 10
		float                   deltaTime;                  // 18
		hkQsTransformf          worldFromModel;             // 20
		hkArray<hkQsTransformf> poseModelSpace;             // 50
		hkArray<hkQsTransformf> rigidAttachmentTransforms;  // 60
	};
	static_assert(sizeof(hkbCharacterSteppedInfo) == 0x70);
}
