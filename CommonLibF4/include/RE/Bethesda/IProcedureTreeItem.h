#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IProcedureTreeItem
	{
	public:
		static constexpr auto RTTI{ RTTI::IProcedureTreeItem };
		static constexpr auto VTABLE{ VTABLE::IProcedureTreeItem };

		// add
		virtual ~IProcedureTreeItem();  // 00
		virtual void Unk_01();          // 01
		virtual void Unk_02();          // 02
		virtual void Unk_03();          // 03
		virtual void Unk_04();          // 04
		virtual void Unk_05();          // 05
		virtual void Unk_06();          // 06
		virtual void Unk_07();          // 07
		virtual void Unk_08();          // 08
		virtual void Unk_09();          // 09
		virtual void Unk_0A();          // 0A
		virtual void Unk_0B();          // 0B
		virtual void Unk_0C();          // 0C
		virtual void Unk_0D();          // 0D
		virtual void Unk_0E();          // 0E
		virtual void Unk_0F();          // 0F
		virtual void Unk_10();          // 10
		virtual void Unk_11();          // 11
	};
	static_assert(sizeof(IProcedureTreeItem) == 0x8);

	/**
	 * A IProcedureTreeItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeConditionalItem :
		public IProcedureTreeItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeConditionalItem };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeConditionalItem };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BGSProcedureTreeConditionalItem) == 0x10);

	/**
	 * A BGSProcedureTreeConditionalItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeBranch :
		public BGSProcedureTreeConditionalItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeBranch };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeBranch };

		// add
		virtual void Unk_12();  // 12 - BGSProcedureTreeBranch::AddChild

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(BGSProcedureTreeBranch) == 0x30);
}
