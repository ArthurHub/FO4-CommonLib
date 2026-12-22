#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpBroadPhaseConfig :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBroadPhaseConfig };
		static constexpr auto VTABLE{ VTABLE::hknpBroadPhaseConfig };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
	};
	static_assert(sizeof(hknpBroadPhaseConfig) == 0x10);
}
