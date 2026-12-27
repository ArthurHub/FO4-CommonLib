#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * Keeps what the holotapes' programs save.
	 */
	class __declspec(novtable) HolotapeDataManager :
		public BSTSingletonSDM<HolotapeDataManager>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::HolotapeDataManager };
		static constexpr auto VTABLE{ VTABLE::HolotapeDataManager };

		// add
		virtual ~HolotapeDataManager();  // 00

		// members
		BSTArray<void*> data;  // 10 - what the holotapes' programs saved
	};
	static_assert(sizeof(HolotapeDataManager) == 0x28);
}
