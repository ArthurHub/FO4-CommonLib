#pragma once

namespace RE
{
	struct BGSProcedureParamInfo;

	// Each procedure's parameter table, named here only as BGSProcedureTyped's template argument (the engine's
	// instantiations take their addresses). They are not defined: don't use them as values.
	extern const BGSProcedureParamInfo* const kProcedureAcquireParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureActivateParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureDialogueActivateParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureDialogueParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureDoneParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureEatParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureEscortParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureFindParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureFleeParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureFlightGrabParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureFollowParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureFollowToParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureForceGreetParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureGuardAreaParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureGuardParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureHeadtrackParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureHoldPositionParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureHoverParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureKeepAnEyeOnParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureLockParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureOrbitParamTypes;
	extern const BGSProcedureParamInfo* const kProcedurePatrolParamTypes;
	extern const BGSProcedureParamInfo* const kProcedurePlayIdleParamTypes;
	extern const BGSProcedureParamInfo* const kProcedurePursueParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureRangeParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureSandboxParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureSayParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureSitParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureSleepParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureStayAwayParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureTravelParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureUnlockParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureUseIdleMarkerParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureUseMagicParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureUseWeaponParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureWaitParamTypes;
	extern const BGSProcedureParamInfo* const kProcedureWanderParamTypes;

	/**
	 * A procedure (BGSProcedureBase) typed by its parameter table: overrides 4 of BGSProcedureBase's slots and adds one,
	 * and no member, so an instantiation is BGSProcedureBase's size.
	 */
	template <class Base, const BGSProcedureParamInfo* const* ParamTypes>
	class __declspec(novtable) BGSProcedureTyped :
		public Base  // 00
	{
	public:
		// add
		virtual void Unk_23();  // 23
	};
}
