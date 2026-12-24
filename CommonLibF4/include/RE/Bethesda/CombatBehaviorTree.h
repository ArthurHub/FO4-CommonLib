#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatBehaviorTree
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTree };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTree };

		// add
		virtual void Initialize();  // 00

		// members
		std::uint8_t unk08[0x10];  // 08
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
}
