#pragma once

#include "RE/Bethesda/BGSDefaultObjectManager.h"
#include "RE/Bethesda/BSInputEventReceiver.h"
#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSpring.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/IMovementInterface.h"
#include "RE/Bethesda/Settings.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class BSInputEnableLayer;

	class TESObjectREFR;

	class MenuModeChangeEvent;
	class MenuOpenCloseEvent;
	class QuickContainerStateEvent;
	class UserEventEnabledEvent;

	struct ActivateHandler;
	struct AttackBlockHandler;
	struct AutoMoveHandler;
	struct GrabRotationHandler;
	struct JumpHandler;
	struct MeleeThrowHandler;
	struct MovementHandler;
	struct PipboyLightHandler;
	struct ReadyWeaponHandler;
	struct RunHandler;
	struct SneakHandler;
	struct SprintHandler;
	struct TeleportHandler;
	struct TESFurnitureEvent;
	struct TogglePOVHandler;
	struct ToggleRunHandler;
	struct VrSwimHandler;

	class __declspec(novtable) ActionInput
	{
	public:
		static constexpr auto RTTI{ RTTI::ActionInput };
		static constexpr auto VTABLE{ VTABLE::ActionInput };

		enum class ACTIONPRIORITY
		{
			kImperative,
			kQueue,
			kTry
		};

		struct Data
		{
		public:
			union
			{
				float         f;
				std::int32_t  i;
				std::uint32_t ui;
			};  //00
		};

		virtual ~ActionInput();  // 00

		// add
		virtual void Unk_01();  // 01 - the game's answers 0
		virtual void Unk_02();  // 02 - the game's answers 0
		virtual void Unk_03();  // 03 - the game's answers 0

		// members
		NiPointer<TESObjectREFR>                    ref;         // 08
		NiPointer<TESObjectREFR>                    targetRef;   // 10
		BGSAction*                                  action;      // 18
		REX::EnumSet<ACTIONPRIORITY, std::uint32_t> priority;    // 20
		Data                                        ActionData;  // 24
	};
	static_assert(sizeof(ActionInput) == 0x28);

	// What an action resolved to: BGSActionData's second base, at 0x28 of it.
	class ActionOutput
	{
	public:
		static constexpr auto RTTI{ RTTI::ActionOutput };

		/**
		 * What became of an action. The names of the last three are ours.
		 */
		enum class ACTION_RESULTS : std::int32_t
		{
			kNotAllowed = -1,
			kNone = 0,
			kSequence = 1,  // an animation sequence was added
			kNoEvent = 2    // the idle's event starts with "NA_": nothing is sent to the graph
		};

		// members
		BSFixedString animEvent;        // 00
		BSFixedString targetAnimEvent;  // 08
		std::uint32_t result;           // 10
		TESIdleForm*  idle;             // 18
		TESIdleForm*  animObjectIdle;   // 20 - the idle that brings an anim object
		std::uint32_t sequenceIndex;    // 28
	};
	static_assert(sizeof(ActionOutput) == 0x30);

	// An action on its way through the idles: what it was resolved to. The members without a name are the engine's.
	// RENAMED: the members from 0x28 to 0x58 are ActionOutput's, its second base: animEvent, targetAnimEvent and idle keep
	// their names; unk38, unk48 and unk50 are ActionOutput's unk10, unk20 and unk28, and pad54 is ActionOutput's padding.
	class __declspec(novtable) BGSActionData :
		public ActionInput,  // 00
		public ActionOutput  // 28
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSActionData };
		static constexpr auto VTABLE{ VTABLE::BGSActionData };

		// add
		virtual BGSActionData* CreateCopy();  // 04 - a new object of the same class, with this one's input and output
		virtual bool           DoIt();        // 05 - BGSActionData's answers false

		// members
		std::uint32_t flags;  // 58
	};
	static_assert(sizeof(BGSActionData) == 0x60);

	class __declspec(novtable) TESActionData :
		public BGSActionData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESActionData };
		static constexpr auto VTABLE{ VTABLE::TESActionData };

		// override (BGSActionData)
		BGSActionData* CreateCopy() override;  // 04

		// Plays the idle the action leads to for its reference. False when no idle's conditions hold or the graph refuses it.
		// CHANGED: virtual (slot 05, as the game's vtable has it); a call through a BGSActionData* now dispatches.
		bool DoIt() override  // 05
		{
			using func_t = decltype(&TESActionData::DoIt);
			static REL::Relocation<func_t> func{ REL::RelocationID(390914, 2234273) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(TESActionData) == 0x60);

	// An action of any actor, made and destroyed by the engine: ScopedActionData(priority, actor, action)->DoIt().
	// PlayerControls::DoAction is the player's.
	class ScopedActionData
	{
	public:
		ScopedActionData(ActionInput::ACTIONPRIORITY a_priority, TESObjectREFR* a_ref, BGSAction* a_action, TESObjectREFR* a_target = nullptr, ActionInput::Data a_data = {})
		{
			using func_t = TESActionData* (*)(void*, ActionInput::ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, ActionInput::Data);
			static REL::Relocation<func_t> func{ REL::RelocationID(1307135, 2211562) };  // VR: tested
			func(buffer, a_priority, a_ref, a_action, a_target, a_data);
		}

		ScopedActionData(const ScopedActionData&) = delete;

		~ScopedActionData()
		{
			// the deleting destructor, without the delete
			using func_t = void (*)(void*, std::uint32_t);
			(*reinterpret_cast<func_t**>(buffer))[0](buffer, 0);
		}

		ScopedActionData& operator=(const ScopedActionData&) = delete;

		[[nodiscard]] TESActionData* get() noexcept { return reinterpret_cast<TESActionData*>(buffer); }
		TESActionData*               operator->() noexcept { return get(); }

	private:
		// members
		alignas(TESActionData) std::byte buffer[sizeof(TESActionData)];  // 00
	};
	static_assert(sizeof(ScopedActionData) == sizeof(TESActionData));

	struct PlayerControlsData
	{
	public:
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// one wand's state; the defaults are the constructor's
		struct WandData
		{
		public:
			// members
			std::int32_t unk00{ -1 };  // 00
			NiPoint3     unk04;        // 04
			NiMatrix3    unk10;        // 10 - identity
			NiPoint2     unk40;        // 40
			std::int32_t unk48{ 2 };   // 48
		};
		static_assert(sizeof(WandData) == 0x50);
#endif

		// members
		NiPoint2 moveInputVec;            // 00
		NiPoint2 lookInputVec;            // 08
		NiPoint2 lookInputVecNormalized;  // 10
		NiPoint2 prevMoveVec;             // 18
		NiPoint2 prevLookVec;             // 20
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		WandData wands[2];  // VR 30 - left, right
#endif
		BSSpring::SpringState<NiPoint3> rotationSpeedSpring;        // 28, VR D0
		bool                            autoMove;                   // 44, VR EC
		bool                            running;                    // 45, VR ED
		bool                            togglePOV;                  // 46, VR EE
		bool                            vanityModeEnabled;          // 47, VR EF
		bool                            checkHeldStates;            // 48, VR F0
		bool                            setupHeldStatesForRelease;  // 49, VR F1
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(PlayerControlsData, rotationSpeedSpring) == 0xD0);
	static_assert(offsetof(PlayerControlsData, running) == 0xED);
	static_assert(sizeof(PlayerControlsData) == 0x100);
#else
	static_assert(sizeof(PlayerControlsData) == 0x4C);
#endif

	class PlayerInputHandler :
		public BSInputEventUser  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerInputHandler };
		static constexpr auto VTABLE{ VTABLE::PlayerInputHandler };

		explicit constexpr PlayerInputHandler(PlayerControlsData& a_data) noexcept :
			data(a_data)
		{}

		// NOLINTNEXTLINE(modernize-use-override)
		virtual ~PlayerInputHandler() = default;  // 00

		// add
		virtual void PerFrameUpdate() { return; };  // 09

		// members
		PlayerControlsData& data;                       // 10
		bool                inQuickContainer{ false };  // 18 - VR: of the primary hand
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool inQuickContainerSecondary{ false };  // VR 19
#endif
	};
	static_assert(sizeof(PlayerInputHandler) == 0x20);

	class HeldStateHandler :
		public PlayerInputHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HeldStateHandler };
		static constexpr auto VTABLE{ VTABLE::HeldStateHandler };

		explicit constexpr HeldStateHandler(PlayerControlsData& a_data) noexcept :
			PlayerInputHandler(a_data)
		{}

		// NOLINTNEXTLINE(modernize-use-override)
		virtual ~HeldStateHandler() = default;  // 00

		// add
		virtual void UpdateHeldStateActive(const ButtonEvent* a_event)  // 10
		{
			heldStateActive = a_event && (a_event->value != 0.0F || a_event->heldDownSecs < 0.0F);
		}

		virtual void SetHeldStateActive(bool a_flag) { heldStateActive = a_flag; }  // 11

		// members
		bool heldStateActive{ false };      // 20
		bool triggerReleaseEvent{ false };  // 21
	};
	static_assert(sizeof(HeldStateHandler) == 0x28);

	// The activate button: activates what the player looks at, and holds it for the long press.
	struct __declspec(novtable) ActivateHandler :
		public HeldStateHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ActivateHandler };
		static constexpr auto VTABLE{ VTABLE::ActivateHandler };

		// members
		BSInputEnableLayer* inputLayer;  // 28 - counted
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// the first four for each hand, by the wand of the button
		bool          pressRegistered[2];                   // VR 30
		bool          buttonHoldDebounceGrab[2];            // VR 32
		bool          buttonHoldDebounceExitPowerArmor[2];  // VR 34
		bool          heldButtonActionSuccess[2];           // VR 36
		float         unk38[2];                             // VR 38
		std::uint16_t unk40;                                // VR 40
		std::uint32_t unk44;                                // VR 44
		std::uint32_t unk48;                                // VR 48
		bool          processingLoopingActivate;            // VR 4C
