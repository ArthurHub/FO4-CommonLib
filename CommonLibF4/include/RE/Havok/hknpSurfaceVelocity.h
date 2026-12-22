#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpSurfaceVelocity :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSurfaceVelocity };
		static constexpr auto VTABLE{ VTABLE::hknpSurfaceVelocity };

		// add
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hknpSurfaceVelocity) == 0x10);
}
