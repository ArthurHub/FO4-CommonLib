#pragma once

namespace RE
{
	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) IProcedureTreeExecState
	{
	public:
		static constexpr auto RTTI{ RTTI::IProcedureTreeExecState };
		static constexpr auto VTABLE{ VTABLE::IProcedureTreeExecState };

		// add
		virtual ~IProcedureTreeExecState();  // 00
		virtual void Unk_01();               // 01
		virtual void Unk_02();               // 02
		virtual void Unk_03();               // 03
		virtual void Unk_04();               // 04
		virtual void Unk_05();               // 05
		virtual void Unk_06();               // 06
		virtual void Unk_07();               // 07
		virtual void Unk_08();               // 08
	};
	static_assert(sizeof(IProcedureTreeExecState) == 0x8);

	/**
	 * A IProcedureTreeExecState of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeOneChildExecState :
		public IProcedureTreeExecState  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeOneChildExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeOneChildExecState };

		// add
		virtual void Unk_09();  // 09

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BGSProcedureTreeOneChildExecState) == 0x10);
}