#else
		bool pressRegistered;                   // 30
		bool buttonHoldDebounceGrab;            // 31
		bool buttonHoldDebounceExitPowerArmor;  // 32
		bool heldButtonActionSuccess;           // 33
		bool processingLoopingActivate;         // 34
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ActivateHandler) == 0x50);
#else
	static_assert(sizeof(ActivateHandler) == 0x38);
#endif

	struct AttackBlockHandler :
		public HeldStateHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AttackBlockHandler };
		static constexpr auto VTABLE{ VTABLE::AttackBlockHandler };

		enum class POWER_ATTACK_STATE
		{
			kNone,
			kLeft,
			kRight,
			kDual
		};

		// Whether the player is throwing a grenade or a mine right now.
		[[nodiscard]] static bool IsPlayerThrowingWeapon()
		{
			using func_t = decltype(&AttackBlockHandler::IsPlayerThrowingWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(1229807, 2234897) };  // VR: checked
			return func();
		}

		/**
		 * Starts the player's attack with the right hand's weapon, as pressing the attack button does once its timer
		 * has run out: it does nothing while attackTimer is above zero or an attack started on the last frame.
		 */
		void DoRightAttack()
		{
			using func_t = decltype(&AttackBlockHandler::DoRightAttack);
			static REL::Relocation<func_t> func{ REL::RelocationID(1085820, 2234874) };  // VR: tested
			return func(this);
		}

		/**
		* Handles the aim / block button.
		*/
		void HandleLeftAttackEvent(const ButtonEvent* a_event)
		{
			using func_t = decltype(&AttackBlockHandler::HandleLeftAttackEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(437499, 2234892, 0xFCAC00) };  // VR: checked
			return func(this, a_event);
		}

		/**
		* Handles the attack button.
		*/
		void HandleRightAttackEvent(const ButtonEvent* a_event)
		{
			using func_t = decltype(&AttackBlockHandler::HandleRightAttackEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(300076, 2234896, 0xFCB100) };  // VR: checked
			return func(this, a_event);
		}

		/**
		 * Takes the sights up when **a_pressed is set and down when it isn't. HandleLeftAttackEvent's own lambda. The
		 * name is ours.
		 */
		static void HandleAimPress(const bool* const* a_pressed)
		{
			using func_t = decltype(&AttackBlockHandler::HandleAimPress);
			static REL::Relocation<func_t> func{ REL::VariantID(199244, 2234843, 0xFC4660) };  // VR: checked
			return func(a_pressed);
		}

		/**
		 * Starts a power attack when the button has been held long enough, and again after each further delay. Only between a press and
		 * its release: both delays are null before the first press, and with checkForPowerAttack at kNone the action it asks for is
		 * past the last default object, which can crash.
		 */
		void HandlePowerAttacks(float a_heldSeconds)
		{
			using func_t = decltype(&AttackBlockHandler::HandlePowerAttacks);
			static REL::Relocation<func_t> func{ REL::VariantID(659734, 2234895, 0xFCB060) };  // VR: tested
			return func(this, a_heldSeconds);
		}

		// members
		std::uint64_t                                   dualAttackStartTime;         // 28
		BSFixedString                                   debounceEvent;               // 30
		REX::EnumSet<POWER_ATTACK_STATE, std::uint32_t> checkForPowerAttack;         // 38
		std::uint32_t                                   numPowerAttacks;             // 3C
		SettingT<INISettingCollection>*                 initialDelay;                // 40
		SettingT<INISettingCollection>*                 subsequentDelay;             // 48
		float                                           attackTimer;                 // 50
		std::uint64_t                                   rightAttackTimestamp;        // 58
		float                                           rightAttackHeldSeconds;      // 60
		float                                           rightAttackLastHeldSeconds;  // 64
		float                                           rightAttackLatchEngage;      // 68
		float                                           rightAttackLatchRelease;     // 6C
		bool                                            debounce;                    // 70
		bool                                            castAttemptMade;             // 71
		bool                                            leftAttackButtonHeld;        // 72
		bool                                            rightAttackButtonHeld;       // 73
		bool                                            rightAttackQueued;           // 74
		bool                                            rightAttackPrevFrame;        // 75
		bool                                            setAttackTimer;              // 76
		bool                                            checkPostMeleeActions;       // 77
		bool                                            checkPostThrowActions;       // 78
	};
	static_assert(sizeof(AttackBlockHandler) == 0x80);

	class LookHandler :
		public PlayerInputHandler
	{
	public:
		static constexpr auto RTTI{ RTTI::LookHandler };
		static constexpr auto VTABLE{ VTABLE::LookHandler };

		explicit constexpr LookHandler(PlayerControlsData& a_data) noexcept :
			PlayerInputHandler(a_data)
		{}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		NiPoint2 thumbstickInputVec;  // VR 20 - the stick's last deflection
#endif
		float thumbstickMaxedSec{ 0.0f };  // 20, VR 28
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(LookHandler) == 0x30);
#else
	static_assert(sizeof(LookHandler) == 0x28);
