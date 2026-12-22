#pragma once

#include "RE/Havok/hkBaseObject.h"

namespace RE
{
	/**
	 * Turns a composite shape's children on and off by shape key. hknpShape::CreateShapeKeyMask makes the shape's own
	 * kind; a change counts once CommitChanges ran.
	 */
	struct __declspec(novtable) hknpShapeKeyMask :
		public hkBaseObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpShapeKeyMask };
		static constexpr auto VTABLE{ VTABLE::hknpShapeKeyMask };

		// add
		virtual void         SetShapeKeyEnabled(std::uint32_t a_key, bool a_enabled) = 0;  // 02
		virtual void         CommitChanges() = 0;                                          // 03
		virtual bool         IsShapeKeyEnabled(std::uint32_t a_key) const = 0;             // 04
		virtual std::int32_t CalcSize() const = 0;                                         // 05 - the mask's size in bytes
	};
	static_assert(sizeof(hknpShapeKeyMask) == 0x8);
}
