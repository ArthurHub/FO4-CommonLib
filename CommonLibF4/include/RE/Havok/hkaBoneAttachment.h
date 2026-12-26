#pragma once

#include "RE/Havok/hkMatrix4.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkReferencedObject;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaBoneAttachment :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaBoneAttachment };
		static constexpr auto VTABLE{ VTABLE::hkaBoneAttachment };

		// members
		hkStringPtr                  originalSkeletonName;  // 10
		hkMatrix4f                   boneFromAttachment;    // 20
		hkRefPtr<hkReferencedObject> attachment;            // 60
		hkStringPtr                  name;                  // 68
		std::int16_t                 boneIndex;             // 70
	};
	static_assert(sizeof(hkaBoneAttachment) == 0x80);
}
