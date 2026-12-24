#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE::NiCollisionTraversals
{
	/**
	 * A reference-counted interface of the Gamebryo collision traversals. No class of the four exes derives from it.
	 */
	class __declspec(novtable) IFindIntersections :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCollisionTraversals__IFindIntersections };
		static constexpr auto VTABLE{ VTABLE::NiCollisionTraversals__IFindIntersections };

		virtual ~IFindIntersections();  // 00

		// add
		virtual void Unk_01() = 0;  // 01
		virtual void Unk_02() = 0;  // 02
	};
	static_assert(sizeof(IFindIntersections) == 0x10);
}
