#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkaSkeleton;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbCharacterAddedInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterAddedInfo };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterAddedInfo };

		// members
		std::uint64_t           characterId;        // 10
		hkStringPtr             instanceName;       // 18
		hkStringPtr             templateName;       // 20
		hkStringPtr             fullPathToProject;  // 28
		hkStringPtr             localScriptsPath;   // 30
		hkStringPtr             remoteScriptsPath;  // 38
		hkRefPtr<hkaSkeleton>   skeleton;           // 40
		hkQsTransformf          worldFromModel;     // 50
		hkArray<hkQsTransformf> poseModelSpace;     // 80
	};
	static_assert(sizeof(hkbCharacterAddedInfo) == 0x90);
}
