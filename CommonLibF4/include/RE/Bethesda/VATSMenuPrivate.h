#pragma once

#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/Bethesda/SWFToCodeFunctionHandler.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/Bethesda/VATS.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSBodyPart;
	class NiAVObject;

	class TESObjectWEAP;
	class TESObjectREFR;

	struct WeaponFiredEvent;

	namespace VATSMenuPrivate
	{
		enum class MenuStateIndex : std::uint32_t;

		/**
		 * A part of the target that V.A.T.S. can aim at.
		 */
		struct PartInfo
		{
		public:
			// members
			BGSBodyPart*                      bodyPart;   // 00 - null for the whole of a target without body part data
			NiPointer<NiAVObject>             node;       // 08
			BSTSmartPointer<VatsEffectTarget> highlight;  // 10
			std::int64_t                      unk18;      // 18 - -1 when made, as the next three
			std::int64_t                      unk20;      // 20
			float                             unk28;      // 28
			float                             unk2C;      // 2C
			std::uint32_t                     unk30;      // 30
			std::uint16_t                     unk34;      // 34
		};
		static_assert(sizeof(PartInfo) == 0x38);

		/**
		 * The V.A.T.S. menu's movie and what it shows.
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
			 * A target's place in the order from left to right.
			 */
			struct TargetHeading
			{
			public:
				// members
				std::uint32_t target;   // 00 - its index in targets
				float         heading;  // 04
			};
			static_assert(sizeof(TargetHeading) == 0x8);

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
			 * Moves the menu to another state. Nothing when it is in it already. State 1 waits for the player to aim down the
			 * sights and goes on to 2 at once when there is nothing to wait for.
			 */
			void SetMenuState(MenuStateIndex a_state)
			{
				using func_t = decltype(&VatsMenuObj::SetMenuState);
				static REL::Relocation<func_t> func{ REL::VariantID(1368828, 2224745, 0xBEE780) };  // VR: checked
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
				static REL::Relocation<func_t> func{ REL::VariantID(248713, 2224763, 0xBEF810) };  // VR: checked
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
				static REL::Relocation<func_t> func{ REL::VariantID(343428, 2224771, 0xBF1060) };  // VR: checked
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
			Scaleform::GFx::Movie*                  movie;               // VR 00D0 - counted
			std::uint8_t                            unk0D8[0x40];        // VR 00D8
			std::uint8_t                            unk118[0x18];        // VR 0118 - an array of 0x10-byte elements that start with a counted reference: the targets
			std::uint8_t                            unk130[0x8];         // VR 0130
			BSTSmallArray<bool, 26>                 limbShown;           // VR 0138 - by BGSBodyPartDefs::LIMB_ENUM
			BSTSmallArray<BSGFxShaderFXTarget*, 16> partObjects;         // VR 0168 - each part's in the movie, owned
			BSTSmallArray<PartInfo, 16>             parts;               // VR 01F8 - of the target that is aimed at
			std::uint8_t                            unk588[0xB90];       // VR 0588 - an array of 0xB8-byte elements, 16 of them in place
			std::uint32_t                           selectedPart;        // VR 1118 - its index in parts; -1 for none
			MenuStateIndex                          state;               // VR 111C
			std::uint64_t                           unk1120;             // VR 1120
			BSGFxShaderFXTarget                     resistances;         // VR 1128 - the next four are the movie's ResistancesInstance, ...
			BSGFxShaderFXTarget                     resistanceBrackets;  // VR 11D8
			BSGFxShaderFXTarget                     applyCritical;       // VR 1288
			BSGFxShaderFXTarget                     fourLeaf;            // VR 1338
			BSTSmartPointer<BSInputEnableLayer>     inputLayer;          // VR 13E8
			std::uint8_t                            unk13F0[0xBE];       // VR 13F0
			bool                                    onePart;             // VR 14AE - only the first part can be aimed at
			std::uint8_t                            unk14AF[0x9];        // VR 14AF
#else
			Scaleform::GFx::Movie*                  movie;               // 00D0 - counted
			std::uint8_t                            unk0D8[0x148];       // 00D8
			BSTArray<NiPointer<TESObjectREFR>>      targets;             // 0220
			BSTArray<TargetHeading>                 headings;            // 0238 - the targets from left to right
			BSTSmallArray<bool, 26>                 limbShown;           // 0250 - by BGSBodyPartDefs::LIMB_ENUM
			BSTSmallArray<BSGFxShaderFXTarget*, 16> partObjects;         // 0280 - each part's in the movie, a FXPartInfo, owned
			BSTSmallArray<PartInfo, 16>             parts;               // 0310 - of the target that is aimed at
			std::uint8_t                            unk6A0[0xB90];       // 06A0 - an array of 0xB8-byte elements, 16 of them in place
			std::uint32_t                           selectedTarget;      // 1230 - its index in headings; -1 for none
			std::uint32_t                           selectedPart;        // 1234 - its index in parts; -1 for none
			MenuStateIndex                          state;               // 1238
			std::uint64_t                           unk1240;             // 1240
			BSGFxShaderFXTarget                     resistances;         // 1248 - the next four are the movie's ResistancesInstance, ...
			BSGFxShaderFXTarget                     resistanceBrackets;  // 12F8
			BSGFxShaderFXTarget                     applyCritical;       // 13A8
			BSGFxShaderFXTarget                     fourLeaf;            // 1458
			BSTSmartPointer<BSInputEnableLayer>     inputLayer;          // 1508
			std::uint64_t                           unk1510;             // 1510
			BSTSmartPointer<VATSCommand>            currentCommand;      // 1518 - the attack that is played back
			std::uint8_t                            unk1520[0x84];       // 1520
			float                                   criticalMeter;       // 15A4 - the last frame's: the charge, and 100 for each stored one
			std::uint32_t                           criticalCount;       // 15A8 - the stored ones, the last frame's
			std::uint8_t                            unk15AC[0x23];       // 15AC
			bool                                    onePart;             // 15CF - only the first part can be aimed at
			std::uint8_t                            unk15D0[0x10];       // 15D0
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
			static REL::Relocation<func_t> func{ REL::VariantID(1414565, 2224731, 0xBEBCD0) };  // VR: checked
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
