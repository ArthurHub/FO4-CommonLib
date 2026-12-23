#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/IiStateTaggingListenerSingleton.h"

namespace RE
{
	/**
	 * A IiStateTaggingListenerSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSiStateTaggingListenerSingleton :
		public IiStateTaggingListenerSingleton,                   // 00
		public BSTSingletonSDM<BSiStateTaggingListenerSingleton>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BSiStateTaggingListenerSingleton };
		static constexpr auto VTABLE{ VTABLE::BSiStateTaggingListenerSingleton };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(BSiStateTaggingListenerSingleton) == 0x10);
}
