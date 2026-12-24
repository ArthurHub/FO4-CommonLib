#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * The interface of the manager of the static avoid nodes; the game's is StaticAvoidNodeManager.
	 */
	class __declspec(novtable) IStaticAvoidNodeManager :
		public BSTSingletonExplicit<IStaticAvoidNodeManager>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IStaticAvoidNodeManager };
		static constexpr auto VTABLE{ VTABLE::IStaticAvoidNodeManager };

		virtual ~IStaticAvoidNodeManager();  // 00

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
	};
	static_assert(sizeof(IStaticAvoidNodeManager) == 0x8);
}
