#pragma once

#include "RE/Bethesda/bhkCharacterController.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hclShape;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hclCollidable :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclCollidable };
		static constexpr auto VTABLE{ VTABLE::hclCollidable };

		// members
		hkStringPtr        name;                    // 10
		hkTransformf       transform;               // 20
		hkVector4f         linearVelocity;          // 60
		hkVector4f         angularVelocity;         // 70
		hkBool             pinchDetectionEnabled;   // 80
		std::int8_t        pinchDetectionPriority;  // 81
		float              pinchDetectionRadius;    // 84
		hkRefPtr<hclShape> shape;                   // 88
	};
	static_assert(sizeof(hclCollidable) == 0x90);
}
