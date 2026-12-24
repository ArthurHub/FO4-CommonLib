#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatBehaviorTreeNode
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeNode };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeNode };

		// add
		virtual ~CombatBehaviorTreeNode();  // 00
		virtual void Unk_01();              // 01
		virtual void Unk_02();              // 02
		virtual void Unk_03();              // 03
		virtual void Unk_04();              // 04
		virtual void Unk_05();              // 05
		virtual void Unk_06();              // 06
		virtual void Unk_07();              // 07
		virtual void Unk_08();              // 08
		virtual void Unk_09();              // 09

		// members
		std::uint8_t unk08[0x20];  // 08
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
		virtual void Unk_0A();  // 0A
	};
	static_assert(sizeof(CombatBehaviorTreeCreateContextNodeBase) == 0x28);

	/**
	 * A CombatBehaviorTreeNode of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatBehaviorTreeLinkNode :
		public CombatBehaviorTreeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeLinkNode };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeLinkNode };

		// members
		std::uint8_t unk28[0x8];  // 28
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
	 * A CombatBehaviorTreeNode of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) CombatBehaviorTreeWrapperNode :
		public CombatBehaviorTreeNode  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CombatBehaviorTreeWrapperNode };
		static constexpr auto VTABLE{ VTABLE::CombatBehaviorTreeWrapperNode };

		// members
		std::uint8_t unk28[0x8];  // 28
	};
	static_assert(sizeof(CombatBehaviorTreeWrapperNode) == 0x30);
}
