#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbWorld :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbWorld };
		static constexpr auto VTABLE{ VTABLE::hkbWorld };

		// add
		virtual void Step();  // 04 - PDB: hkbWorld::step(float,hkJobQueue*,hkThreadPool*)

		// members
		std::uint8_t unk10[0x130];  // 10
	};
	static_assert(sizeof(hkbWorld) == 0x140);
}
