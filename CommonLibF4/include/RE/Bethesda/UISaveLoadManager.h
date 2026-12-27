#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) UISaveLoadManager :
		public BSTSingletonSDM<UISaveLoadManager>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::UISaveLoadManager };
		static constexpr auto VTABLE{ VTABLE::UISaveLoadManager };

		// add
		virtual ~UISaveLoadManager();  // 00

		// members
		std::uint64_t unk10[0xA];  // 10
	};
	static_assert(sizeof(UISaveLoadManager) == 0x60);
}
