#pragma once

#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiTArray.h"

namespace RE
{
	class NiAVObject;

	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) BSNodeReferences :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSNodeReferences };
		static constexpr auto VTABLE{ VTABLE::BSNodeReferences };

		// members
		NiTPrimitiveArray<NiAVObject*> nodes;  // 10 - whose parents are looked up by name when a file is loaded
	};
	static_assert(sizeof(BSNodeReferences) == 0x28);
}
