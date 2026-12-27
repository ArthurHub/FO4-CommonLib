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
		virtual ~IProcedureTreeExecState();        // 00
		virtual void CleanUp();                    // 01 - PDB: BGSProcedureHeadtrackExecState::CleanUp(BGSProcedureCleanUpContext&)
		virtual void RecycleChildren();            // 02 - PDB: BGSProcedureRangeExecState::RecycleChildren(void)
		virtual void GetDialogueTopicSelection();  // 03 - PDB: BGSProcedureTreeSimultaneousExecState::GetDialogueTopicSelection(void)
		virtual void GetHoldPositionLocation();    // 04 - PDB: BGSProcedureTreeSimultaneousExecState::GetHoldPositionLocation(void)
		virtual void Unk_05();                     // 05
		virtual void SaveGame();                   // 06 - PDB: BGSProcedureHeadtrackExecState::SaveGame(BGSSaveFormBuffer*,CustomActorPackageData*)
		virtual void LoadGame();                   // 07 - PDB: BGSProcedureHeadtrackExecState::LoadGame(BGSLoadFormBuffer*,CustomActorPackageData*)
		virtual void InitLoadGame();               // 08 - PDB: BGSProcedureRangeExecState::InitLoadGame(BGSLoadFormBuffer*)
	};
	static_assert(sizeof(IProcedureTreeExecState) == 0x8);

	/**
	 * A IProcedureTreeExecState of the engine's.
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
		IProcedureTreeExecState* childState;  // 08 - of the branch that runs, null for none
	};
	static_assert(sizeof(BGSProcedureTreeOneChildExecState) == 0x10);
}
