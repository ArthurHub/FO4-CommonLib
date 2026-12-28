#pragma once

#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/Bethesda/SWFToCodeFunctionHandler.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class TESObjectWEAP;
	class TESObjectREFR;

	struct WeaponFiredEvent;

	namespace VATSMenuPrivate
	{
		enum class MenuStateIndex : std::uint32_t;

		/**
		 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) VatsMenuObj :
			public BSGFxShaderFXTarget,                    // 00
			public BSInputEventUser,                       // B0
			public BSTEventSink<WeaponFiredEvent>,         // C0
			public BSTEventSink<TESContainerChangedEvent>  // C8
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSMenuPrivate__VatsMenuObj };
			static constexpr auto VTABLE{ VTABLE::VATSMenuPrivate__VatsMenuObj };

			class FXPartInfo;

			/**
			 * Spends the critical hit on the next attack, as the button in the menu does.
			 */
			void ExecuteCritical()
			{
				using func_t = decltype(&VatsMenuObj::ExecuteCritical);
				static REL::Relocation<func_t> func{ REL::VariantID(811362, 2224752, 0xBEEDF0) };  // VR: checked
				return func(this);
			}

			/**
			 * Moves the menu to another state. Nothing when it is in it already.
			 */
			void SetMenuState(MenuStateIndex a_state)
			{
				using func_t = decltype(&VatsMenuObj::SetMenuState);
				static REL::Relocation<func_t> func{ REL::VariantID(1368828, 2224745, 0xBEE780) };  // VR: tested
				return func(this, a_state);
			}

			/**
			 * Aims at a body part of the target, by its place in the list of parts.
			 */
			void SelectPart(std::uint32_t a_index)
			{
				using func_t = decltype(&VatsMenuObj::SelectPart);
				static REL::Relocation<func_t> func{ REL::VariantID(1376525, 2224746, 0xBEEBA0) };  // VR: checked
				return func(this, a_index);
			}

			/**
			 * Goes to the next target, or to the one before, and around at the end. The name is ours.
			 */
			void CycleTarget(bool a_forward)
			{
				using func_t = decltype(&VatsMenuObj::CycleTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(292739, 2224750, 0) };  // VR: broken (VR has none)
				return func(this, a_forward);
			}

			/**
			 * Collects the targets anew when the time of fVATSTargetUpdateSec is over, and sorts them.
			 */
			void UpdateTargets(float a_delta)
			{
				using func_t = decltype(&VatsMenuObj::UpdateTargets);
				static REL::Relocation<func_t> func{ REL::VariantID(248713, 2224763, 0xBEF810) };  // VR: tested
				return func(this, a_delta);
			}

			/**
			 * Aims at another target, by its place in the list that goes from left to right.
			 */
			void SelectTarget(std::uint32_t a_index)
			{
				using func_t = decltype(&VatsMenuObj::SelectTarget);
				static REL::Relocation<func_t> func{ REL::VariantID(470131, 2224767, 0) };  // VR: broken (VR has none)
				return func(this, a_index);
			}

			/**
			 * The menu's step of a frame: the state's time, the target's parts and their places on the screen.
			 */
			void UpdateState(float a_delta)
			{
				using func_t = decltype(&VatsMenuObj::UpdateState);
				static REL::Relocation<func_t> func{ REL::VariantID(343428, 2224771, 0xBF1060) };  // VR: tested
				return func(this, a_delta);
			}

			/**
			 * FO4VR's SelectTarget: takes the target itself; null takes the aim off.
			 */
			void SelectTargetVR(const NiPointer<TESObjectREFR>& a_target)
			{
				using func_t = decltype(&VatsMenuObj::SelectTargetVR);
				static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xBF0570) };  // VR: checked
				return func(this, a_target);
			}

			// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			std::uint8_t unkD0[0x13E8];  // VR D0
#else
			std::uint8_t unkD0[0x1510];  // D0
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(VatsMenuObj) == 0x14B8);
#else
		static_assert(sizeof(VatsMenuObj) == 0x15E0);