#endif

	struct AutoMoveHandler :
		public PlayerInputHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::AutoMoveHandler };
		static constexpr auto VTABLE{ VTABLE::AutoMoveHandler };

		explicit constexpr AutoMoveHandler(PlayerControlsData& a_data) noexcept :
			PlayerInputHandler(a_data)
		{}
	};
	static_assert(sizeof(AutoMoveHandler) == 0x20);

	struct JumpHandler :
		public PlayerInputHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::JumpHandler };
		static constexpr auto VTABLE{ VTABLE::JumpHandler };

		explicit constexpr JumpHandler(PlayerControlsData& a_data) noexcept :
			PlayerInputHandler(a_data)
		{}

		// members
		bool debounceAlternateExit{ false };  // 20
	};
	static_assert(sizeof(JumpHandler) == 0x28);

	struct MeleeThrowHandler :
		public HeldStateHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MeleeThrowHandler };
		static constexpr auto VTABLE{ VTABLE::MeleeThrowHandler };

		explicit constexpr MeleeThrowHandler(PlayerControlsData& a_data) noexcept :
			HeldStateHandler(a_data)
		{}

		// members
		bool buttonHoldDebounce{ false };  // 28
		bool pressRegistered{ false };     // 29
		bool queueThrow{ false };          // 2A
	};
	static_assert(sizeof(MeleeThrowHandler) == 0x30);

	struct ReadyWeaponHandler :
		public PlayerInputHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ReadyWeaponHandler };
		static constexpr auto VTABLE{ VTABLE::ReadyWeaponHandler };

		explicit constexpr ReadyWeaponHandler(PlayerControlsData& a_data) noexcept :
			PlayerInputHandler(a_data)
		{}

		// members
		bool actionTaken{ false };  // 20
	};
	static_assert(sizeof(ReadyWeaponHandler) == 0x28);

	// On VR the stick sneaks as well: JumpHandler and SneakHandler also override OnThumbstickEvent there.
	struct SneakHandler :
		public PlayerInputHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SneakHandler };
		static constexpr auto VTABLE{ VTABLE::SneakHandler };

		explicit constexpr SneakHandler(PlayerControlsData& a_data) noexcept :
			PlayerInputHandler(a_data)
		{}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool heldInPowerArmor{ false };  // VR 20 - the button was held down in power armor: its release doesn't sneak
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(SneakHandler) == 0x28);
#else
	static_assert(sizeof(SneakHandler) == 0x20);
