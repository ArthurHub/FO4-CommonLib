#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	/**
	 * A TESForm of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NavMeshObstacleCoverManager :
		public TESForm,                                           // 00
		public BSTSingletonImplicit<NavMeshObstacleCoverManager>  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::NavMeshObstacleCoverManager };
		static constexpr auto VTABLE{ VTABLE::NavMeshObstacleCoverManager };

		// members
		std::uint8_t unk21[0x2F];  // 21
	};
	static_assert(sizeof(NavMeshObstacleCoverManager) == 0x50);
}
