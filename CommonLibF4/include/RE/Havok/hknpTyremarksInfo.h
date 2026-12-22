#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpTyremarksInfo :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpTyremarksInfo };
		static constexpr auto VTABLE{ VTABLE::hknpTyremarksInfo };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05 - hknpTyremarksInfo::getWheelTyremarksStrips

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hknpTyremarksInfo) == 0x28);
}
