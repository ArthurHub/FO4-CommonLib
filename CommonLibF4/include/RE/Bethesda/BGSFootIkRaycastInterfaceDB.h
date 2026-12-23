#pragma once

#include "RE/Bethesda/BSIFootIkRaycastInterfaceDB.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * A BSIFootIkRaycastInterfaceDB of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSFootIkRaycastInterfaceDB :
		public BSIFootIkRaycastInterfaceDB,                  // 00
		public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSFootIkRaycastInterfaceDB };
		static constexpr auto VTABLE{ VTABLE::BGSFootIkRaycastInterfaceDB };

		// members
		std::uint8_t unk09[0x4F];  // 09
	};
	static_assert(sizeof(BGSFootIkRaycastInterfaceDB) == 0x58);
}
