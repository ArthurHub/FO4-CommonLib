#pragma once

#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkLocalFrame;
	class hkReferencedObject;
	class hkbCharacter;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbHandle :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandle };
		static constexpr auto VTABLE{ VTABLE::hkbHandle };

		// members
		hkLocalFrame*                frame;               // 10
		hkRefPtr<hkReferencedObject> rigidBody;           // 18
		hkbCharacter*                character;           // 20
		std::int16_t                 animationBoneIndex;  // 28 - default -1
	};
	static_assert(sizeof(hkbHandle) == 0x30);
}
