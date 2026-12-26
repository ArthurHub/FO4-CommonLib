#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpGlobals :
		public hkReferencedObject,       // 00
		public hkSingleton<hknpGlobals>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpGlobals };
		static constexpr auto VTABLE{ VTABLE::hknpGlobals };

		// members
		std::byte           triangleShape[0xF0];  // 010 - a hknpInplaceTriangleShape
		hkArray<hkVector4f> directions;           // 100 - 49 unit vectors spread over a sphere
	};
	static_assert(sizeof(hknpGlobals) == 0x110);
}
