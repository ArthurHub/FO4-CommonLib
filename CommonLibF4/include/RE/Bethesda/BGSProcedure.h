#pragma once

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

#include "RE/Bethesda/IProcedure.h"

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

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureAcquireParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureAcquire :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureAcquireParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureAcquire };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureAcquire };
	};
	static_assert(sizeof(BGSProcedureAcquire) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureActivateParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureActivate :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureActivateParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureActivate };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureActivate };
	};
	static_assert(sizeof(BGSProcedureActivate) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureDialogueParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureDialogue :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureDialogueParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureDialogue };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureDialogue };
	};
	static_assert(sizeof(BGSProcedureDialogue) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureDialogueActivateParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureDialogueActivate :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureDialogueActivateParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureDialogueActivate };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureDialogueActivate };
	};
	static_assert(sizeof(BGSProcedureDialogueActivate) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureDoneParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureDone :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureDoneParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureDone };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureDone };
	};
	static_assert(sizeof(BGSProcedureDone) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureEatParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureEat :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureEatParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureEat };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureEat };
	};
	static_assert(sizeof(BGSProcedureEat) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureEscortParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureEscort :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureEscortParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureEscort };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureEscort };
	};
	static_assert(sizeof(BGSProcedureEscort) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureFindParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureFind :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureFindParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFind };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFind };
	};
	static_assert(sizeof(BGSProcedureFind) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureFleeParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureFlee :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureFleeParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFlee };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFlee };
	};
	static_assert(sizeof(BGSProcedureFlee) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureFlightGrabParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureFlightGrab :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureFlightGrabParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFlightGrab };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFlightGrab };
	};
	static_assert(sizeof(BGSProcedureFlightGrab) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureFollowParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureFollow :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureFollowParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFollow };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFollow };
	};
	static_assert(sizeof(BGSProcedureFollow) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureFollowTo :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureFollowToParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFollowTo };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFollowTo };

		// members
		std::uint8_t unk38[0x8];  // 38
	};
	static_assert(sizeof(BGSProcedureFollowTo) == 0x40);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureForceGreetParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureForceGreet :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureForceGreetParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureForceGreet };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureForceGreet };
	};
	static_assert(sizeof(BGSProcedureForceGreet) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureGuardParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureGuard :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureGuardParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureGuard };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureGuard };
	};
	static_assert(sizeof(BGSProcedureGuard) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureGuardAreaParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureGuardArea :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureGuardAreaParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureGuardArea };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureGuardArea };
	};
	static_assert(sizeof(BGSProcedureGuardArea) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureHeadtrackParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureHeadtrack :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureHeadtrackParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureHeadtrack };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureHeadtrack };
	};
	static_assert(sizeof(BGSProcedureHeadtrack) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureHoldPositionParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureHoldPosition :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureHoldPositionParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureHoldPosition };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureHoldPosition };
	};
	static_assert(sizeof(BGSProcedureHoldPosition) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureHoverParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureHover :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureHoverParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureHover };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureHover };
	};
	static_assert(sizeof(BGSProcedureHover) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureKeepAnEyeOnParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureKeepAnEyeOn :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureKeepAnEyeOnParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureKeepAnEyeOn };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureKeepAnEyeOn };
	};
	static_assert(sizeof(BGSProcedureKeepAnEyeOn) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureLockParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureLock :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureLockParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureLock };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureLock };
	};
	static_assert(sizeof(BGSProcedureLock) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureOrbitParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureOrbit :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureOrbitParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureOrbit };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureOrbit };
	};
	static_assert(sizeof(BGSProcedureOrbit) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedurePatrolParamTypes>.
	 */
	class __declspec(novtable) BGSProcedurePatrol :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedurePatrolParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedurePatrol };
		static constexpr auto VTABLE{ VTABLE::BGSProcedurePatrol };
	};
	static_assert(sizeof(BGSProcedurePatrol) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedurePlayIdleParamTypes>.
	 */
	class __declspec(novtable) BGSProcedurePlayIdle :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedurePlayIdleParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedurePlayIdle };
		static constexpr auto VTABLE{ VTABLE::BGSProcedurePlayIdle };
	};
	static_assert(sizeof(BGSProcedurePlayIdle) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedurePursueParamTypes>.
	 */
	class __declspec(novtable) BGSProcedurePursue :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedurePursueParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedurePursue };
		static constexpr auto VTABLE{ VTABLE::BGSProcedurePursue };
	};
	static_assert(sizeof(BGSProcedurePursue) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureRangeParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureRange :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureRangeParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureRange };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureRange };
	};
	static_assert(sizeof(BGSProcedureRange) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureSandboxParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureSandbox :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureSandboxParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSandbox };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSandbox };
	};
	static_assert(sizeof(BGSProcedureSandbox) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureSayParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureSay :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureSayParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSay };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSay };
	};
	static_assert(sizeof(BGSProcedureSay) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureSitParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureSit :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureSitParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSit };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSit };
	};
	static_assert(sizeof(BGSProcedureSit) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureSleepParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureSleep :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureSleepParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSleep };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSleep };
	};
	static_assert(sizeof(BGSProcedureSleep) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureStayAwayParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureStayAway :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureStayAwayParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureStayAway };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureStayAway };
	};
	static_assert(sizeof(BGSProcedureStayAway) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureTravelParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureTravel :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureTravelParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTravel };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTravel };
	};
	static_assert(sizeof(BGSProcedureTravel) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureUnlockParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureUnlock :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureUnlockParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUnlock };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUnlock };
	};
	static_assert(sizeof(BGSProcedureUnlock) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureUseIdleMarkerParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureUseIdleMarker :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureUseIdleMarkerParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUseIdleMarker };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUseIdleMarker };
	};
	static_assert(sizeof(BGSProcedureUseIdleMarker) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureUseMagicParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureUseMagic :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureUseMagicParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUseMagic };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUseMagic };
	};
	static_assert(sizeof(BGSProcedureUseMagic) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureUseWeaponParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureUseWeapon :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureUseWeaponParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUseWeapon };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUseWeapon };
	};
	static_assert(sizeof(BGSProcedureUseWeapon) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureWaitParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureWait :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureWaitParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureWait };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureWait };
	};
	static_assert(sizeof(BGSProcedureWait) == 0x38);

	/**
	 * A BGSProcedureTyped of the engine's. It adds no fields to BGSProcedureTyped<BGSProcedureBase, &kProcedureWanderParamTypes>.
	 */
	class __declspec(novtable) BGSProcedureWander :
		public BGSProcedureTyped<BGSProcedureBase, &kProcedureWanderParamTypes>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureWander };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureWander };
	};
	static_assert(sizeof(BGSProcedureWander) == 0x38);
}