#endif

		/**
		 * Whether V.A.T.S. can target the reference now; false for an empty handle or one without 3D.
		 */
		[[nodiscard]] inline bool IsValidVATSTarget(const ObjectRefHandle& a_ref, bool a_checkAccumulated)
		{
			using func_t = bool (*)(const ObjectRefHandle&, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(989489, 2224730) };  // VR: tested
			return func(a_ref, a_checkAccumulated);
		}

		/**
		 * Whether V.A.T.S. can target the actor now.
		 */
		[[nodiscard]] inline bool IsValidVATSTarget(const ActorHandle& a_actor, bool a_checkAccumulated)
		{
			using func_t = bool (*)(const ActorHandle&, bool);
			static REL::Relocation<func_t> func{ REL::RelocationID(391948, 2224729) };  // VR: tested
			return func(a_actor, a_checkAccumulated);
		}

		/**
		 * What the VATS menu changes in the game while it is open: cameras, meters, the player's action points.
		 */
		class GameState
		{
		public:
			/**
			 * Sets the game up for a state of the menu.
			 */
			void ChangeState(MenuStateIndex a_state)
			{
				using func_t = decltype(&GameState::ChangeState);
				static REL::Relocation<func_t> func{ REL::VariantID(358301, 2224736, 0xBEC9E0) };  // VR: checked
				return func(this, a_state);
			}

			// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			float actionPointRestoreMult;  // 00
			bool  cullBloodSplatter;       // 04
#else
			float worldFOV;                // 00 - this and the others: what the menu has changed, to put it back
			float actionPointRestoreMult;  // 04
			bool  cullFirstPerson;         // 08
			bool  cullBloodSplatter;       // 09
#endif
		};

		/**
		 * The states of the VATS menu, in the game's own numbers. Which is which isn't mapped.
		 */
		enum class MenuStateIndex : std::uint32_t
		{
		};

		/**
		 * Fills the list of what VATS may aim at: actors, mines and the like within 5000 units that the camera sees.
		 * a_onlyAccumulated keeps those that were drawn.
		 */
		inline void CollectPotentialTargets(bool a_onlyAccumulated)
		{
			using func_t = decltype(&CollectPotentialTargets);
			static REL::Relocation<func_t> func{ REL::VariantID(1414565, 2224731, 0xBEBCD0) };  // VR: tested
			return func(a_onlyAccumulated);
		}

		/**
		 * How many shots one attack in VATS fires with a weapon.
		 */
		[[nodiscard]] inline std::uint32_t GetNumVATSRoundsToFire(BGSObjectInstanceT<TESObjectWEAP> a_weapon)
		{
			using func_t = decltype(&GetNumVATSRoundsToFire);
			static REL::Relocation<func_t> func{ REL::VariantID(1076921, 2224734, 0x1068470) };  // VR: checked
			return func(a_weapon);
		}
	}

	namespace VATSMenuPrivate
	{
		/**
		 * What the VATS menu's movie calls: SelectPart, QueueAction, StartPlayback, CycleTarget, ExecuteCritical,
		 * CancelPlayback.
		 */
		class __declspec(novtable) ASFunctionHandler :
			public SWFToCodeFunctionHandler  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSMenuPrivate__ASFunctionHandler };
			static constexpr auto VTABLE{ VTABLE::VATSMenuPrivate__ASFunctionHandler };

			// override (SWFToCodeFunctionHandler)
			~ASFunctionHandler() override;           // 00
			void Call(const Params&) override;       // 01
			void MapCodeObjectFunctions() override;  // 02

			// members
			VatsMenuObj* menu;  // 10 - the menu it calls
		};
		static_assert(sizeof(ASFunctionHandler) == 0x18);

		/**
		 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped. VR does not have it.
		 */
		class __declspec(novtable) VatsMenuObj::FXPartInfo :
			public BSGFxShaderFXTarget  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::VATSMenuPrivate__VatsMenuObj__FXPartInfo };
			static constexpr auto VTABLE{ VTABLE::VATSMenuPrivate__VatsMenuObj__FXPartInfo };

			// members
			std::uint8_t unkB0[0x168];  // B0
		};
		static_assert(sizeof(VatsMenuObj::FXPartInfo) == 0x218);
	}
}
