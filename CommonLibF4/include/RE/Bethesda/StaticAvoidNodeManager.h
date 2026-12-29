#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/IStaticAvoidNodeManager.h"

namespace RE
{
	/**
	 * A IStaticAvoidNodeManager of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) StaticAvoidNodeManager :
		public IStaticAvoidNodeManager,                 // 00
		public BSTEventSink<CellAttachDetachEvent>,     // 08
		public BSTSingletonSDM<StaticAvoidNodeManager>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::StaticAvoidNodeManager };
		static constexpr auto VTABLE{ VTABLE::StaticAvoidNodeManager };

		// members
		std::uint8_t unk11[0x37];  // 11
		BSSpinLock   unk48;        // 48
	};
	static_assert(sizeof(StaticAvoidNodeManager) == 0x50);
}
