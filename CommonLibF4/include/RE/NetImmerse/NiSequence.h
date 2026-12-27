#pragma once

#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiTArray.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) NiSequence :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiSequence };
		static constexpr auto VTABLE{ VTABLE::NiSequence };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiSequence };

		// members
		char*                    name;               // 10
		NiTPrimitiveArray<char*> objectNames;        // 18 - the object each controller is for
		std::uint8_t             controllers[0x18];  // 30 - a NiTObjectArray of counted NiTimeController
		void*                    textKeys;           // 48 - a counted NiTextKeyExtraData
		std::uint32_t            textKeyReference;   // 50
	};
	static_assert(sizeof(NiSequence) == 0x58);
}
