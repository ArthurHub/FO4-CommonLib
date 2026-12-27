#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	struct BSPathEvent;

	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPathEventManager :
		public BSTSingletonSDM<BSPathEventManager>,  // 08
		public BSTEventSource<BSPathEvent>           // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPathEventManager };
		static constexpr auto VTABLE{ VTABLE::BSPathEventManager };

		// add
		virtual ~BSPathEventManager();  // 00

		// members
		std::uint64_t unk68[0x7];  // 68
	};
	static_assert(sizeof(BSPathEventManager) == 0xA0);
}
