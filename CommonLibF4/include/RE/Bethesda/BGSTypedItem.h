#pragma once

#include "RE/Bethesda/IAIWorldLocation.h"
#include "RE/Bethesda/IProcedureTreeExecState.h"
#include "RE/Bethesda/IProcedureTreeItem.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class TESObjectREFR;

	/**
	 * The engine's typed form of a procedure-tree item or a world location: Base's interface, with the item's own
	 * type (T) answering the type query. It adds no virtual function and no member: an instantiation is Base's size.
	 */
	template <class T, class Base>
	class __declspec(novtable) BGSTypedItem :
		public Base  // 00
	{
	public:
		using value_type = T;
	};

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSAIWorldLocationInteriorCell :
		public BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocationInteriorCell };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocationInteriorCell };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSAIWorldLocationInteriorCell) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSAIWorldLocationPointRadius :
		public BGSTypedItem<BGSAIWorldLocationPointRadius, BGSAIWorldLocation>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocationPointRadius };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocationPointRadius };

		// members
		std::uint8_t unk08[0x30];  // 08
	};
	static_assert(sizeof(BGSAIWorldLocationPointRadius) == 0x38);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSAIWorldLocationPrimitive :
		public BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocationPrimitive };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocationPrimitive };

		// members
		std::uint8_t unk08[0x78];  // 08
	};
	static_assert(sizeof(BGSAIWorldLocationPrimitive) == 0x80);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSAIWorldLocationRefRadius :
		public BGSTypedItem<BGSAIWorldLocationRefRadius, BGSAIWorldLocation>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSAIWorldLocationRefRadius };
		static constexpr auto VTABLE{ VTABLE::BGSAIWorldLocationRefRadius };

		/**
		 * The constructor: a place around a reference. What the last number is for isn't settled.
		 */
		[[nodiscard]] BGSAIWorldLocationRefRadius* ctor(const NiPointer<TESObjectREFR>& a_ref, float a_radius, float a_unk3)
		{
			using func_t = decltype(&BGSAIWorldLocationRefRadius::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(964254, 2188379) };  // VR: checked
			return func(this, a_ref, a_radius, a_unk3);
		}

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSAIWorldLocationRefRadius) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureAcquireExecState :
		public BGSTypedItem<BGSProcedureAcquireExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureAcquireExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureAcquireExecState };

		// members
		std::uint8_t unk08[0x40];  // 08
	};
	static_assert(sizeof(BGSProcedureAcquireExecState) == 0x48);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureDialogueActivateExecState :
		public BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureDialogueActivateExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureDialogueActivateExecState };

		// members
		std::uint8_t unk08[0x38];  // 08
	};
	static_assert(sizeof(BGSProcedureDialogueActivateExecState) == 0x40);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureDialogueExecState :
		public BGSTypedItem<BGSProcedureDialogueExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureDialogueExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureDialogueExecState };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSProcedureDialogueExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. It adds no fields to BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState>.
	 */
	class __declspec(novtable) BGSProcedureDoneExecState :
		public BGSTypedItem<BGSProcedureDoneExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureDoneExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureDoneExecState };
	};
	static_assert(sizeof(BGSProcedureDoneExecState) == 0x8);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureEatExecState :
		public BGSTypedItem<BGSProcedureEatExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureEatExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureEatExecState };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BGSProcedureEatExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureEscortExecState :
		public BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureEscortExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureEscortExecState };

		// members
		std::uint8_t unk08[0x78];  // 08
	};
	static_assert(sizeof(BGSProcedureEscortExecState) == 0x80);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureFindExecState :
		public BGSTypedItem<BGSProcedureFindExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFindExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFindExecState };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BGSProcedureFindExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureFleeExecState :
		public BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFleeExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFleeExecState };

		// members
		std::uint8_t unk08[0x60];  // 08
	};
	static_assert(sizeof(BGSProcedureFleeExecState) == 0x68);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureFlightGrabExecState :
		public BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFlightGrabExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFlightGrabExecState };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSProcedureFlightGrabExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureFollowExecState :
		public BGSTypedItem<BGSProcedureFollowExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureFollowExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureFollowExecState };

		// members
		std::uint8_t unk08[0x68];  // 08
	};
	static_assert(sizeof(BGSProcedureFollowExecState) == 0x70);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureHeadtrackExecState :
		public BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureHeadtrackExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureHeadtrackExecState };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BGSProcedureHeadtrackExecState) == 0x10);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureHoldPositionExecState :
		public BGSTypedItem<BGSProcedureHoldPositionExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureHoldPositionExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureHoldPositionExecState };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSProcedureHoldPositionExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureHoverExecState :
		public BGSTypedItem<BGSProcedureHoverExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureHoverExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureHoverExecState };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSProcedureHoverExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureKeepAnEyeOnExecState :
		public BGSTypedItem<BGSProcedureKeepAnEyeOnExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureKeepAnEyeOnExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureKeepAnEyeOnExecState };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BGSProcedureKeepAnEyeOnExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureOrbitExecState :
		public BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureOrbitExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureOrbitExecState };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSProcedureOrbitExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedurePatrolExecState :
		public BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedurePatrolExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedurePatrolExecState };

		// members
		std::uint8_t unk08[0x78];  // 08
	};
	static_assert(sizeof(BGSProcedurePatrolExecState) == 0x80);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedurePlayIdleExecState :
		public BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<TESPickNewIdleEvent>                                      // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedurePlayIdleExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedurePlayIdleExecState };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(BGSProcedurePlayIdleExecState) == 0x28);

	class MovementMessageUpdateRequestImmediate;

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureRangeExecState :
		public BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<MovementMessageUpdateRequestImmediate>                 // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureRangeExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureRangeExecState };

		// members
		std::uint8_t unk10[0xF0];  // 10
	};
	static_assert(sizeof(BGSProcedureRangeExecState) == 0x100);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureSandboxExecState :
		public BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSandboxExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSandboxExecState };

		// members
		std::uint8_t unk08[0xE8];  // 08
	};
	static_assert(sizeof(BGSProcedureSandboxExecState) == 0xF0);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureSayExecState :
		public BGSTypedItem<BGSProcedureSayExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSayExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSayExecState };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BGSProcedureSayExecState) == 0x10);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureSitSleepExecState :
		public BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureSitSleepExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureSitSleepExecState };

		// members
		std::uint8_t unk08[0x20];  // 08
	};
	static_assert(sizeof(BGSProcedureSitSleepExecState) == 0x28);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureStayAwayExecState :
		public BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureStayAwayExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureStayAwayExecState };

		// members
		std::uint8_t unk08[0x38];  // 08
	};
	static_assert(sizeof(BGSProcedureStayAwayExecState) == 0x40);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTravelExecState :
		public BGSTypedItem<BGSProcedureTravelExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTravelExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTravelExecState };

		// members
		std::uint8_t unk08[0x28];  // 08
	};
	static_assert(sizeof(BGSProcedureTravelExecState) == 0x30);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeRandomExecState :
		public BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeRandomExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeRandomExecState };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(BGSProcedureTreeRandomExecState) == 0x30);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeSequenceExecState :
		public BGSTypedItem<BGSProcedureTreeSequenceExecState, BGSProcedureTreeOneChildExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeSequenceExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeSequenceExecState };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BGSProcedureTreeSequenceExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeSimultaneousExecState :
		public BGSTypedItem<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeSimultaneousExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeSimultaneousExecState };

		// members
		std::uint8_t unk08[0x18];  // 08
	};
	static_assert(sizeof(BGSProcedureTreeSimultaneousExecState) == 0x20);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeStackedExecState :
		public BGSTypedItem<BGSProcedureTreeStackedExecState, BGSProcedureTreeOneChildExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeStackedExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeStackedExecState };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BGSProcedureTreeStackedExecState) == 0x18);

	struct WeaponFiredEvent;

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureUseWeaponExecState :
		public BGSTypedItem<BGSProcedureUseWeaponExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<WeaponFiredEvent>                                          // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUseWeaponExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUseWeaponExecState };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(BGSProcedureUseWeaponExecState) == 0x50);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureWaitExecState :
		public BGSTypedItem<BGSProcedureWaitExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureWaitExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureWaitExecState };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BGSProcedureWaitExecState) == 0x10);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureWanderExecState :
		public BGSTypedItem<BGSProcedureWanderExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureWanderExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureWanderExecState };

		// members
		std::uint8_t unk08[0x28];  // 08
	};
	static_assert(sizeof(BGSProcedureWanderExecState) == 0x30);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureActivateExecState :
		public BGSTypedItem<BGSProcedureActivateExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<AttachReference::Event>,                                  // 08
		public BSTEventSink<TESFurnitureEvent>                                        // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureActivateExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureActivateExecState };

		// members
		std::uint8_t unk18[0x50];  // 18
	};
	static_assert(sizeof(BGSProcedureActivateExecState) == 0x68);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeRandom :
		public BGSTypedItem<BGSProcedureTreeRandom, BGSProcedureTreeBranch>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeRandom };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeRandom };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(BGSProcedureTreeRandom) == 0x38);

	/**
	 * A BGSTypedItem of the engine's. It adds no fields to BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>.
	 */
	class __declspec(novtable) BGSProcedureTreeSequence :
		public BGSTypedItem<BGSProcedureTreeSequence, BGSProcedureTreeBranch>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeSequence };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeSequence };
	};
	static_assert(sizeof(BGSProcedureTreeSequence) == 0x30);

	/**
	 * A BGSTypedItem of the engine's. It adds no fields to BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>.
	 */
	class __declspec(novtable) BGSProcedureTreeStacked :
		public BGSTypedItem<BGSProcedureTreeStacked, BGSProcedureTreeBranch>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeStacked };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeStacked };
	};
	static_assert(sizeof(BGSProcedureTreeStacked) == 0x30);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureGuardExecState :
		public BGSTypedItem<BGSProcedureGuardExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureGuardExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureGuardExecState };

		// members
		std::uint8_t unk08[0x28];  // 08
	};
	static_assert(sizeof(BGSProcedureGuardExecState) == 0x30);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureLockUnlockExecState :
		public BGSTypedItem<BGSProcedureLockUnlockExecState, IProcedureTreeExecState>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureLockUnlockExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureLockUnlockExecState };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(BGSProcedureLockUnlockExecState) == 0x18);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureUseIdleMarkerExecState :
		public BGSTypedItem<BGSProcedureUseIdleMarkerExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<TESPickNewIdleEvent>                                           // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUseIdleMarkerExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUseIdleMarkerExecState };

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(BGSProcedureUseIdleMarkerExecState) == 0x48);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureUseMagicExecState :
		public BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState>,  // 00
		public BSTEventSink<TESSpellCastEvent>                                        // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureUseMagicExecState };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureUseMagicExecState };

		// members
		std::uint8_t unk10[0x50];  // 10
	};
	static_assert(sizeof(BGSProcedureUseMagicExecState) == 0x60);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeProcedure :
		public BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeProcedure };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeProcedure };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BGSProcedureTreeProcedure) == 0x18);

	/**
	 * A BGSTypedItem of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSProcedureTreeSimultaneous :
		public BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSProcedureTreeSimultaneous };
		static constexpr auto VTABLE{ VTABLE::BGSProcedureTreeSimultaneous };

		// override (BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>)
		~BGSProcedureTreeSimultaneous() override;  // 00

		// members
		std::uint8_t unk30[0x10];  // 30
	};
	static_assert(sizeof(BGSProcedureTreeSimultaneous) == 0x40);
}
