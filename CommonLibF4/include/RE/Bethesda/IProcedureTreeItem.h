#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/TESCondition.h"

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
		virtual ~IProcedureTreeItem();                                                      // 00
		virtual void Copy();                                                                // 01 - PDB: BGSProcedureTreeProcedure::Copy(IProcedureTreeItem*,TESForm*)
		virtual void InitItem();                                                            // 02 - PDB: BGSProcedureTreeBranch::InitItem(TESForm*)
		virtual void Load();                                                                // 03 - PDB: BGSProcedureTreeConditionalItem::Load(TESFile*)
		virtual void Process();                                                             // 04 - PDB: BGSProcedureTreeSequence::Process(BGSProcessContext&)
		virtual void SetParameterListToPointerMode();                                       // 05 - PDB: BGSProcedureTreeBranch::SetParameterListToPointerMode(BGSPackageDataList&,bool)
		virtual void Unk_06();                                                              // 06
		virtual void CreateExecState();                                                     // 07 - PDB: BGSProcedureTreeConditionalItem::CreateExecState(void)
		virtual bool GetSuccessCompletesPackage();                                          // 08
		virtual bool GetCombatProcedure();                                                  // 09
		virtual void Unk_0A();                                                              // 0A
		virtual void GetCanSucceed();                                                       // 0B - PDB: BGSProcedureTreeBranch::GetCanSucceed(void)
		virtual bool GetAllowPreferredSpeed();                                              // 0C
		virtual void ReceiveVisitor();                                                      // 0D - PDB: BGSProcedureTreeBranch::ReceiveVisitor(IProcedureTreeVisitor&)
		virtual void Unk_0E();                                                              // 0E
		virtual void SetFlagOverrides();                                                    // 0F - PDB: BGSProcedureTreeSimultaneous::SetFlagOverrides(BGSPackageFlagOverrides*)
		virtual void Unk_10();                                                              // 10
		virtual bool ValidateExecState(IProcedureTreeExecState& a_procedureTreeExecState);  // 11
	};
	static_assert(sizeof(IProcedureTreeItem) == 0x8);

	/**
	 * A IProcedureTreeItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureTreeConditionalItem :
		public IProcedureTreeItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeConditionalItem };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeConditionalItem };

		// members
		TESCondition conditions;  // 08
	};
	static_assert(sizeof(BGSProcedureTreeConditionalItem) == 0x10);

	/**
	 * A BGSProcedureTreeConditionalItem of the engine's.
	 */
	class __declspec(novtable) BGSProcedureTreeBranch :
		public BGSProcedureTreeConditionalItem  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeBranch };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeBranch };

		// add
		virtual void AddChild();  // 12 - PDB: BGSProcedureTreeBranch::AddChild(IProcedureTreeItem*)

		// members
		BSTArray<IProcedureTreeItem*> children;  // 10
		std::uint32_t                 flags;     // 28
	};
	static_assert(sizeof(BGSProcedureTreeBranch) == 0x30);
}
