#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbAnimationBindingWithTriggers :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAnimationBindingWithTriggers };
		static constexpr auto VTABLE{ VTABLE::hkbAnimationBindingWithTriggers };

		/**
		 * The constructor.
		 */
		[[nodiscard]] hkbAnimationBindingWithTriggers* ctor()
		{
			using func_t = decltype(&hkbAnimationBindingWithTriggers::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(374483, 2260595) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbAnimationBindingWithTriggers) == 0x30);
}
