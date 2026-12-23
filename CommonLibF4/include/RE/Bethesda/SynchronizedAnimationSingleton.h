#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/ISynchronizedAnimationSingleton.h"

namespace RE
{
	/**
	 * A ISynchronizedAnimationSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) SynchronizedAnimationSingleton :
		public ISynchronizedAnimationSingleton,                 // 00
		public BSTSingletonSDM<SynchronizedAnimationSingleton>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::SynchronizedAnimationSingleton };
		static constexpr auto VTABLE{ VTABLE::SynchronizedAnimationSingleton };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(SynchronizedAnimationSingleton) == 0x10);
}
