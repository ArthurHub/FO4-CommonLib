#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpPhysicsSceneData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpPhysicsSceneData };
		static constexpr auto VTABLE{ VTABLE::hknpPhysicsSceneData };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hknpPhysicsSceneData) == 0x28);
}
