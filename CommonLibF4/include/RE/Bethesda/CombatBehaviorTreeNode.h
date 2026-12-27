#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) CombatBehaviorTreeNode
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeNode };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeNode };

		// add
		virtual ~CombatBehaviorTreeNode();                                        // 00
		virtual void Unk_01();                                                    // 01
		virtual void Enter();                                                     // 02 - PDB: CombatBehaviorTreeNodeObject<CombatBehaviorRepeat>::Enter(CombatBehaviorThread*)
		virtual void Exit();                                                      // 03 - PDB: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::Exit(CombatBehaviorThread*)
		virtual void Update();                                                    // 04 - PDB: CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector>>::Update(CombatBehaviorThread*)
		virtual void Abort();                                                     // 05 - PDB: CombatBehaviorTreeNodeObjectBase<CombatBehaviorComposite<CombatBehaviorMovementIdle,CombatBehaviorTrackTarget>>::Abort(CombatBehaviorThread*)
		virtual void SaveGame();                                                  // 06 - PDB: CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector>>::SaveGame(CombatBehaviorThread*,BGSSaveFormBuffer*)
		virtual void LoadGame();                                                  // 07 - PDB: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::LoadGame(CombatBehaviorThread*,BGSLoadFormBuffer*)
		virtual bool Validate(CombatBehaviorTreeNode* a_combatBehaviorTreeNode);  // 08
		virtual void GetType();                                                   // 09 - PDB: CombatBehaviorTreeCreateContextNodeBase::GetType(void)

		// members
		BSFixedString            name;        // 08
		CombatBehaviorTreeNode*  parent;      // 10
		CombatBehaviorTreeNode** children;    // 18
		std::uint32_t            childCount;  // 20
	};
	static_assert(sizeof(CombatBehaviorTreeNode) == 0x28);

	/**
	 * A CombatBehaviorTreeNode of the engine's. It adds no fields to CombatBehaviorTreeNode.
	 */
	class __declspec(novtable) CombatBehaviorTreeCreateContextNodeBase :
		public CombatBehaviorTreeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeCreateContextNodeBase };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeCreateContextNodeBase };

		// add
		virtual void UpdateContext();  // 0A - PDB: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::UpdateContext(CombatBehaviorThread*,CombatBehaviorContextBase*)
	};
	static_assert(sizeof(CombatBehaviorTreeCreateContextNodeBase) == 0x28);

	/**
	 * A CombatBehaviorTreeNode of the engine's.
	 */
	class __declspec(novtable) CombatBehaviorTreeLinkNode :
		public CombatBehaviorTreeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeLinkNode };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeLinkNode };

		// members
		BSFixedString treeName;  // 28 - of the tree it goes on in
	};
	static_assert(sizeof(CombatBehaviorTreeLinkNode) == 0x30);

	/**
	 * A CombatBehaviorTreeNode of the engine's. It adds no fields to CombatBehaviorTreeNode.
	 */
	class __declspec(novtable) CombatBehaviorTreeRootNode :
		public CombatBehaviorTreeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeRootNode };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeRootNode };
	};
	static_assert(sizeof(CombatBehaviorTreeRootNode) == 0x28);

	/**
	 * A CombatBehaviorTreeNode of the engine's.
	 */
	class __declspec(novtable) CombatBehaviorTreeWrapperNode :
		public CombatBehaviorTreeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeWrapperNode };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeWrapperNode };

		// members
		CombatBehaviorTreeNode* wrappedNode;  // 28 - every call goes on to it
	};
	static_assert(sizeof(CombatBehaviorTreeWrapperNode) == 0x30);
}
