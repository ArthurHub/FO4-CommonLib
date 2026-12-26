#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbProjectStringData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbProjectStringData };
		static constexpr auto VTABLE{ VTABLE::hkbProjectStringData };

		// members
		hkArray<hkStringPtr> animationFilenames;  // 10
		hkArray<hkStringPtr> behaviorFilenames;   // 20
		hkArray<hkStringPtr> characterFilenames;  // 30
		hkArray<hkStringPtr> eventNames;          // 40
		hkStringPtr          animationPath;       // 50
		hkStringPtr          behaviorPath;        // 58
		hkStringPtr          characterPath;       // 60
		hkStringPtr          scriptsPath;         // 68
		hkStringPtr          fullPathToSource;    // 70
		hkStringPtr          rootPath;            // 78
	};
	static_assert(sizeof(hkbProjectStringData) == 0x80);
}
