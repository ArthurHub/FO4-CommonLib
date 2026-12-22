#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * Havok's convex hull builder (the geometry tools' hull, used when the game makes convex shapes). The work is in a
	 * 0x1F0-byte implementation object the constructor makes, which points back at the hull.
	 */
	class __declspec(novtable) hkgpConvexHull :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpConvexHull };
		static constexpr auto VTABLE{ VTABLE::hkgpConvexHull };

		// members
		void*         impl;   // 10 - hkgpConvexHullImpl, freed by the destructor
		std::uint64_t unk18;  // 18 - 0 from the constructor
		std::uint64_t unk20;  // 20 - 0 from the constructor
	};
	static_assert(sizeof(hkgpConvexHull) == 0x28);
}