#endif

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	// VR only: the three handlers CreatePlayerControlHandlers (VR 0xFC2910) adds to the flat game's, at PlayerControls
	// VR 310, 318 and 320. None has IDs.
	struct TeleportHandler :
		public HeldStateHandler  // 00
	{
	public:
		// members
		float         unk28;  // 28
		std::uint32_t unk2C;  // 2C
	};
	static_assert(sizeof(TeleportHandler) == 0x30);

	struct PipboyLightHandler :
		public HeldStateHandler  // 00
	{
	public:
		// members
		bool unk28;  // 28
	};
	static_assert(sizeof(PipboyLightHandler) == 0x30);

	struct VrSwimHandler :
		public HeldStateHandler  // 00
	{
	public:
		// members
		std::byte     unk28[0x90];  // 28 - the constructor leaves these to the allocator
		std::uint64_t unkB8;        // B8
		std::byte     unkC0[0x8];   // C0
		std::uint16_t unkC8;        // C8
	};
	static_assert(sizeof(VrSwimHandler) == 0xD0);
#endif

	class __declspec(novtable) PlayerControls :
		BSInputEventReceiver,                    // 000
		BSTEventSink<MenuOpenCloseEvent>,        // 010
		BSTEventSink<MenuModeChangeEvent>,       // 018
		BSTEventSink<TESFurnitureEvent>,         // 020
		BSTEventSink<UserEventEnabledEvent>,     // 028
		IMovementPlayerControls,                 // 030
		BSTEventSink<QuickContainerStateEvent>,  // 038
		BSTSingletonSDM<PlayerControls>          // 040
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayerControls };
		static constexpr auto VTABLE{ VTABLE::PlayerControls };

		// The graphs topGraphPoint and graphPoints hold; the ini's [Controls] calls them Move3rd, Move1st and Look.
		enum class LERP_GRAPH
		{
			kMovementThird = 0,
			kMovementFirst = 1,
			kLooking = 2
		};

		static PlayerControls* GetSingleton()
		{
			static REL::Relocation<PlayerControls**> singleton{ REL::RelocationID(544871, 2692013, 544871, 4799306) };
			return *singleton;
		}

		/**
		* The ID of CreatePlayerControlHandlers(PlayerControls*), which makes the player's input handlers once, as the
		* controls are built. F4SE hooks its start to add its own handler; a second call would add a second set.
		*/
		static constexpr REL::VariantID CreatePlayerControlHandlersID{ 992114, 2234820, 0xFC2910 };  // VR: tested

		[[nodiscard]] static bool QAllowChangePOV()
		{
			using func_t = decltype(&PlayerControls::QAllowChangePOV);
			static REL::Relocation<func_t> func{ REL::RelocationID(1498649, 2234790) };  // VR: tested
			return func();
		}

		bool CanPerformAction(DEFAULT_OBJECT a_action)
		{
			using func_t = decltype(&PlayerControls::CanPerformAction);
			static REL::Relocation<func_t> func{ REL::VariantID(565925, 2234795, 0xFC06F0) };  // VR: checked
			return func(this, a_action);
		}

		bool DoAction(DEFAULT_OBJECT a_action, ActionInput::ACTIONPRIORITY a_priority)
		{
			using func_t = decltype(&PlayerControls::DoAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(818081, 2234796) };
			return func(this, a_action, a_priority);
		}

		void RegisterHandler(PlayerInputHandler* a_handler) { DoRegisterHandler(a_handler, false); }
		void RegisterHandler(HeldStateHandler* a_handler) { DoRegisterHandler(a_handler, true); }

		/**
		 * Has every handler that holds something (heldStateActive) let go of it at its next event. While the handlers are being given
		 * events, once that is over.
		 */
		void SetupHeldStatesForForceRelease()
		{
			using func_t = decltype(&PlayerControls::SetupHeldStatesForForceRelease);
			static REL::Relocation<func_t> func{ REL::RelocationID(44322, 2234797) };  // VR: tested
			return func(this);
		}

		/**
		 * Ends now what the handlers hold and have been set up to let go of: an attack, aiming, a grab. Each gets a ButtonEvent named
		 * ForceRelease. While the handlers are being given events, once that is over. Call SetupHeldStatesForForceRelease first.
		 */
		void ForceReleaseHeldStateHandlers()
		{
			using func_t = decltype(&PlayerControls::ForceReleaseHeldStateHandlers);
			static REL::Relocation<func_t> func{ REL::RelocationID(389891, 2234798) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether the handlers get events now: not in a menu mode, with blockPlayerInput set, while the player is dying, in a scene that takes
		 * the controls, nor, on flat, with the Pip-Boy up. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] bool ShouldProcessPlayerInput()
		{
			using func_t = decltype(&PlayerControls::ShouldProcessPlayerInput);
			static REL::Relocation<func_t> func{ REL::VariantID(463069, 0, 0xFC21D0) };  // VR: tested
			return func(this);
		}

		/**
		 * attackHandler's rightAttackHeldSeconds: how long the right attack button has been held; -1 without the
		 * handler.
		 */
		[[nodiscard]] float GetRightAttackHeldSeconds() const
		{
			using func_t = decltype(&PlayerControls::GetRightAttackHeldSeconds);
			static REL::Relocation<func_t> func{ REL::RelocationID(932637, 2234803) };  // VR: tested
			return func(this);
		}

		/**
		 * attackHandler's rightAttackLastHeldSeconds: how long the right attack button was held the last time; -1
		 * without the handler.
		 */
		[[nodiscard]] float GetRightAttackLastHeldSeconds() const
		{
			using func_t = decltype(&PlayerControls::GetRightAttackLastHeldSeconds);
			static REL::Relocation<func_t> func{ REL::RelocationID(666947, 2234804) };  // VR: tested
			return func(this);
		}

		// members
		PlayerControlsData            data;                    // 044, VR 050
		BSTArray<PlayerInputHandler*> handlers;                // 090, VR 150
		BSTArray<HeldStateHandler*>   heldStateHandlers;       // 0A8, VR 168
		std::uint32_t                 topGraphPoint[3];        // 0C0, VR 180
		float                         graphPoints[3][10][2];   // 0CC, VR 18C
		BSTArray<ActorHandle>         actionInterestedActors;  // 1C0, VR 280
		BSSpinLock                    actorArraySpinLock;      // 1D8, VR 298
		MovementHandler*              movementHandler;         // 1E0, VR 2A0
		LookHandler*                  lookHandler;             // 1E8, VR 2A8
		SprintHandler*                sprintHandler;           // 1F0, VR 2B0
		ReadyWeaponHandler*           readyWeaponHandler;      // 1F8, VR 2B8
		AutoMoveHandler*              autoMoveHandler;         // 200, VR 2C0
		ToggleRunHandler*             toggleRunHandler;        // 208, VR 2C8
		ActivateHandler*              activateHandler;         // 210, VR 2D0
		JumpHandler*                  jumpHandler;             // 218, VR 2D8
		AttackBlockHandler*           attackHandler;           // 220, VR 2E0
		RunHandler*                   runHandler;              // 228, VR 2E8
		SneakHandler*                 sneakHandler;            // 230, VR 2F0
		TogglePOVHandler*             togglePOVHandler;        // 238, VR 2F8
		MeleeThrowHandler*            meleeThrowHandler;       // 240, VR 300
		GrabRotationHandler*          grabRotationHandler;     // 248, VR 308
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		TeleportHandler*    teleportHandler;              // VR 310
		PipboyLightHandler* pipboyLightHandler;           // VR 318
		VrSwimHandler*      vrSwimHandler;                // VR 320
		bool                smoothTurning;                // VR 328 - LookHandler is turning the player by the stick
		bool                quickContainerOpen;           // VR 329 - the primary hand's, in a mode with a container
		bool                quickContainerOpenSecondary;  // VR 32A
#endif
		bool  notifyingHandlers;    // 250, VR 32B
		bool  blockPlayerInput;     // 251, VR 32C
		float cameraAutoRotationX;  // 254, VR 330
		float cameraAutoRotationY;  // 258, VR 334

	private:
		void DoRegisterHandler(PlayerInputHandler* a_handler, bool a_isHeldStateHandler)
		{
			using func_t = decltype(&PlayerControls::DoRegisterHandler);
			static REL::Relocation<func_t> func{ REL::VariantID(177801, 2234822, 0xFC3490) };
			return func(this, a_handler, a_isHeldStateHandler);
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(PlayerControls, data) == 0x50);
	static_assert(offsetof(PlayerControls, actorArraySpinLock) == 0x298);
	static_assert(offsetof(PlayerControls, attackHandler) == 0x2E0);
	static_assert(offsetof(PlayerControls, notifyingHandlers) == 0x32B);
	static_assert(sizeof(PlayerControls) == 0x340);
#else
	static_assert(sizeof(PlayerControls) == 0x260);
#endif

	/**
	 * A HeldStateHandler of the engine's.
	 */
	struct __declspec(novtable) GrabRotationHandler :
		public HeldStateHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GrabRotationHandler };
		static constexpr auto VTABLE{ VTABLE::GrabRotationHandler };

		// members
		std::uint8_t currentGrabRotationAxis;  // 28
	};
	static_assert(sizeof(GrabRotationHandler) == 0x30);

	/**
	 * A HeldStateHandler of the engine's.
	 */
	struct __declspec(novtable) RunHandler :
		public HeldStateHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RunHandler };
		static constexpr auto VTABLE{ VTABLE::RunHandler };

		// members
		bool buttonPressed;  // 28
	};
	static_assert(sizeof(RunHandler) == 0x30);

	/**
	 * A HeldStateHandler of the engine's. It adds no fields to HeldStateHandler.
	 */
	struct __declspec(novtable) SprintHandler :
		public HeldStateHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SprintHandler };
		static constexpr auto VTABLE{ VTABLE::SprintHandler };
	};
	static_assert(sizeof(SprintHandler) == 0x28);

	/**
	 * A HeldStateHandler of the engine's.
	 */
	struct __declspec(novtable) TogglePOVHandler :
		public HeldStateHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TogglePOVHandler };
		static constexpr auto VTABLE{ VTABLE::TogglePOVHandler };

		// members
		BSTSmartPointer<BSInputEnableLayer> inputLayer;       // 28
		bool                                pressRegistered;  // 30
		bool                                nearbyWorkshop;   // 31 - a workshop is near: holding the button opens it
	};
	static_assert(sizeof(TogglePOVHandler) == 0x38);

	/**
	 * A PlayerInputHandler of the engine's. It adds no fields to PlayerInputHandler.
	 */
	struct __declspec(novtable) MovementHandler :
		public PlayerInputHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MovementHandler };
		static constexpr auto VTABLE{ VTABLE::MovementHandler };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk20[0x8];  // VR 20
#else
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(MovementHandler) == 0x28);
#else
	static_assert(sizeof(MovementHandler) == 0x20);
#endif

	/**
	 * A PlayerInputHandler of the engine's. It adds no fields to PlayerInputHandler.
	 */
	struct __declspec(novtable) ToggleRunHandler :
		public PlayerInputHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ToggleRunHandler };
		static constexpr auto VTABLE{ VTABLE::ToggleRunHandler };
	};
	static_assert(sizeof(ToggleRunHandler) == 0x20);

	/**
	 * The animations each kind of input source starts. Its fields are not mapped.
	 */
	class SourceActionMap
	{
	public:
		/**
		 * Makes a reference perform one of the default actions. False when none of its idles can play.
		 */
		[[nodiscard]] static bool DoAction(TESObjectREFR* a_ref, DEFAULT_OBJECT a_action)
		{
			using func_t = decltype(&SourceActionMap::DoAction);
			static REL::Relocation<func_t> func{ REL::RelocationID(816575, 2226114) };  // VR: checked
			return func(a_ref, a_action);
		}
	};
}
