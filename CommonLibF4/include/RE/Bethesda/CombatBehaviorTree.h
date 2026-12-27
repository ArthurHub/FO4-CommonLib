#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	class CombatBehaviorTreeNode;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) CombatBehaviorTree
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTree };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTree };

		// add
		virtual void Initialize();  // 00

		// members
		BSFixedString           name;  // 08
		CombatBehaviorTreeNode* root;  // 10
	};
	static_assert(sizeof(CombatBehaviorTree) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeAction :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeAction };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeAction };
	};
	static_assert(sizeof(CombatBehaviorTreeAction) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeAvoidThreat :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeAvoidThreat };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeAvoidThreat };
	};
	static_assert(sizeof(CombatBehaviorTreeAvoidThreat) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeChargingMovement :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeChargingMovement };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeChargingMovement };
	};
	static_assert(sizeof(CombatBehaviorTreeChargingMovement) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeCheckUnreachableTarget :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeCheckUnreachableTarget };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeCheckUnreachableTarget };
	};
	static_assert(sizeof(CombatBehaviorTreeCheckUnreachableTarget) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeFindValidLocation :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeFindValidLocation };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeFindValidLocation };
	};
	static_assert(sizeof(CombatBehaviorTreeFindValidLocation) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeFlee :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeFlee };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeFlee };
	};
	static_assert(sizeof(CombatBehaviorTreeFlee) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeRangedMovement :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeRangedMovement };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeRangedMovement };
	};
	static_assert(sizeof(CombatBehaviorTreeRangedMovement) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeReturnToCombatArea :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeReturnToCombatArea };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeReturnToCombatArea };
	};
	static_assert(sizeof(CombatBehaviorTreeReturnToCombatArea) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeSearch :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeSearch };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeSearch };
	};
	static_assert(sizeof(CombatBehaviorTreeSearch) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeUseCover :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeUseCover };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeUseCover };
	};
	static_assert(sizeof(CombatBehaviorTreeUseCover) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorMoveInCover :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorMoveInCover };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorMoveInCover };
	};
	static_assert(sizeof(CombatBehaviorMoveInCover) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeAcquireObject :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeAcquireObject };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeAcquireObject };
	};
	static_assert(sizeof(CombatBehaviorTreeAcquireObject) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeChargingCloseMovement :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeChargingCloseMovement };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeChargingCloseMovement };
	};
	static_assert(sizeof(CombatBehaviorTreeChargingCloseMovement) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeFlankingMovement :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeFlankingMovement };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeFlankingMovement };
	};
	static_assert(sizeof(CombatBehaviorTreeFlankingMovement) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields to CombatBehaviorTree.
	 */
	class __declspec(novtable) CombatBehaviorTreeFlight :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeFlight };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeFlight };
	};
	static_assert(sizeof(CombatBehaviorTreeFlight) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeActionEquipmentSelector :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeActionEquipmentSelector };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeActionEquipmentSelector };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeActionEquipmentSelector) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeBlock :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeBlock };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeBlock };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeBlock) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeBow :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeBow };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeBow };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeBow) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeCloseMovement :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeCloseMovement };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeCloseMovement };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeCloseMovement) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeCombat :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeCombat };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeCombat };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeCombat) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeFindAttackLocation :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeFindAttackLocation };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeFindAttackLocation };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeFindAttackLocation) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeGrenade :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeGrenade };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeGrenade };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeGrenade) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeGun :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeGun };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeGun };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeGun) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeHide :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeHide };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeHide };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeHide) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeLowCombat :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeLowCombat };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeLowCombat };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeLowCombat) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeMagic :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeMagic };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeMagic };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeMagic) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeMelee :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeMelee };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeMelee };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeMelee) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeMovement :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeMovement };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeMovement };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeMovement) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeMovementRequest :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeMovementRequest };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeMovementRequest };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeMovementRequest) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeThrow :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeThrow };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeThrow };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeThrow) == 0x18);

	/**
	 * A CombatBehaviorTree of the engine's. It adds no fields.
	 */
	class __declspec(novtable) CombatBehaviorTreeUsePotion :
		public CombatBehaviorTree  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeUsePotion };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeUsePotion };

		// override (CombatBehaviorTree)
		void Initialize() override;  // 00
	};
	static_assert(sizeof(CombatBehaviorTreeUsePotion) == 0x18);
}
