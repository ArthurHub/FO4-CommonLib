#pragma once

#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSInputEventReceiver.h"
#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTOptional.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTimer.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/HUDDirectionalHitIndicatorDataModel.h"
#include "RE/Bethesda/HUDModes.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/Bethesda/PipboyManager.h"
#include "RE/Bethesda/PlayerCharacter.h"
#include "RE/Bethesda/ViewCaster.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/Scaleform/Render/Render_Types2D.h"

namespace RE
{
	struct XPChangeData;

	class HUDActiveEffectsModel;
	class HUDAmmoCountModel;
	class HUDExplosivesDataModel;
	class HUDMessagesModel;
	class HUDNotificationsModel;
	class HUDPerkVaultBoyModel;
	class HUDRadiationModel;
	class HUDTargetHealthModel;
	class MenuOpenCloseEvent;
	class TESQuest;

	struct CalculateCompassMarkersFunctor;
	struct PickRefUpdateEvent;
	struct TESCommandModeEnterEvent;
	struct TESCommandModeExitEvent;
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	struct PrimaryPickRefUpdateEvent;
	struct SecondaryPickRefUpdateEvent;
#endif

	enum class MapMarkerSubCategories : std::int32_t;

	enum class HUDMeterType
	{
		kActionPoints = 0,
		kCrit = 1,
		kEnemyHealth = 2,
		kExperience = 3,
		kHealth = 4,
		kRadiation = 5
	};

	enum class MarkerIconTypes : std::int32_t
	{
		kInvalid = 0,
		kQuest = 1,
		kQuestDoor = 2,
		kPlayerSet = 3,
		kEnemy = 4,
		kLocations = 5,
		kEnemyTargeted = 6,
		kPowerArmor = 7,
		kDogmeat = 8,
		kTeammate = 9,
		kRecon = 10
	};

	enum class RelativeMarkerHeight : std::int32_t
	{
		kInvalid = 0,
		kBelowPlayer = 1,
		kLevelWithPlayer = 2,
		kAbovePlayer = 3
	};

	// A widget of the HUD, shown while its modes, its timer and the player's state let it be.
	class __declspec(novtable) HUDComponentBase :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDComponentBase };
		static constexpr auto VTABLE{ VTABLE::HUDComponentBase };

		enum class DisplayState : std::int32_t
		{
			kShown = 0,
			kHidden = 1,
			kFadingIn = 2,
			kFadingOut = 3
		};

		virtual ~HUDComponentBase();  // 00

		// add
		virtual bool ProcessHUDMessage(void);                             // 02 - { return false; } - PDB: HUDActionPointMeter::ProcessHUDMessage(HUDDataBase&)
		virtual void Unk_03(void);                                        // 03 - { return; }
		virtual void UpdateDisplayObject();                               // 04 - fades the widget, once a frame
		virtual void UpdateHUDMode(const BSTArray<HUDModeType>& a_mode);  // 05 - shows or hides it at once for the HUD's modes
		virtual void UpdateColor();                                       // 06 - { SetToHUDColor(displayWarningColor); }
		virtual bool CanBeVisible();                                      // 07
		virtual bool CanBeVisibleInHUDMode();                             // 08 - { return hudModes.canBeVisible; }

		/**
		 * Constructs the widget's base in place on the member a_relativePathToMember of a_parentObject, with the HUD
		 * modes of a_params, shown at once and not timed. Returns this; a derived widget's constructor runs it first.
		 */
		HUDComponentBase* Ctor(const Scaleform::GFx::Value& a_parentObject, const char* a_relativePathToMember, const HUDModeInitParams& a_params)
		{
			using func_t = decltype(&HUDComponentBase::Ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1306722, 2220240) };  // VR: checked
			return func(this, a_parentObject, a_relativePathToMember, a_params);
		}

		/**
		 * Shows the widget for a_milliseconds from now: sets a timed display and clears widgetDisplayEnabled.
		 */
		void EnableWidgetDisplayMS(std::uint32_t a_milliseconds)
		{
			using func_t = decltype(&HUDComponentBase::EnableWidgetDisplayMS);
			static REL::Relocation<func_t> func{ REL::RelocationID(308508, 2220246) };  // VR: tested
			return func(this, a_milliseconds);
		}

		// members
		std::uint64_t                            displayStartTime;         // B0 - in the UI clock's milliseconds, of a timed display
		std::uint64_t                            displayEndTime;           // B8
		bool                                     displayTimed;             // C0 - shown until displayEndTime only
		HUDModes                                 hudModes;                 // C8
		float                                    fadeRate;                 // E8 - alpha per second while fading in or out
		REX::EnumSet<DisplayState, std::int32_t> displayState;             // EC
		bool                                     flashElementsRegistered;  // F0
		bool                                     widgetDisplayEnabled;     // F1 - shown whatever the timer says
		bool                                     displayWarningColor;      // F2
	};
	static_assert(sizeof(HUDComponentBase) == 0xF8);

	class __declspec(novtable) alignas(0x08) HUDCompassMarkerBase :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDCompassMarkerBase };
		static constexpr auto VTABLE{ VTABLE::HUDCompassMarkerBase };

		virtual ~HUDCompassMarkerBase();  // 00

		// add
		virtual void Unk_02(void) = 0;  // 02
		virtual void Unk_03(void) = 0;  // 03
		virtual void Unk_04(void) = 0;  // 04
		virtual void Unk_05(void) = 0;  // 05

		// members
		bool showHudWarningColor;  // B0
	};
	static_assert(sizeof(HUDCompassMarkerBase) == 0xB8);

	// A marker of the compass, and the floating one of a quest target.
	struct HUDMarkerData
	{
	public:
		/**
		 * Computes where the marker is on the screen, inside a rectangle. False when it isn't shown. The engine's name
		 * has the misspelling.
		 */
		[[nodiscard]] bool CalculateFloatingMarkerPositionAndVisiblity(Scaleform::Render::Rect<float>& a_rect)
		{
			using func_t = decltype(&HUDMarkerData::CalculateFloatingMarkerPositionAndVisiblity);
			static REL::Relocation<func_t> func{ REL::RelocationID(960981, 2220506) };  // VR: checked
			return func(this, a_rect);
		}

		// members
		ObjectRefHandle        markerTarget;             // 00
		NiPoint3               markerLocation;           // 04
		NiPoint2               movieCoords;              // 10
		float                  heading;                  // 18
		float                  distanceToPlayerSq;       // 1C
		float                  markerDisplayDistance;    // 20
		MarkerIconTypes        markerIconType;           // 24
		RelativeMarkerHeight   relativeMarkerHeight;     // 28
		MapMarkerSubCategories mapMarkerSubCategories;   // 2C
		MARKER_TYPE            mapMarkerType;            // 30
		bool                   showFloatingQuestMarker;  // 34
		bool                   hostile;                  // 35
	};
	static_assert(sizeof(HUDMarkerData) == 0x38);

	/**
	 * What the quick loot panel shows: the container the player looks at, its rows and the row that is selected.
	 */
	class __declspec(novtable) HUDQuickContainerDataModel :
		public BSInputEventUser,                          // 000
		public BSTEventSink<MenuOpenCloseEvent>,          // 010
		public BSTEventSink<HUDModeEvent>,                // 018
		public BSTEventSink<OpenContainerMenuEventData>,  // 020
		public BSTEventSink<TESContainerChangedEvent>,    // 028
		public BSTEventSink<ClearQuickContainerEvent>,    // 030
		public BSTEventSink<MenuModeChangeEvent>          // 038
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDQuickContainerDataModel };
		static constexpr auto VTABLE{ VTABLE::HUDQuickContainerDataModel };

		// override
		virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& a_event, BSTEventSource<MenuOpenCloseEvent>* a_source) override;                  // 01
		virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent& a_event, BSTEventSource<HUDModeEvent>* a_source) override;                              // 01
		virtual BSEventNotifyControl ProcessEvent(const OpenContainerMenuEventData& a_event, BSTEventSource<OpenContainerMenuEventData>* a_source) override;  // 01
		virtual BSEventNotifyControl ProcessEvent(const TESContainerChangedEvent& a_event, BSTEventSource<TESContainerChangedEvent>* a_source) override;      // 01
		virtual BSEventNotifyControl ProcessEvent(const ClearQuickContainerEvent& a_event, BSTEventSource<ClearQuickContainerEvent>* a_source) override;      // 01
		virtual BSEventNotifyControl ProcessEvent(const MenuModeChangeEvent& a_event, BSTEventSource<MenuModeChangeEvent>* a_source) override;                // 01

		/**
		 * The panel's state, as the HUD's widget and the rollover get it; no value before the first. `container` is a part of it.
		 */
		[[nodiscard]] const BSTOptional<QuickContainerStateData>& GetState() const noexcept
		{
			return *reinterpret_cast<const BSTOptional<QuickContainerStateData>*>(unk40 + 0x8);
		}

		// Fills in the rows of the container the player looks at.
		void AddItemRows(QuickContainerStateData& a_state)
		{
			using func_t = decltype(&HUDQuickContainerDataModel::AddItemRows);
			static REL::Relocation<func_t> func{ REL::VariantID(793418, 2221647, 0xA948D0) };  // VR: tested
			return func(this, a_state);
		}

		/**
		 * Takes the selected row's item for the player, as the activate button does: theft and its alarm included. The name is
		 * FO4-CommonLib's.
		 */
		void TakeSelectedItem()
		{
			using func_t = decltype(&HUDQuickContainerDataModel::TakeSelectedItem);
			static REL::Relocation<func_t> func{ REL::VariantID(1401485, 2221653, 0xA951D0) };  // VR: checked
			return func(this);
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		/**
		 * Moves the selection up a row. a_hand is the controller that gets the haptic tick, 3 for none. The name is FO4-CommonLib's.
		 */
		void SelectPrevious(std::uint32_t a_hand)
		{
			using func_t = decltype(&HUDQuickContainerDataModel::SelectPrevious);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xA95A10) };  // VR: checked
			return func(this, a_hand);
		}
#elif !defined(FALLOUT_CROSS_VR)
		/**
		 * Moves the selection up a row. The name is FO4-CommonLib's.
		 */
		void SelectPrevious()
		{
			using func_t = decltype(&HUDQuickContainerDataModel::SelectPrevious);
			static REL::Relocation<func_t> func{ REL::VariantID(334609, 2221655, 0) };  // VR: broken (VR's takes the hand too)
			return func(this);
		}
#endif

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		/**
		 * Moves the selection down a row. a_hand is the controller that gets the haptic tick, 3 for none. The name is FO4-CommonLib's.
		 */
		void SelectNext(std::uint32_t a_hand)
		{
			using func_t = decltype(&HUDQuickContainerDataModel::SelectNext);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xA95AB0) };  // VR: checked
			return func(this, a_hand);
		}
#elif !defined(FALLOUT_CROSS_VR)
		/**
		 * Moves the selection down a row. The name is FO4-CommonLib's.
		 */
		void SelectNext()
		{
			using func_t = decltype(&HUDQuickContainerDataModel::SelectNext);
			static REL::Relocation<func_t> func{ REL::VariantID(241368, 2221656, 0) };  // VR: broken (VR's takes the hand too)
			return func(this);
		}
#endif

		/**
		 * ShouldOpenQuickContainer for a reference that has a container, or for the body an ash pile stands for. FO4VR
		 * only; the name is ours.
		 */
		[[nodiscard]] bool ShouldOpenForRef(const ObjectRefHandle& a_ref)
		{
			using func_t = decltype(&HUDQuickContainerDataModel::ShouldOpenForRef);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xA94EA0) };  // VR: checked
			return func(this, a_ref);
		}

		/**
		 * Works out what the panel shows this frame: the container the player looks at, its rows and its buttons, and
		 * gives a change to the movie.
		 */
		void UpdateHUDModel()
		{
			using func_t = decltype(&HUDQuickContainerDataModel::UpdateHUDModel);
			static REL::Relocation<func_t> func{ REL::VariantID(352670, 2221633, 0xA92290) };  // VR: checked
			return func(this);
		}

		// members
		alignas(8) std::byte unk40[0x90];  // 040 - a BSTValueEventSource<QuickContainerStateEvent>, which goes on past container: GetState()
		ObjectRefHandle container;         // 0D0 - whose items it shows
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte                                             unkD4[0x4C];          // 0D4
		BSTValueEventSource<RolloverSuppressedEvent>          rolloverSuppressed;   // VR 120
		BSTValueEventSource<BlockPipboyOpeningEvent>          blockPipboyOpening;   // VR 138
		BSTValueEventSink<PrimaryWandViewCasterUpdateEvent>   primaryWandUpdate;    // VR 150
		BSTValueEventSink<SecondaryWandViewCasterUpdateEvent> secondaryWandUpdate;  // VR 1B0
		BSTValueEventSink<ViewCasterUpdateEvent>              viewCasterUpdate;     // VR 210
		BSTValueEventSink<IsPipboyActiveEvent>                pipboyActive;         // VR 270
		InventoryUserUIInterface                              inventoryInterface;   // VR 288 - the container's items
		HUDModes                                              hudModes;             // VR 308
		BSTArray<BSFixedString>                               hidingMenus;          // VR 328 - the menus that hide the panel
		BSTOptional<float>                                    unk340;               // VR 340 - a value that is added up
		std::int32_t                                          firstRow;             // VR 348 - the topmost row on screen
		std::int32_t                                          selectedRow;          // VR 34C
		std::int32_t                                          numRows;              // VR 350
		std::int32_t                                          unk354;               // VR 354
		bool                                                  unk358[3];            // VR 358
		std::uint32_t                                         unk35C;               // VR 35C
		bool                                                  unk360[3];            // VR 360
		ObjectRefHandle                                       primaryPickRef;       // VR 364 - what the primary wand points at
		ObjectRefHandle                                       secondaryPickRef;     // VR 368 - what the secondary wand points at
#else
		std::byte                                    unkD4[0x3C];         // 0D4
		BSTValueEventSource<RolloverSuppressedEvent> rolloverSuppressed;  // 110
		BSTValueEventSource<BlockPipboyOpeningEvent> blockPipboyOpening;  // 128
		BSTValueEventSink<ViewCasterUpdateEvent>     viewCasterUpdate;    // 140
		BSTValueEventSink<IsPipboyActiveEvent>       pipboyActive;        // 198
		InventoryUserUIInterface                     inventoryInterface;  // 1B0 - the container's items
		HUDModes                                     hudModes;            // 230
		BSTArray<BSFixedString>                      hidingMenus;         // 250 - the menus that hide the panel
		BSTOptional<float>                           unk268;              // 268 - a value that is added up
		std::int32_t                                 firstRow;            // 270 - the topmost row on screen
		std::int32_t                                 selectedRow;         // 274
		std::int32_t                                 numRows;             // 278
		std::int32_t                                 unk27C;              // 27C
		bool                                         unk280[3];           // 280
#endif
	};
	static_assert(offsetof(HUDQuickContainerDataModel, container) == 0xD0);
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(HUDQuickContainerDataModel, rolloverSuppressed) == 0x120);
	static_assert(offsetof(HUDQuickContainerDataModel, inventoryInterface) == 0x288);
	static_assert(offsetof(HUDQuickContainerDataModel, primaryPickRef) == 0x364);
	static_assert(sizeof(HUDQuickContainerDataModel) == 0x370);
#else
	static_assert(offsetof(HUDQuickContainerDataModel, rolloverSuppressed) == 0x110);
	static_assert(offsetof(HUDQuickContainerDataModel, inventoryInterface) == 0x1B0);
	static_assert(offsetof(HUDQuickContainerDataModel, unk27C) == 0x27C);
	static_assert(sizeof(HUDQuickContainerDataModel) == 0x288);
#endif

	// The ammo count of the HUD. Its own data isn't mapped.
	class __declspec(novtable) HUDAmmoCounter :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDAmmoCounter };
		static constexpr auto VTABLE{ VTABLE::HUDAmmoCounter };

		/**
		 * Constructs the counter in place on 0x230 bytes: a HUDComponentBase on the member a_relativePathToMember of
		 * a_parentObject. The engine's: HUDMenu's root with "RightMeters_mc.AmmoCount_mc" on flat; on VR the root of
		 * WSPrimaryWandHUD with "tacticalHUD_mc.AmmoCount_mc" and of WSHMDHUDStatusSeated with
		 * "HMDWidget_status_mc.AmmoCount_mc". Returns this.
		 */
		HUDAmmoCounter* Ctor(const Scaleform::GFx::Value& a_parentObject, const char* a_relativePathToMember)
		{
			using func_t = decltype(&HUDAmmoCounter::Ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(1240168, 2220031, 0xA0DB70) };  // VR: tested
			return func(this, a_parentObject, a_relativePathToMember);
		}

		// members
		BSGFxDisplayObject         clipCountText;            // F8 - ClipCount_tf
		BSGFxDisplayObject         reserveCountText;         // 148 - ReserveCount_tf
		BSTOptional<std::uint32_t> currentClipCount;         // 198
		BSTOptional<std::uint32_t> currentReserveCount;      // 1A0
		std::uint8_t               currentCrosshairMode[8];  // 1A8 - a BSTOptional<CrosshairMode>
		std::uint8_t               currentWeaponState[8];    // 1B0 - a BSTOptional<WEAPON_STATE>
		std::uint8_t               nextAmmoCount[0x20];      // 1B8 - a BSTValueEventSink<PlayerAmmoCountEvent>
		std::uint8_t               playerReloaded[0x18];     // 1D8 - a BSTValueEventSink<PlayerWeaponReloadEvent>
		std::uint8_t               crosshairMode[0x20];      // 1F0 - a BSTValueEventSink<PlayerCrosshairModeEvent>
		std::uint8_t               weaponState[0x20];        // 210 - a BSTValueEventSink<PlayerSetWeaponStateEvent>
	};
	static_assert(sizeof(HUDAmmoCounter) == 0x230);

	// The quick loot panel's widget: the rows HUDQuickContainerDataModel fills in. Its own data isn't mapped.
	class __declspec(novtable) HUDQuickContainer :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDQuickContainer };
		static constexpr auto VTABLE{ VTABLE::HUDQuickContainer };

		/**
		* Rebuilds the quick loot hints' keys from the control mappings.
		*/
		void RefreshRolloverIconsFromMappings()
		{
			using func_t = decltype(&HUDQuickContainer::RefreshRolloverIconsFromMappings);
			static REL::Relocation<func_t> func{ REL::VariantID(1159721, 2221575, 0xA8C800) };  // VR: checked
			return func(this);
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte unkF8[0x760];  // VR F8
#else
		std::byte unkF8[0x700];  // F8
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDQuickContainer) == 0x858);
#else
	static_assert(sizeof(HUDQuickContainer) == 0x7F8);
#endif

	/**
	 * The reference the player looks at and can activate, for the health shown of it; no value when there is none, or while the
	 * rollover gives way to the quick container. VR: only the seated mode's rollover sends it; each wand has an event of its own.
	 */
	class PlayerActivatePickRefEvent :
		public BSTValueEvent<ObjectRefHandle>  // 00
	{
	private:
		using EventSource_t = BSTGlobalEvent::EventSource<PlayerActivatePickRefEvent>;

	public:
		[[nodiscard]] static EventSource_t* GetEventSource()
		{
			static REL::Relocation<EventSource_t**> singleton{ REL::RelocationID(960389, 2695529, 960389, 4802820) };  // VR: checked
			if (!*singleton) {
				*singleton = new EventSource_t(&BSTGlobalEvent::GetSingleton()->eventSourceSDMKiller);
			}
			return *singleton;
		}
	};
	static_assert(sizeof(PlayerActivatePickRefEvent) == 0x08);

	class HUDRolloverStateEvent :
		public BSTValueEvent<ShowRolloverParameters>  // 00
	{
	public:
	};
	static_assert(sizeof(HUDRolloverStateEvent) == 0x30);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	// VR only: the activation text of what the secondary hand points at.
	class SecondaryHUDRolloverStateEvent :
		public BSTValueEvent<PrimaryHUDRolloverStateData>  // 00
	{
	public:
	};
	static_assert(sizeof(SecondaryHUDRolloverStateEvent) == 0x30);
#endif

	/**
	 * The activation prompt: the name of what the player looks at and its buttons. On VR each wand has its own,
	 * HUDPrimaryWandRollover and HUDSecondaryWandRollover, which hold what to show; flat's holds it in rolloverState.
	 */
	class __declspec(novtable) HUDRollover :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDRollover };
		static constexpr auto VTABLE{ VTABLE::HUDRollover };

		// Shows the name and the buttons as the parameters say, at once; the HUD's own update may change them again.
		void ShowRollover(const ShowRolloverParameters& a_parameters)
		{
			using func_t = decltype(&HUDRollover::ShowRollover);
			static REL::Relocation<func_t> func{ REL::RelocationID(414044, 2221994) };  // VR: tested
			return func(this, a_parameters);
		}

		// Hides the name and both buttons, and the widget with them.
		void HideRollover()
		{
			using func_t = decltype(&HUDRollover::HideRollover);
			static REL::Relocation<func_t> func{ REL::RelocationID(1264318, 2221995) };  // VR: tested
			return func(this);
		}

		/**
		 * Shows the activate button with the text. On VR it shows the center button instead when the game uses it.
		 */
		void ShowActivateButton(const char* a_text)
		{
			using func_t = decltype(&HUDRollover::ShowActivateButton);
			static REL::Relocation<func_t> func{ REL::VariantID(1170991, 2221996, 0xAB7610) };  // VR: tested
			return func(this, a_text);
		}

		/**
		 * Shows the second button, the one a holotape's "play" prompt uses, with the text.
		 */
		void ShowPlayHolotapeButton(const char* a_text)
		{
			using func_t = decltype(&HUDRollover::ShowPlayHolotapeButton);
			static REL::Relocation<func_t> func{ REL::VariantID(1516712, 2221997, 0xAB7700) };  // VR: tested
			return func(this, a_text);
		}

		/**
		 * Shows rolloverName with the text, which may hold HTML.
		 */
		void SetRolloverName(const char* a_text)
		{
			using func_t = decltype(&HUDRollover::SetRolloverName);
			static REL::Relocation<func_t> func{ REL::VariantID(93253, 2222000, 0xAB7870) };  // VR: checked
			return func(this, a_text);
		}

		// members
		BSGFxShaderFXTarget rolloverName;         // 0F8 - RolloverName_tf
		ButtonHintBar       buttonHintBar;        // 1A8 - ButtonHintBar_mc
		BSGFxShaderFXTarget legendaryIcon;        // 280 - LegendaryIcon_mc
		BSGFxShaderFXTarget taggedForSearchIcon;  // 330 - TaggedForSearchIcon_mc
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::byte activateButton[0xB0];        // VR 3E0 - ActivateButton's flash data (no class of its own in RTTI)
		std::byte playHolotapeButton[0xB0];    // VR 490 - PlayHolotapeButton's
		std::byte unk540[0x18];                // VR 540
		std::byte activateCenterButton[0xB0];  // VR 558 - ActivateCenterButton's
#else
		std::byte                                activateButton[0x98];      // 3E0 - ActivateButton's flash data (no class of its own in RTTI)
		std::byte                                playHolotapeButton[0x98];  // 478 - PlayHolotapeButton's
		BSTValueEventSink<HUDRolloverStateEvent> rolloverState;             // 510 - what to show: UpdateDisplayObject takes it under dataLock
		std::byte                                unk558[0x18];              // 558 - a BSTValueEventSink<HUDRolloverIsCrime>
		std::byte                                unk570[0x18];              // 570 - a BSTValueEventSink<ControlsRemappedEvent>
		std::byte                                unk588[0x20];              // 588 - a BSTValueEventSink<MultiActivateUseRolloverEvent>
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(HUDRollover, activateButton) == 0x3E0);
	static_assert(sizeof(HUDRollover) == 0x608);
#else
	static_assert(offsetof(HUDRollover, rolloverState) == 0x510);
	static_assert(sizeof(HUDRollover) == 0x5A8);
#endif

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	// VR only: the primary wand's activation prompt.
	class __declspec(novtable) HUDPrimaryWandRollover :
		public HUDRollover  // 000
	{
	public:
		// members
		BSTValueEventSink<PrimaryHUDRolloverStateEvent> rolloverState;  // 608 - what to show: UpdateDisplayObject takes it under dataLock
		std::byte                                       unk650[0x18];   // 650 - a BSTValueEventSink<PrimaryHUDRolloverIsCrime>
	};
	static_assert(offsetof(HUDPrimaryWandRollover, rolloverState) == 0x608);
	static_assert(sizeof(HUDPrimaryWandRollover) == 0x668);

	// VR only: the secondary wand's activation prompt.
	class __declspec(novtable) HUDSecondaryWandRollover :
		public HUDRollover  // 000
	{
	public:
		// members
		BSTValueEventSink<SecondaryHUDRolloverStateEvent> rolloverState;  // 608 - what to show: UpdateDisplayObject takes it under dataLock
		std::byte                                         unk650[0x18];   // 650 - a BSTValueEventSink<SecondaryHUDRolloverIsCrime>
	};
	static_assert(sizeof(HUDSecondaryWandRollover) == 0x668);

	// VR only: the activation prompt of the seated mode.
	class __declspec(novtable) HUDSeatedRollover :
		public HUDRollover  // 000
	{
	public:
		// members
		BSTValueEventSink<HUDRolloverStateEvent> rolloverState;  // 608 - what to show: UpdateDisplayObject takes it under dataLock
		std::byte                                unk650[0x18];   // 650 - a BSTValueEventSink<HUDRolloverIsCrime>
	};
	static_assert(offsetof(HUDSeatedRollover, rolloverState) == 0x608);
	static_assert(sizeof(HUDSeatedRollover) == 0x668);
#endif

	/**
	 * The data behind the activation prompt: what the player looks at and what activating it does. A member of
	 * HUDDataModel: flat has one, VR one per wand and one for the seated mode, from HUDRolloverModelPrimary,
	 * HUDRolloverModelSecondary and HUDRolloverModelSeated. The value event sinks are what it goes by, the sources what it tells.
	 */
	class __declspec(novtable) HUDRolloverModel :
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		public BSInputEventUser  // 00
#else
		public BSTEventSink<TESCommandModeEnterEvent>,  // 00
		public BSTEventSink<TESCommandModeExitEvent>,   // 08
		public BSInputEventUser                         // 10
#endif
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDRolloverModel };
		static constexpr auto VTABLE{ VTABLE::HUDRolloverModel };

		/**
		 * Whether the rollover's event source holds a value. The engine's own lambda, for a hook. The name is ours.
		 */
		[[nodiscard]] static bool HasRolloverValue(const void* a_captures)
		{
			using func_t = decltype(&HUDRolloverModel::HasRolloverValue);
			static REL::Relocation<func_t> func{ REL::VariantID(428258, 0, 0xAC5C30) };  // VR: checked
			return func(a_captures);
		}

		/**
		 * Whether the panel's own condition and HasRolloverValue hold. The engine's own lambda, for a hook. The name
		 * is ours. FO4VR only, and there once more inlined, at 0xAD8930.
		 */
		[[nodiscard]] static bool IsRolloverWanted(const void* a_captures)
		{
			using func_t = decltype(&HUDRolloverModel::IsRolloverWanted);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xAC7E10) };  // VR: checked
			return func(a_captures);
		}

		/**
		 * Whether the rollover shows, from ten conditions that are each worked out once a frame: not with the Pip-Boy
		 * open, for one. The engine's own lambda, for a hook. The name is ours.
		 */
		[[nodiscard]] static bool ShouldShowRollover(const void* a_conditions)
		{
			using func_t = decltype(&HUDRolloverModel::ShouldShowRollover);
			static REL::Relocation<func_t> func{ REL::VariantID(827607, 2222147, 0xAC7F60) };  // VR: checked
			return func(a_conditions);
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// add
		virtual void Unk_0C();      // 0C
		virtual void Unk_0D() = 0;  // 0D
		virtual void Unk_0E() = 0;  // 0E
		virtual void Unk_0F() = 0;  // 0F
		virtual bool Unk_10() = 0;  // 10 - the primary wand's model answers true, the secondary's false
		virtual void Unk_11() = 0;  // 11
		virtual void Unk_12() = 0;  // 12
		virtual void Unk_13() = 0;  // 13
		virtual void Unk_14() = 0;  // 14
		virtual void Unk_15() = 0;  // 15
		virtual void Unk_16() = 0;  // 16
		virtual void Unk_17() = 0;  // 17
		virtual void Unk_18() = 0;  // 18
		virtual void Unk_19() = 0;  // 19
		virtual void Unk_1A() = 0;  // 1A
		virtual void Unk_1B() = 0;  // 1B
		virtual void Unk_1C() = 0;  // 1C
		virtual void Unk_1D() = 0;  // 1D
		virtual void Unk_1E() = 0;  // 1E
		virtual void Unk_1F() = 0;  // 1F
		virtual void Unk_20() = 0;  // 20
		virtual void Unk_21() = 0;  // 21
		virtual void Unk_22() = 0;  // 22
		virtual void Unk_23();      // 23

		// members
		BSTValueEventSink<PickRefStateChangedEvent>          pickRefStateChanged;           // VR 010
		BSTValueEventSink<QuickContainerStateEvent>          quickContainerState;           // VR 028
		BSTValueEventSink<HUDReinitializedEvent>             hudReinitialized;              // VR 110
		BSTValueEventSink<AutoLoadDoorRolloverEvent>         autoLoadDoorRollover;          // VR 128
		BSTValueEventSink<PlayerCommandTypeEvent>            playerCommandType;             // VR 158
		BSTValueEventSink<CompanionMenuEnabled>              companionMenuEnabled;          // VR 178
		BSTValueEventSink<InventoryUpdateEvent>              inventoryUpdate;               // VR 190
		BSTValueEventSink<QuickContainerStateRequiresUpdate> quickContainerRequiresUpdate;  // VR 1B0
		BSTValueEventSink<RolloverSuppressedEvent>           rolloverSuppressed;            // VR 1C8
		BSTValueEventSink<IsPipboyActiveEvent>               pipboyActive;                  // VR 1E0
		BSTValueEventSource<PlayerCrosshairModeEvent>        crosshairMode;                 // VR 1F8
		BSTOptional<BSFixedString>                           heldUserEvent;                 // VR 210 - of the button that is held down
#else
		// members
		HUDQuickContainerDataModel                           quickContainer;                // 020
		BSTValueEventSink<PickRefStateChangedEvent>          pickRefStateChanged;           // 2A8
		BSTValueEventSink<QuickContainerStateEvent>          quickContainerState;           // 2C0
		BSTValueEventSink<HUDReinitializedEvent>             hudReinitialized;              // 398
		BSTValueEventSink<ViewCasterUpdateEvent>             viewCasterUpdate;              // 3B0
		BSTValueEventSink<AutoLoadDoorRolloverEvent>         autoLoadDoorRollover;          // 408
		BSTValueEventSink<PlayerCommandTypeEvent>            playerCommandType;             // 438
		BSTValueEventSink<MultiActivateUseRolloverEvent>     multiActivateUseRollover;      // 458
		BSTValueEventSink<CompanionMenuEnabled>              companionMenuEnabled;          // 478
		BSTValueEventSink<InventoryUpdateEvent>              inventoryUpdate;               // 490
		BSTValueEventSink<QuickContainerStateRequiresUpdate> quickContainerRequiresUpdate;  // 4B0
		BSTValueEventSink<RolloverSuppressedEvent>           rolloverSuppressed;            // 4C8
		BSTValueEventSink<IsPipboyActiveEvent>               pipboyActive;                  // 4E0
		BSTValueEventSource<HUDCommmandModeEvent>            commandMode;                   // 4F8
		BSTValueEventSource<HUDRolloverStateEvent>           rolloverState;                 // 510
		BSTValueEventSource<PlayerCrosshairModeEvent>        crosshairMode;                 // 550
		BSTValueEventSource<HUDRolloverIsCrime>              rolloverIsCrime;               // 568
		BSTValueEventSource<PlayerActivatePickRefEvent>      activatePickRef;               // 580
		BSTOptional<BSFixedString>                           heldUserEvent;                 // 598 - of the button that is held down
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(HUDRolloverModel, hudReinitialized) == 0x110);
	static_assert(offsetof(HUDRolloverModel, inventoryUpdate) == 0x190);
	static_assert(offsetof(HUDRolloverModel, crosshairMode) == 0x1F8);
	static_assert(sizeof(HUDRolloverModel) == 0x220);

	// VR only: the primary wand's rollover data.
	class __declspec(novtable) HUDRolloverModelPrimary :
		public HUDRolloverModel,                        // 000
		public BSTEventSink<TESCommandModeEnterEvent>,  // 220
		public BSTEventSink<TESCommandModeExitEvent>    // 228
	{
	public:
		// members
		std::uint64_t                                           unk230;                    // 230
		BSTValueEventSink<PrimaryWandViewCasterUpdateEvent>     viewCasterUpdate;          // 238
		BSTValueEventSink<PrimaryMultiActivateUseRolloverEvent> multiActivateUseRollover;  // 298
		BSTValueEventSource<PrimaryHUDRolloverStateEvent>       rolloverState;             // 2B8
		BSTValueEventSource<PrimaryHUDRolloverIsCrime>          rolloverIsCrime;           // 2F8
		BSTValueEventSource<PrimaryPlayerActivatePickRefEvent>  activatePickRef;           // 310 - the handle the wand points at
		BSTValueEventSource<HUDCommmandModeEvent>               commandMode;               // 328
	};
	static_assert(offsetof(HUDRolloverModelPrimary, viewCasterUpdate) == 0x238);
	static_assert(offsetof(HUDRolloverModelPrimary, activatePickRef) == 0x310);
	static_assert(sizeof(HUDRolloverModelPrimary) == 0x340);

	// VR only: the secondary wand's rollover data.
	class __declspec(novtable) HUDRolloverModelSecondary :
		public HUDRolloverModel  // 000
	{
	public:
		// members
		BSTValueEventSink<SecondaryWandViewCasterUpdateEvent>     viewCasterUpdate;          // 220
		BSTValueEventSink<SecondaryMultiActivateUseRolloverEvent> multiActivateUseRollover;  // 280
		BSTValueEventSource<SecondaryHUDRolloverStateEvent>       rolloverState;             // 2A0
		BSTValueEventSource<SecondaryHUDRolloverIsCrime>          rolloverIsCrime;           // 2E0
		BSTValueEventSource<SecondaryPlayerActivatePickRefEvent>  activatePickRef;           // 2F8 - the handle the wand points at
		std::uint64_t                                             unk310;                    // 310 - the constructor leaves it alone
	};
	static_assert(offsetof(HUDRolloverModelSecondary, activatePickRef) == 0x2F8);
	static_assert(sizeof(HUDRolloverModelSecondary) == 0x318);

	// VR only: the rollover data of the seated mode.
	class __declspec(novtable) HUDRolloverModelSeated :
		public HUDRolloverModel,                        // 000
		public BSTEventSink<TESCommandModeEnterEvent>,  // 220
		public BSTEventSink<TESCommandModeExitEvent>    // 228
	{
	public:
		// members
		std::uint64_t                                    unk230;                    // 230
		BSTValueEventSink<ViewCasterUpdateEvent>         viewCasterUpdate;          // 238
		BSTValueEventSink<MultiActivateUseRolloverEvent> multiActivateUseRollover;  // 298
		BSTValueEventSource<HUDRolloverStateEvent>       rolloverState;             // 2B8
		BSTValueEventSource<HUDRolloverIsCrime>          rolloverIsCrime;           // 2F8
		BSTValueEventSource<PlayerActivatePickRefEvent>  activatePickRef;           // 310
		BSTValueEventSource<HUDCommmandModeEvent>        commandMode;               // 328
	};
	static_assert(offsetof(HUDRolloverModelSeated, activatePickRef) == 0x310);
	static_assert(sizeof(HUDRolloverModelSeated) == 0x340);
#else
	static_assert(offsetof(HUDRolloverModel, pickRefStateChanged) == 0x2A8);
	static_assert(offsetof(HUDRolloverModel, playerCommandType) == 0x438);
	static_assert(offsetof(HUDRolloverModel, commandMode) == 0x4F8);
	static_assert(offsetof(HUDRolloverModel, heldUserEvent) == 0x598);
	static_assert(sizeof(HUDRolloverModel) == 0x5A8);
#endif

	/**
	 * The models behind the HUD's widgets, one object made at startup. Each has a getter here.
	 */
	class __declspec(novtable) HUDDataModel :
		public BSInputEventReceiver,          // 00
		public BSTSingletonSDM<HUDDataModel>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDDataModel };
		static constexpr auto VTABLE{ VTABLE::HUDDataModel };

		virtual ~HUDDataModel();  // 01

		[[nodiscard]] static HUDDataModel* GetSingleton()
		{
			static REL::Relocation<HUDDataModel**> singleton{ REL::RelocationID(910584, 2694613, 910584, 4801904) };  // VR: checked
			return *singleton;
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		[[nodiscard]] HUDRolloverModelPrimary* GetPrimaryRolloverModel() noexcept
		{
			return reinterpret_cast<HUDRolloverModelPrimary*>(reinterpret_cast<std::uintptr_t>(this) + 0x18);
		}

		[[nodiscard]] HUDRolloverModelSecondary* GetSecondaryRolloverModel() noexcept
		{
			return reinterpret_cast<HUDRolloverModelSecondary*>(reinterpret_cast<std::uintptr_t>(this) + 0x358);
		}

		[[nodiscard]] HUDRolloverModelSeated* GetSeatedRolloverModel() noexcept
		{
			return reinterpret_cast<HUDRolloverModelSeated*>(reinterpret_cast<std::uintptr_t>(this) + 0x670);
		}
#else
		[[nodiscard]] HUDRolloverModel* GetRolloverModel() noexcept
		{
			return reinterpret_cast<HUDRolloverModel*>(reinterpret_cast<std::uintptr_t>(this) + 0x18);
		}
#endif

		/**
		 * The quick loot panel's. On flat it lies in the rollover model.
		 */
		[[nodiscard]] HUDQuickContainerDataModel* GetQuickContainerModel() noexcept { return GetModel<HUDQuickContainerDataModel, 0x38, 0x9B0>(); }

		/**
		 * The enemy whose health the HUD shows.
		 */
		[[nodiscard]] HUDTargetHealthModel* GetTargetHealthModel() noexcept { return GetModel<HUDTargetHealthModel, 0x5C0, 0xD20>(); }

		/**
		 * The radiation the player takes and has.
		 */
		[[nodiscard]] HUDRadiationModel* GetRadiationModel() noexcept { return GetModel<HUDRadiationModel, 0x698, 0xE00>(); }

		/**
		 * The explosives near the player.
		 */
		[[nodiscard]] HUDExplosivesDataModel* GetExplosivesModel() noexcept { return GetModel<HUDExplosivesDataModel, 0x910, 0x1078>(); }

		/**
		 * Where the hits on the player came from.
		 */
		[[nodiscard]] HUDDirectionalHitIndicatorDataModel* GetDirectionalHitModel() noexcept { return GetModel<HUDDirectionalHitIndicatorDataModel, 0x968, 0x10D0>(); }

		/**
		 * The ammunition and explosives counts.
		 */
		[[nodiscard]] HUDAmmoCountModel* GetAmmoCountModel() noexcept { return GetModel<HUDAmmoCountModel, 0x9E0, 0x1148>(); }

		/**
		 * The messages in the corner of the screen and those that wait.
		 */
		[[nodiscard]] HUDMessagesModel* GetMessagesModel() noexcept { return GetModel<HUDMessagesModel, 0xA08, 0x1170>(); }

		/**
		 * The animated Vault Boys of the perks that wait or play.
		 */
		[[nodiscard]] HUDPerkVaultBoyModel* GetPerkVaultBoyModel() noexcept { return GetModel<HUDPerkVaultBoyModel, 0xB68, 0x12D0>(); }

		/**
		 * The notifications of quests, places and experience, and those that wait.
		 */
		[[nodiscard]] HUDNotificationsModel* GetNotificationsModel() noexcept { return GetModel<HUDNotificationsModel, 0xC40, 0x13A8>(); }

		/**
		 * The icons of the effects on the player.
		 */
		[[nodiscard]] HUDActiveEffectsModel* GetActiveEffectsModel() noexcept { return GetModel<HUDActiveEffectsModel, 0xEC0, 0x1628>(); }

		/**
		 * What sends the state of the Pip-Boy's condition boy.
		 */
		[[nodiscard]] BSTValueEventSource<ConditionBoyEvent>* GetConditionBoySource() noexcept { return GetModel<BSTValueEventSource<ConditionBoyEvent>, 0x1320, 0x1A88>(); }

		/**
		 * The compass's markers, made anew each frame. Hold GetCompassMarkersLock() to read them.
		 */
		[[nodiscard]] CalculateCompassMarkersFunctor* GetCompassMarkers() noexcept { return GetModel<CalculateCompassMarkersFunctor, 0x1340, 0x1AA8>(); }

		[[nodiscard]] BSSpinLock& GetCompassMarkersLock() noexcept { return *GetModel<BSSpinLock, 0x1398, 0x1B00>(); }

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		alignas(8) std::byte unk18[0x1AF0];  // VR 18
#else
		alignas(8) std::byte unk18[0x1388];  // 18
#endif

	private:
		/**
		 * The model FLAT bytes into this object, VR bytes on VR.
		 */
		template <class T, std::ptrdiff_t FLAT, std::ptrdiff_t VR>
		[[nodiscard]] T* GetModel() noexcept
		{
			return reinterpret_cast<T*>(reinterpret_cast<std::uintptr_t>(this) + (REL::Module::IsVR() ? VR : FLAT));
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDDataModel) == 0x1B08);
#else
	static_assert(sizeof(HUDDataModel) == 0x13A0);
#endif

	/**
	 * Picks the activation choices of what the player looks at (the buttons a companion, a workbench or a terminal
	 * offers) and sends them to the rollover. Flat has one; VR one per wand and one for the seated mode
	 * (PrimaryMultiActivateManager, SecondaryMultiActivateManager, SeatedMultiActivateManager). Its data isn't mapped.
	 */
	class __declspec(novtable) MultiActivateManager :
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		public BSTEventSink<MenuOpenCloseEvent>  // 00
#else
		public BSTEventSink<MenuOpenCloseEvent>,      // 00
		public BSTEventSink<PickRefUpdateEvent>,      // 08
		public BSTSingletonSDM<MultiActivateManager>  // 10
#endif
	{
	public:
		static constexpr auto RTTI{ RTTI::MultiActivateManager };
		static constexpr auto VTABLE{ VTABLE::MultiActivateManager };

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// add
		virtual void Unk_02();      // 02
		virtual void Unk_03() = 0;  // 03
		virtual void Unk_04() = 0;  // 04
		virtual void Unk_05();      // 05

		// members
		std::byte unk08[0xC0];  // 08
#else
		// VR has one per wand instead, and no such pointer.
		[[nodiscard]] static MultiActivateManager* GetSingleton()
		{
			static REL::Relocation<MultiActivateManager**> singleton{ REL::RelocationID(186439, 2696083, 0, 4803374) };  // VR: broken (VR has none: Primary-, Secondary- and SeatedMultiActivateManager::GetSingleton)
			return *singleton;
		}

		// members
		std::uint32_t unk14;        // 14 - the code reads 4 bytes here
		std::byte     unk18[0xB0];  // 18
		std::byte     unkC8[0x18];  // C8 - a BSTValueEventSource<MultiActivateUseRolloverEvent>
		std::byte     unkE0[0x8];   // E0
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(MultiActivateManager) == 0xC8);

	// VR only: the primary wand's multi-activate choices.
	class __declspec(novtable) PrimaryMultiActivateManager :
		public MultiActivateManager,                         // 00
		public BSTEventSink<PrimaryPickRefUpdateEvent>,      // C8
		public BSTSingletonSDM<PrimaryMultiActivateManager>  // D0
	{
	public:
		[[nodiscard]] static PrimaryMultiActivateManager* GetSingleton()
		{
			static REL::Relocation<PrimaryMultiActivateManager**> singleton{ REL::VariantOffset(0, 0, 0x5AC72C0) };  // VR: tested
			return *singleton;
		}

		// members
		alignas(8) std::byte unkD8[0x18];  // D8 - a BSTValueEventSource<PrimaryMultiActivateUseRolloverEvent>
	};
	static_assert(sizeof(PrimaryMultiActivateManager) == 0xF0);

	// VR only: the secondary wand's multi-activate choices.
	class __declspec(novtable) SecondaryMultiActivateManager :
		public MultiActivateManager,                           // 00
		public BSTEventSink<SecondaryPickRefUpdateEvent>,      // C8
		public BSTSingletonSDM<SecondaryMultiActivateManager>  // D0
	{
	public:
		[[nodiscard]] static SecondaryMultiActivateManager* GetSingleton()
		{
			static REL::Relocation<SecondaryMultiActivateManager**> singleton{ REL::VariantOffset(0, 0, 0x5AC7F18) };  // VR: tested
			return *singleton;
		}

		// members
		alignas(8) std::byte unkD8[0x18];  // D8 - a BSTValueEventSource<SecondaryMultiActivateUseRolloverEvent>
	};
	static_assert(sizeof(SecondaryMultiActivateManager) == 0xF0);

	// VR only: the multi-activate choices of the seated mode.
	class __declspec(novtable) SeatedMultiActivateManager :
		public MultiActivateManager,                        // 00
		public BSTEventSink<PickRefUpdateEvent>,            // C8
		public BSTSingletonSDM<SeatedMultiActivateManager>  // D0
	{
	public:
		[[nodiscard]] static SeatedMultiActivateManager* GetSingleton()
		{
			static REL::Relocation<SeatedMultiActivateManager**> singleton{ REL::VariantOffset(0, 0, 0x5AC72C8) };  // VR: tested
			return *singleton;
		}

		// members
		alignas(8) std::byte unkD8[0x18];  // D8
	};
	static_assert(sizeof(SeatedMultiActivateManager) == 0xF0);
#else
	static_assert(sizeof(MultiActivateManager) == 0xE8);
#endif

	namespace nsHUDTypes
	{
		struct ObjectiveData
		{
		public:
			// members
			BSFixedStringCS objectiveName;   // 00
			bool            completed;       // 08
			bool            orWithPrevious;  // 09
		};
		static_assert(sizeof(ObjectiveData) == 0x10);

		// A quest, objective, location or experience message as the HUD shows it.
		struct NotificationInfo
		{
		public:
			// Takes the texts, the sound and the time on the screen from the event.
			explicit NotificationInfo(const HUDNotificationEvent& a_event)
			{
				ctor(a_event);
			}

			// members
			BSFixedStringCS           title;        // 00
			BSFixedStringCS           prefix;       // 08
			BSFixedStringCS           soundName;    // 10
			BSTArray<ObjectiveData>   objectives;   // 18
			BSFixedString             messageType;  // 30 - see nsHUDNotifications
			TESQuest*                 quest;        // 38
			CountdownTimer            waitTime;     // 40
			BSTOptional<XPChangeData> xpChange;     // 58

		private:
			NotificationInfo* ctor(const HUDNotificationEvent& a_event)
			{
				using func_t = decltype(&NotificationInfo::ctor);
				static REL::Relocation<func_t> func{ REL::RelocationID(283986, 2223292) };  // VR: tested
				return func(this, a_event);
			}
		};
		static_assert(sizeof(NotificationInfo) == 0x70);
	}

	/**
	 * A HUDComponentBase of the engine's. It adds no fields to HUDComponentBase.
	 */
	class __declspec(novtable) FlashStealth :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlashStealth };
		static constexpr auto VTABLE{ VTABLE::FlashStealth };
	};
	static_assert(sizeof(FlashStealth) == 0xF8);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) FlashVaultBoyCondition :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlashVaultBoyCondition };
		static constexpr auto VTABLE{ VTABLE::FlashVaultBoyCondition };

		// members
		BSGFxDisplayObject conditionBoyClip;    // F8 - ConditionBoy_mc
		std::uint8_t       conditionBoy[0x20];  // 148 - a BSTValueEventSink<ConditionBoyEvent>
	};
	static_assert(sizeof(FlashVaultBoyCondition) == 0x168);

	/**
	 * A HUDComponentBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDActiveEffectsDisplay :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDActiveEffectsDisplay };
		static constexpr auto VTABLE{ VTABLE::HUDActiveEffectsDisplay };

		// members
		std::uint8_t unkF8[0x120];  // F8
	};
	static_assert(sizeof(HUDActiveEffectsDisplay) == 0x218);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: the HUD's critical-hit meter (its two clips) and the perk Vault Boy it plays.
	 */
	class __declspec(novtable) HUDApplyCritical :
		public HUDComponentBase  // 000
	{
	public:
		// members
		BSGFxShaderFXTarget                               applyCriticalInstance;  // 0F8 - ApplyCriticalInstance
		BSGFxShaderFXTarget                               fourLeafInstance;       // 1A8 - FourLeafInstance
		BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent> perkVaultBoy;           // 258 - UpdateDisplayObject reads it
	};
	static_assert(offsetof(HUDApplyCritical, perkVaultBoy) == 0x258);
	static_assert(sizeof(HUDApplyCritical) == 0x290);
#endif

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDCompassBase :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDCompassBase };
		static constexpr auto VTABLE{ VTABLE::HUDCompassBase };

		// members
		BSGFxShaderFXTarget compassBar;              // F8 - CompassBar_mc
		BSGFxShaderFXTarget compassBackground;       // 1A8 - CompassBGHolder_mc
		BSGFxShaderFXTarget questMask;               // 258 - QuestMask_mc
		BSGFxShaderFXTarget questMarkerHolder;       // 308 - QuestMarkerHolder_mc
		std::uint8_t        questMarkers[0x18];      // 3B8 - a BSTArray of owned HUDCompassMarkers
		BSGFxShaderFXTarget otherMask;               // 3D0 - OtherMask_mc
		BSGFxShaderFXTarget otherMarkerHolder;       // 480 - OtherMarkerHolder_mc
		std::uint8_t        otherMarkers[0x18];      // 530 - a BSTArray of owned HUDCompassMarkers
		std::uint8_t        directionMarkers[0x18];  // 548 - a BSTArray of owned HUDCompassDirectionMarkers
		float               compassRadius;           // 560 - half of the bar's width
		float               compassDirection;        // 564
	};
	static_assert(sizeof(HUDCompassBase) == 0x568);

	/**
	 * A HUDCompassBase of the engine's.
	 */
	class __declspec(novtable) HUDCompass :
		public HUDCompassBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDCompass };
		static constexpr auto VTABLE{ VTABLE::HUDCompass };

		// members
		std::uint8_t showingLongSubtitle[0x18];    // 568 - a BSTValueEventSink<ShowingLongSubtitleEvent>
		bool         testWhetherSitWaitIsVisible;  // 580
	};
	static_assert(sizeof(HUDCompass) == 0x588);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDCrosshair :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDCrosshair };
		static constexpr auto VTABLE{ VTABLE::HUDCrosshair };

		class FXCrosshairBase;

		/**
		 * Gives the crosshair the opacity of the setting fCrosshairAlphaPercent:Interface, when it isn't alphaPercent already.
		 */
		void UpdateAlpha()
		{
			using func_t = decltype(&HUDCrosshair::UpdateAlpha);
			static REL::Relocation<func_t> func{ REL::VariantID(807159, 2220265, 0xA27740) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t    crosshairBase[0x4D0];   // F8 - an FXCrosshairBase: CrosshairBase_mc, its ticks and dot
		std::uint8_t    crosshairMode[0x20];    // 5C8 - a BSTValueEventSink<PlayerCrosshairModeEvent>
		std::uint8_t    rolloverIsCrime[0x18];  // 5E8 - a BSTValueEventSink<HUDRolloverIsCrime>
		BSFixedStringCS currentReticleState;    // 600 - the clip's frame label
		NiPoint2        topLeft;                // 608
		NiPoint2        bottomRight;            // 610
		float           screenWidth;            // 618
		float           minRadius;              // 61C - of the spread the ticks show
		float           maxRadius;              // 620
		float           oldRadius;              // 624
		float           alphaPercent;           // 628 - the opacity it has now
		std::uint8_t    unk62C[0x4];            // 62C
	};
	static_assert(sizeof(HUDCrosshair) == 0x630);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDExperienceMeter :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDExperienceMeter };
		static constexpr auto VTABLE{ VTABLE::HUDExperienceMeter };

		// members
		BSGFxShaderFXTarget xpLabel;                      // F8
		BSGFxShaderFXTarget xpBar;                        // 1A8
		BSGFxShaderFXTarget levelUpText;                  // 258
		BSGFxShaderFXTarget numberText;                   // 308
		std::uint8_t        experienceDisplayData[0x28];  // 3B8 - a BSTValueEventSink<ExperienceMeterDisplayEvent>
		bool                showingSyncedXP;              // 3E0
	};
	static_assert(sizeof(HUDExperienceMeter) == 0x3E8);

	struct HUDExplosiveAmmoCounterData;

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDExplosiveAmmoCounter :
		public HUDComponentBase,                          // 00
		public BSTEventSink<HUDExplosiveAmmoCounterData>  // F8
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDExplosiveAmmoCounter };
		static constexpr auto VTABLE{ VTABLE::HUDExplosiveAmmoCounter };

		// members
		std::uint32_t      explosiveCount;      // 100 - -1 before the first count
		std::uint32_t      explosiveType;       // 104
		bool               showCount;           // 108
		BSGFxDisplayObject availableCountText;  // 110 - AvailableCount_tf
		BSGFxDisplayObject typeIcon;            // 160 - TypeIcon_mc
	};
	static_assert(sizeof(HUDExplosiveAmmoCounter) == 0x1B0);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDFatigueWarning :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDFatigueWarning };
		static constexpr auto VTABLE{ VTABLE::HUDFatigueWarning };

		// members
		BSGFxShaderFXTarget fatigueWarningText;         // F8 - FatigueWarning_tf
		BSGFxShaderFXTarget fatigueHead;                // 1A8 - FatigueHead_mc
		std::uint8_t        showFatigueWarning[0x18];   // 258 - a BSTValueEventSink<DisplayFatigueWarningEvent>
		std::uint8_t        showingWideSubtitle[0x18];  // 270 - a BSTValueEventSink<ShowingWideSubtitleEvent>
	};
	static_assert(sizeof(HUDFatigueWarning) == 0x288);

	struct ClearHUDMessagesEvent;

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDMessages :
		public HUDComponentBase,                    // 00
		public BSTEventSink<ClearHUDMessagesEvent>  // F8
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDMessages };
		static constexpr auto VTABLE{ VTABLE::HUDMessages };

		// members
		BSGFxObject  messages;                           // 100
		std::uint8_t hasHUDMessages[0x18];               // 138 - a BSTValueEventSource<HasHUDMessagesEvent>
		std::uint8_t canShowNextMessage[0x18];           // 150 - a BSTValueEventSource<CanDisplayNextHUDMessage>
		std::uint8_t questVaultBoySwfName[0x28];         // 168 - a BSTValueEventSink<HUDQuestVaultBoySwfName>
		std::uint8_t nextMessageData[0x38];              // 190 - a BSTValueEventSink<HUDMessageDisplayDataEvent>
		std::uint8_t showingFeaturedItemVaultBoy[0x18];  // 1C8 - a BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>
	};
	static_assert(sizeof(HUDMessages) == 0x1E0);

	/**
	 * A HUDComponentBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDObjectiveUpdates :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDObjectiveUpdates };
		static constexpr auto VTABLE{ VTABLE::HUDObjectiveUpdates };

		// members
		std::uint8_t unkF8[0x178];  // F8
	};
	static_assert(sizeof(HUDObjectiveUpdates) == 0x270);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDPowerArmorLowBatterWarningText :
		public HUDComponentBase,                  // 00
		public BSTEventSink<PowerArmorLightData>  // F8
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDPowerArmorLowBatterWarningText };
		static constexpr auto VTABLE{ VTABLE::HUDPowerArmorLowBatterWarningText };

		// members
		BSGFxDisplayObject warningText;  // 100 - WarningText_mc
		bool               shown;        // 150
	};
	static_assert(sizeof(HUDPowerArmorLowBatterWarningText) == 0x158);

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: the power armor's HUD panels (health, rads, fusion cores, AP, the doll, the spotlight), shown with its
	 * own copies of the ammo, rads and Pip-Boy light values.
	 */
	class __declspec(novtable) HUDPowerArmorOverlay :
		public HUDComponentBase  // 000
	{
	public:
		// members
		BSGFxShaderFXTarget                            healthPanel;           // 0F8 - panel_HEALTH_mc
		BSGFxShaderFXTarget                            radsPanel;             // 1A8 - panel_RADS_mc
		BSGFxShaderFXTarget                            coresPanel;            // 258 - panel_CORES_mc
		BSGFxShaderFXTarget                            apPanel;               // 308 - panel_AP_mc
		BSGFxShaderFXTarget                            dollPanel;             // 3B8 - panel_DOLL_mc
		BSGFxShaderFXTarget                            spotPanel;             // 468 - panel_SPOT_mc
		BSGFxShaderFXTarget                            compassBackground;     // 518 - compassBackground_mc
		char                                           countText[8];          // 5C8 - _itoa's buffer for the counts' text
		BSGFxDisplayObject                             ammoCount;             // 5D0 - panel_AP_mc.ammoCount_tf
		BSGFxDisplayObject                             clipCount;             // 620 - panel_AP_mc.clipCount_tf
		BSGFxDisplayObject                             coreCount;             // 670 - panel_CORES_mc.coreCount_tf
		BSGFxDisplayObject                             spotText;              // 6C0 - panel_SPOT_mc.spot_tf
		float                                          unk710;                // 710 - 0.25 from the constructor
		BSTValueEventSink<PlayerAmmoCountEvent>        ammoCounts;            // 718
		BSTValueEventSink<CurrentRadsDisplayMagnitude> radsDisplayMagnitude;  // 738
		BSTValueEventSink<CurrentRadiationSourceCount> radiationSourceCount;  // 758
		BSTValueEventSink<PipboyLightEvent>            pipboyLight;           // 778
	};
	static_assert(offsetof(HUDPowerArmorOverlay, unk710) == 0x710);
	static_assert(offsetof(HUDPowerArmorOverlay, pipboyLight) == 0x778);
	static_assert(sizeof(HUDPowerArmorOverlay) == 0x790);
#endif

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDQuestUpdates :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDQuestUpdates };
		static constexpr auto VTABLE{ VTABLE::HUDQuestUpdates };

		// members
		std::uint8_t        notification[0x30];  // F8 - a BSTValueEventSink<HUDNotificationDisplayEvent>
		BSGFxShaderFXTarget titleText;           // 128
		BSGFxShaderFXTarget descriptionText;     // 1D8
	};
	static_assert(sizeof(HUDQuestUpdates) == 0x288);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDQuestVaultBoy :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDQuestVaultBoy };
		static constexpr auto VTABLE{ VTABLE::HUDQuestVaultBoy };

		// members
		std::uint8_t questVaultBoySwfName[0x28];  // F8 - a BSTValueEventSink<HUDQuestVaultBoySwfName>
		std::uint8_t unk120[8];                   // 120
	};
	static_assert(sizeof(HUDQuestVaultBoy) == 0x128);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDRadiationMeter :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDRadiationMeter };
		static constexpr auto VTABLE{ VTABLE::HUDRadiationMeter };

		// members
		BSGFxShaderFXTarget radsNumberText;  // F8 - RadsNumber_tf
		BSGFxShaderFXTarget radsText;        // 1A8 - RADS_tf
		BSGFxShaderFXTarget radsIcon;        // 258 - RadsIcon_mc
		std::uint8_t        unk308[0x34];    // 308 - the number as text
		BSSpinLock          radsLock;        // 33C
		std::uint8_t        unk344[0x1C];    // 344
	};
	static_assert(sizeof(HUDRadiationMeter) == 0x360);

	/**
	 * A FlashStealth of the engine's.
	 */
	class __declspec(novtable) HUDStealthMeter :
		public FlashStealth  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDStealthMeter };
		static constexpr auto VTABLE{ VTABLE::HUDStealthMeter };

		// members
		std::uint32_t lastTextCRC;  // F8 - of the text the last message had
	};
	static_assert(sizeof(HUDStealthMeter) == 0x100);

	/**
	 * A HUDComponentBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDSubtitleText :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDSubtitleText };
		static constexpr auto VTABLE{ VTABLE::HUDSubtitleText };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unkF8[0x1E0];  // VR F8
#else
		std::uint8_t unkF8[0x1D8];  // F8
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDSubtitleText) == 0x2D8);
#else
	static_assert(sizeof(HUDSubtitleText) == 0x2D0);
#endif

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDTutorialText :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDTutorialText };
		static constexpr auto VTABLE{ VTABLE::HUDTutorialText };

		// members
		std::uint8_t tutorialText[0x28];  // F8 - a BSTValueEventSink<HUDTutorialTextEvent>
	};
	static_assert(sizeof(HUDTutorialText) == 0x120);

	/**
	 * A HUDCompassBase of the engine's. It adds no fields to HUDCompassBase.
	 */
	class __declspec(novtable) PowerArmorHUDCompass :
		public HUDCompassBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PowerArmorHUDCompass };
		static constexpr auto VTABLE{ VTABLE::PowerArmorHUDCompass };
	};
	static_assert(sizeof(PowerArmorHUDCompass) == 0x568);

	/**
	 * A HUDCompassMarkerBase of the engine's.
	 */
	class __declspec(novtable) HUDCompassDirectionMarker :
		public HUDCompassMarkerBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDCompassDirectionMarker };
		static constexpr auto VTABLE{ VTABLE::HUDCompassDirectionMarker };

		// members
		std::uint8_t unkB8[0x50];  // B8
		float        heading;      // 108
	};
	static_assert(sizeof(HUDCompassDirectionMarker) == 0x110);

	/**
	 * A HUDCompassMarkerBase of the engine's.
	 */
	class __declspec(novtable) HUDCompassMarker :
		public HUDCompassMarkerBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDCompassMarker };
		static constexpr auto VTABLE{ VTABLE::HUDCompassMarker };

		/**
		 * Shows a marker's data on this piece of the compass: its place, icon and height.
		 */
		void SetCompassMarkerData(HUDMarkerData& a_data)
		{
			using func_t = decltype(&HUDCompassMarker::SetCompassMarkerData);
			static REL::Relocation<func_t> func{ REL::RelocationID(756668, 2220221) };  // VR: checked
			return func(this, a_data);
		}

		// members
		HUDMarkerData                        markerData;             // B8
		BSFixedStringCS                      majorFrameLabel;        // F0
		BSFixedStringCS                      minorFrameLabel;        // F8
		msvc::unique_ptr<BSGFxDisplayObject> locationIcon;           // 100
		msvc::unique_ptr<BSGFxDisplayObject> markerShape;            // 108
		float                                markerDistanceSquared;  // 110
	};
	static_assert(sizeof(HUDCompassMarker) == 0x118);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDPerkVaultBoy :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDPerkVaultBoy };
		static constexpr auto VTABLE{ VTABLE::HUDPerkVaultBoy };

		// members
		std::uint8_t showingVaultBoy[0x18];       // F8 - a BSTValueEventSource<ShowingPerkVaultBoyState>
		std::uint8_t currentPerkVaultBoy[0x38];   // 110 - a BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>
		bool         queueUnloadSwfAfterFadeOut;  // 148
	};
	static_assert(sizeof(HUDPerkVaultBoy) == 0x150);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDFloatingQuestMarkers :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDFloatingQuestMarkers };
		static constexpr auto VTABLE{ VTABLE::HUDFloatingQuestMarkers };

		class QuestMarker;

		/**
		 * Collects the quest targets near the player and puts their markers on the screen.
		 */
		void UpdateFloatingQuestMarkers()
		{
			using func_t = decltype(&HUDFloatingQuestMarkers::UpdateFloatingQuestMarkers);
			static REL::Relocation<func_t> func{ REL::RelocationID(1041846, 2220476) };  // VR: checked
			return func(this);
		}

		// members
		std::uint8_t markers[0x18];  // F8 - a BSTArray of owned QuestMarkers
		std::uint8_t unk110[8];      // 110
	};
	static_assert(sizeof(HUDFloatingQuestMarkers) == 0x118);

	/**
	 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDFloatingQuestMarkers::QuestMarker :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDFloatingQuestMarkers__QuestMarker };
		static constexpr auto VTABLE{ VTABLE::HUDFloatingQuestMarkers__QuestMarker };

		// members
		std::uint8_t unkB0[0x48];  // B0
	};
	static_assert(sizeof(HUDFloatingQuestMarkers::QuestMarker) == 0xF8);

	/**
	 * A HUDComponentBase of the engine's.
	 */
	class __declspec(novtable) HUDMeterBase :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDMeterBase };
		static constexpr auto VTABLE{ VTABLE::HUDMeterBase };

		// members
		BSGFxShaderFXTarget                   displayText;   // F8
		BSGFxShaderFXTarget                   meterBar;      // 1A8 - MeterBar_mc
		BSGFxShaderFXTarget                   bracket;       // 258
		msvc::unique_ptr<BSGFxShaderFXTarget> optionalBar;   // 308 - the bar behind meterBar, where the meter has one
		std::uint8_t                          unk310[0x10];  // 310
	};
	static_assert(sizeof(HUDMeterBase) == 0x320);

	/**
	 * A HUDMeterBase of the engine's.
	 */
	class __declspec(novtable) HUDMeter :
		public HUDMeterBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDMeter };
		static constexpr auto VTABLE{ VTABLE::HUDMeter };

		// add
		virtual void SetPercent();        // 09 - PDB: HUDMeter::SetPercent(bool)
		virtual void Unk_0A();            // 0A
		virtual void CalculatePercent();  // 0B - PDB: HUDActorValueMeterBase::CalculatePercent(void)

		// members
		float         percent;              // 320 - what the bar shows; CalculatePercent's last answer
		std::uint32_t displayMilliseconds;  // 324 - how long a change shows the meter
		HUDMeterType  meterType;            // 328 - the meter answers the messages for its own type
		bool          forceSetPercent;      // 32C - what UpdateDisplayObject gives SetPercent: sets the bar although percent is the same
	};
	static_assert(sizeof(HUDMeter) == 0x330);

	/**
	 * A HUDMeter of the engine's.
	 */
	class __declspec(novtable) HUDActorValueMeterBase :
		public HUDMeter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDActorValueMeterBase };
		static constexpr auto VTABLE{ VTABLE::HUDActorValueMeterBase };

		// add
		virtual void OnBeginFlashingMeter();  // 0C
		virtual void Unk_0D();                // 0D
		virtual void Unk_0E();                // 0E
		virtual bool CanPlaySoundEffects();   // 0F

		// members
		BSGFxShaderFXTarget   meterBarInternal;       // 330 - MeterBar_mc.MeterBarInternal_mc
		BSFixedString         barFlashStartSound;     // 3E0
		BSFixedString         barFlashedBrightSound;  // 3E8
		BSFixedString         barFlashedDarkSound;    // 3F0
		const ActorValueInfo* actorValue;             // 3F8 - what the meter shows
		bool                  meterBarFlashing;       // 400
	};
	static_assert(sizeof(HUDActorValueMeterBase) == 0x408);

	struct MeleeAttackJustReleasedEvent;

	/**
	 * A HUDActorValueMeterBase of the engine's.
	 */
	class __declspec(novtable) HUDActionPointMeter :
		public HUDActorValueMeterBase,                     // 00
		public BSTEventSink<MeleeAttackJustReleasedEvent>  // 408
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDActionPointMeter };
		static constexpr auto VTABLE{ VTABLE::HUDActionPointMeter };

		// members
		std::uint8_t        showingWideSubtitle[0x18];  // 410 - a BSTValueEventSink<ShowingWideSubtitleEvent>
		BSGFxShaderFXTarget actionPointSegments;        // 428 - ActionPointSegments_mc
		bool                suppressLowAPSoundEffect;   // 4D8
	};
	static_assert(sizeof(HUDActionPointMeter) == 0x4E0);

	/**
	 * A HUDMeter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDCriticalMeter :
		public HUDMeter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDCriticalMeter };
		static constexpr auto VTABLE{ VTABLE::HUDCriticalMeter };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk330[0x180];  // VR 330
#else
		std::uint8_t unk330[0xB0];  // 330
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDCriticalMeter) == 0x4B0);
#else
	static_assert(sizeof(HUDCriticalMeter) == 0x3E0);
#endif

	/**
	 * A HUDMeter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDEnemyHealthMeter :
		public HUDMeter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDEnemyHealthMeter };
		static constexpr auto VTABLE{ VTABLE::HUDEnemyHealthMeter };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint8_t unk330[0x1A8];  // VR 330
#else
		std::uint8_t unk330[0x1A0];  // 330
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDEnemyHealthMeter) == 0x4D8);
#else
	static_assert(sizeof(HUDEnemyHealthMeter) == 0x4D0);
#endif

	/**
	 * A HUDActorValueMeterBase of the engine's.
	 */
	class __declspec(novtable) HUDPlayerHealthMeter :
		public HUDActorValueMeterBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDPlayerHealthMeter };
		static constexpr auto VTABLE{ VTABLE::HUDPlayerHealthMeter };

		// members
		BSGFxShaderFXTarget radsBar;                    // 408
		std::uint8_t        showingWideSubtitle[0x18];  // 4B8 - a BSTValueEventSink<ShowingWideSubtitleEvent>
		std::uint8_t        radsPercentOfLethal[0x20];  // 4D0 - a BSTValueEventSink<CurrentRadsPercentOfLethal>
	};
	static_assert(sizeof(HUDPlayerHealthMeter) == 0x4F0);

	/**
	 * A HUDComponentBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) FlashDirectionalHitIndicators :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlashDirectionalHitIndicators };
		static constexpr auto VTABLE{ VTABLE::FlashDirectionalHitIndicators };

		class SingleDirectionalHitIndicator;

		// members
		std::uint8_t unkF8[0x18];  // F8
	};
	static_assert(sizeof(FlashDirectionalHitIndicators) == 0x110);

	/**
	 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) FlashDirectionalHitIndicators::SingleDirectionalHitIndicator :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlashDirectionalHitIndicators__SingleDirectionalHitIndicator };
		static constexpr auto VTABLE{ VTABLE::FlashDirectionalHitIndicators__SingleDirectionalHitIndicator };

		// members
		std::uint8_t unkB0[0x50];  // B0
	};
	static_assert(sizeof(FlashDirectionalHitIndicators::SingleDirectionalHitIndicator) == 0x100);

	/**
	 * A HUDComponentBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) FlashExplosiveIndicators :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlashExplosiveIndicators };
		static constexpr auto VTABLE{ VTABLE::FlashExplosiveIndicators };

		class SingleExplosiveIndicator;

		// members
		std::uint8_t unkF8[0x18];  // F8
	};
	static_assert(sizeof(FlashExplosiveIndicators) == 0x110);

	/**
	 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) FlashExplosiveIndicators::SingleExplosiveIndicator :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlashExplosiveIndicators__SingleExplosiveIndicator };
		static constexpr auto VTABLE{ VTABLE::FlashExplosiveIndicators__SingleExplosiveIndicator };

		// members
		std::uint8_t unkB0[0x140];  // B0
	};
	static_assert(sizeof(FlashExplosiveIndicators::SingleExplosiveIndicator) == 0x1F0);

	/**
	 * A HUDComponentBase of the engine's. It adds no fields to HUDComponentBase.
	 */
	class __declspec(novtable) FlashHitIndicator :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FlashHitIndicator };
		static constexpr auto VTABLE{ VTABLE::FlashHitIndicator };
	};
	static_assert(sizeof(FlashHitIndicator) == 0xF8);

	namespace HUDMarkerUtils
	{
		/**
		 * How far away an enemy still shows on the compass, in game units: it grows with the player's Perception, by other
		 * settings in survival.
		 */
		[[nodiscard]] inline float GetHostileEnemyMaxDistance()
		{
			using func_t = decltype(&GetHostileEnemyMaxDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(1475119, 2220612) };  // VR: tested
			return func();
		}
	}

	/**
	 * A timer that its owner counts down by the frame's time.
	 */
	struct ManualCountdownTimer
	{
	public:
		// members
		float timeRemaining;  // 0 - in seconds
		float duration;       // 4 - in seconds
		bool  isActive;       // 8
	};
	static_assert(sizeof(ManualCountdownTimer) == 0xC);

	/**
	 * The enemy whose health the HUD shows: V.A.T.S.'s target, the one the aim assist found, or what the player looks at.
	 */
	class HUDTargetHealthModel
	{
	public:
		// members
		BSTValueEventSink<VATSCommandTargetEvent>            vatsTarget;                // 00
		BSTValueEventSink<PlayerAutoAimActorEvent>           autoAimActor;              // 20
		BSTValueEventSink<PlayerActivatePickRefEvent>        activatePickRef;           // 40
		BSTValueEventSink<VATSForcedEnemyHealthPercentEvent> forcedEnemyHealthPercent;  // 60
		CountdownTimer                                       displayTimer;              // 80
		BSTOptional<ObjectRefHandle>                         currentTarget;             // 98
		std::int32_t                                         currentTargetType;         // A0 - 3: none
		BSTValueEventSource<HUDEnemyHealthDisplayEvent>      currentEnemyHealth;        // A8
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(HUDTargetHealthModel) == 0xE0);
#else
	static_assert(sizeof(HUDTargetHealthModel) == 0xD8);
#endif

	/**
	 * An effect on the player that gives radiation.
	 */
	struct PlayerRadiationDamageData
	{
	public:
		// members
		BSTSmartPointer<ActiveEffect> effect;  // 0
	};
	static_assert(sizeof(PlayerRadiationDamageData) == 0x8);

	/**
	 * The radiation the player takes and has: what the HUD's meter and the Geiger counter's sound follow.
	 */
	class __declspec(novtable) HUDRadiationModel :
		public BSTEventSink<PlayerActiveEffectChanged::Event>,  // 000
		public BSTEventSink<EndLoadGameEvent>                   // 008
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDRadiationModel };
		static constexpr auto VTABLE{ VTABLE::HUDRadiationModel };

		// override
		virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& a_event, BSTEventSource<PlayerActiveEffectChanged::Event>* a_source) override;  // 01
		virtual BSEventNotifyControl ProcessEvent(const EndLoadGameEvent& a_event, BSTEventSource<EndLoadGameEvent>* a_source) override;                                  // 01

		// members
		BSStringT<char, 22, FixedLengthMemoryManagementPol> currentSoundName;          // 010
		BSTSmallArray<float, 26>                            soundTierThresholds;       // 038
		BSTValueEventSource<CurrentRadsDisplayMagnitude>    currentRads;               // 0B0
		BSTValueEventSource<CurrentRadsPercentOfLethal>     percentOfLethal;           // 0C8
		BSTValueEventSource<CurrentRadiationSourceCount>    environmentalSourceCount;  // 0E0
		BSTSmallArray<PlayerRadiationDamageData, 16>        environmentalDamage;       // 0F8
		BSTSmallArray<PlayerRadiationDamageData, 16>        ingestionDamage;           // 188
		CountdownTimer                                      soundTimer;                // 218
		CountdownTimer                                      warningDisplayTimer;       // 230
		CountdownTimer                                      ingestionTimer;            // 248
		BSSoundHandle                                       soundHandle;               // 260
		std::uint32_t                                       currentSoundTier;          // 268
		BSSpinLock                                          damageLock;                // 26C - for both lists of effects
	};
	static_assert(sizeof(HUDRadiationModel) == 0x278);

	/**
	 * The explosives near the player that the HUD points at.
	 */
	class __declspec(novtable) HUDExplosivesDataModel :
		public BSTEventSink<HUDModeEvent>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDExplosivesDataModel };
		static constexpr auto VTABLE{ VTABLE::HUDExplosivesDataModel };

		// override
		virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent& a_event, BSTEventSource<HUDModeEvent>* a_source) override;  // 01

		/**
		 * Finds the explosives near the player and sends where their indicators go. Once a frame.
		 */
		void UpdateHUDModel()
		{
			using func_t = decltype(&HUDExplosivesDataModel::UpdateHUDModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1454466, 2220406) };  // VR: checked
			return func(this);
		}

		// members
		BSTValueEventSource<ExplosiveIndicatorResultEvent> currentIndicators;  // 08
		HUDModes                                           validHUDModes;      // 38
	};
	static_assert(sizeof(HUDExplosivesDataModel) == 0x58);

	/**
	 * The counts next to the HUD's ammunition: of the weapon in hand and of the explosives.
	 */
	class HUDAmmoCountModel
	{
	public:
		/**
		 * Sets the ammunition in the weapon and in the inventory from the player's weapon.
		 */
		void UpdateAmmoCount()
		{
			using func_t = decltype(&HUDAmmoCountModel::UpdateAmmoCount);
			static REL::Relocation<func_t> func{ REL::RelocationID(1377943, 2220139) };  // VR: checked
			return func(this);
		}

		// members
		BSTValueEventSource<PlayerAmmoCountEvent> ammoCount;       // 00
		std::uint32_t                             explosiveCount;  // 20
		std::uint32_t                             explosiveType;   // 24
	};
	static_assert(sizeof(HUDAmmoCountModel) == 0x28);

	/**
	 * A message that doesn't show again until its time is over.
	 */
	struct ThrottleMessageData
	{
	public:
		// members
		BSFixedString        message;  // 00
		ManualCountdownTimer timer;    // 08
	};
	static_assert(sizeof(ThrottleMessageData) == 0x18);

	/**
	 * The messages in the corner of the screen: the one shown, those that wait, and those held back for a time.
	 */
	class __declspec(novtable) HUDMessagesModel :
		public BSTEventSink<HUDInventoryChangeMessageEvent>,  // 000
		public BSTEventSink<ShowHUDMessageEvent>,             // 008
		public BSTEventSink<ClearHUDMessagesEvent>,           // 010
		public BSTEventSink<HUDModeEvent>                     // 018
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDMessagesModel };
		static constexpr auto VTABLE{ VTABLE::HUDMessagesModel };

		// override
		virtual BSEventNotifyControl ProcessEvent(const HUDInventoryChangeMessageEvent& a_event, BSTEventSource<HUDInventoryChangeMessageEvent>* a_source) override;  // 01
		virtual BSEventNotifyControl ProcessEvent(const ShowHUDMessageEvent& a_event, BSTEventSource<ShowHUDMessageEvent>* a_source) override;                        // 01
		virtual BSEventNotifyControl ProcessEvent(const ClearHUDMessagesEvent& a_event, BSTEventSource<ClearHUDMessagesEvent>* a_source) override;                    // 01
		virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent& a_event, BSTEventSource<HUDModeEvent>* a_source) override;                                      // 01

		/**
		 * Shows the next message once the one before is over, and counts the held back ones down. Once a frame.
		 */
		void UpdateHUDModel()
		{
			using func_t = decltype(&HUDMessagesModel::UpdateHUDModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(7397, 2220746) };  // VR: checked
			return func(this);
		}

		// members
		BSTValueEventSource<HUDMessageDisplayDataEvent>                 nextMessage;                  // 020
		BSTValueEventSink<CanDisplayNextHUDMessage>                     canShowNextMessage;           // 050
		BSTValueEventSink<HUDQuestVaultBoySwfName>                      questVaultBoySwfName;         // 068
		BSTValueEventSink<HasHUDMessagesEvent>                          hasHUDMessages;               // 090
		BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>             showingFeaturedItemVaultBoy;  // 0A8
		BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> throttles;                    // 0C0
		BSSpinLock                                                      throttlesLock;                // 0F8
		BSTObjectArena<ShowHUDMessageEvent, BSTObjectArenaHeapAlloc, 8> queuedMessages;               // 100
		BSSpinLock                                                      queuedMessagesLock;           // 138
		HUDModes                                                        validHUDModes;                // 140
	};
	static_assert(sizeof(HUDMessagesModel) == 0x160);

	/**
	 * The animated Vault Boys of the perks: the one that plays and those that wait.
	 */
	class __declspec(novtable) HUDPerkVaultBoyModel :
		public BSTEventSink<HUDPerkVaultBoyData>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDPerkVaultBoyModel };
		static constexpr auto VTABLE{ VTABLE::HUDPerkVaultBoyModel };

		// override
		virtual BSEventNotifyControl ProcessEvent(const HUDPerkVaultBoyData& a_event, BSTEventSource<HUDPerkVaultBoyData>* a_source) override;  // 01

		// members
		BSTObjectArena<HUDPerkVaultBoyData, BSTObjectArenaHeapAlloc, 32> queuedVaultBoys;         // 08
		BSTValueEventSource<HUDPerkVaultBoySwfDisplayEvent>              currentVaultBoy;         // 40
		BSTValueEventSink<ShowingPerkVaultBoyState>                      showingVaultBoy;         // 70
		BSTValueEventSink<ShowingVATSCritAnim>                           showingVATSCritAnim;     // 88
		BSTValueEventSink<ShowingDialogueSpeechChallengeAnim>            showingSpeechChallenge;  // A0
		CountdownTimer                                                   cooldownTimer;           // B8
		BSSpinLock                                                       lock;                    // D0
	};
	static_assert(sizeof(HUDPerkVaultBoyModel) == 0xD8);

	/**
	 * Experience the HUD's meter is about to show, and how it fills the meter of the level.
	 */
	struct ExperienceModelData
	{
	public:
		// members
		XPChangeData change;           // 00
		float        newExperience;    // 10
		float        levelExperience;  // 14 - the experience the level starts at
		float        nextExperience;   // 18 - the experience the next level starts at
		float        levelRange;       // 1C - the difference of the two
		float        startProgress;    // 20 - the meter before the change, 0 to 1
		float        endProgress;      // 24 - the meter after it; above 1 when the player gains a level
	};
	static_assert(sizeof(ExperienceModelData) == 0x28);

	/**
	 * The notifications of quests, places and experience: what the HUD shows now, what waits, and the times between them.
	 */
	class __declspec(novtable) HUDNotificationsModel :
		public BSTEventSink<HUDExperienceUpdateEvent>,  // 000
		public BSTEventSink<HUDNotificationEvent>,      // 008
		public BSTEventSink<HUDModeEvent>               // 010
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDNotificationsModel };
		static constexpr auto VTABLE{ VTABLE::HUDNotificationsModel };

		// override
		virtual BSEventNotifyControl ProcessEvent(const HUDExperienceUpdateEvent& a_event, BSTEventSource<HUDExperienceUpdateEvent>* a_source) override;  // 01
		virtual BSEventNotifyControl ProcessEvent(const HUDNotificationEvent& a_event, BSTEventSource<HUDNotificationEvent>* a_source) override;          // 01
		virtual BSEventNotifyControl ProcessEvent(const HUDModeEvent& a_event, BSTEventSource<HUDModeEvent>* a_source) override;                          // 01

		/**
		 * Whether the experience meter can show a change now.
		 */
		[[nodiscard]] bool CanDisplayXPChange(ExperienceModelData& a_data)
		{
			using func_t = decltype(&HUDNotificationsModel::CanDisplayXPChange);
			static REL::Relocation<func_t> func{ REL::RelocationID(1541491, 2221154) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * Ends the change of experience another notification waits for. 1.10.984 and later have it inlined.
		 */
		void ClearSyncedXPUpdate()
		{
			using func_t = decltype(&HUDNotificationsModel::ClearSyncedXPUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(449586, 0) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether the meter has shown a change another notification waits for. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] bool IsExperienceMeterDoneShowingSyncedXP(XPChangeData& a_data)
		{
			using func_t = decltype(&HUDNotificationsModel::IsExperienceMeterDoneShowingSyncedXP);
			static REL::Relocation<func_t> func{ REL::RelocationID(1566176, 0) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * Whether the meter may show a change together with its notification. 1.10.984 and later have it inlined.
		 */
		[[nodiscard]] bool IsExperienceMeterReadyToShowSyncedXP(XPChangeData& a_data)
		{
			using func_t = decltype(&HUDNotificationsModel::IsExperienceMeterReadyToShowSyncedXP);
			static REL::Relocation<func_t> func{ REL::RelocationID(170386, 0) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * Ties a change of experience to a notification that shows for a time. 1.10.984 and later have it inlined.
		 */
		void SetSyncedXPUpdate(XPChangeData& a_data, std::uint32_t a_milliseconds)
		{
			using func_t = decltype(&HUDNotificationsModel::SetSyncedXPUpdate);
			static REL::Relocation<func_t> func{ REL::RelocationID(543361, 0) };  // VR: checked
			return func(this, a_data, a_milliseconds);
		}

		/**
		 * Moves the time of the notification that shows on, and takes it away once it is over. It starts with a_minTime when it is the
		 * only one and with a_maxTime when others wait, in milliseconds. One left alone ends as soon as it has shown for a_minTime.
		 */
		void UpdateDisplayTimers(std::uint32_t a_minTime, std::uint32_t a_maxTime)
		{
			using func_t = decltype(&HUDNotificationsModel::UpdateDisplayTimers);
			static REL::Relocation<func_t> func{ REL::RelocationID(27517, 2221152) };  // VR: checked
			return func(this, a_minTime, a_maxTime);
		}

		/**
		 * Shows the next change of experience.
		 */
		void UpdateExperienceMeter()
		{
			using func_t = decltype(&HUDNotificationsModel::UpdateExperienceMeter);
			static REL::Relocation<func_t> func{ REL::RelocationID(1237281, 2221153) };  // VR: checked
			return func(this);
		}

		/**
		 * Shows the name of a place the player has discovered.
		 */
		void UpdateLocationVignette()
		{
			using func_t = decltype(&HUDNotificationsModel::UpdateLocationVignette);
			static REL::Relocation<func_t> func{ REL::RelocationID(307644, 2221151) };  // VR: checked
			return func(this);
		}

		/**
		 * Shows a finished quest.
		 */
		void UpdateQuestVignette_QuestCompleted()
		{
			using func_t = decltype(&HUDNotificationsModel::UpdateQuestVignette_QuestCompleted);
			static REL::Relocation<func_t> func{ REL::RelocationID(1305825, 2221150) };  // VR: checked
			return func(this);
		}

		// members
		HUDModes                                                         questUpdateModes;                // 018
		HUDModes                                                         experienceMeterModes;            // 038
		HUDModes                                                         tutorialTextModes;               // 058
		HUDModes                                                         messagesModes;                   // 078
		BSTArray<nsHUDTypes::NotificationInfo>                           notifications;                   // 098
		BSSpinLock                                                       notificationsLock;               // 0B0
		BSTValueEventSource<HUDTutorialTextEvent>                        tutorialText;                    // 0B8
		BSTValueEventSource<HUDObjectiveDisplayEvent>                    currentObjective;                // 0D8
		BSTValueEventSource<HUDQuestVaultBoySwfName>                     currentQuestVaultBoy;            // 100
		BSTValueEventSource<HUDNotificationDisplayEvent>                 currentNotification;             // 120
		BSTValueEventSource<ShowingExperienceEvent>                      showingExperience;               // 148
		BSTValueEventSink<CanDisplayNextHUDObjective>                    canShowNextObjective;            // 160
		BSTValueEventSink<HasHUDMessagesEvent>                           hasHUDMessages;                  // 178
		BSTValueEventSink<ShowingFeaturedItemVaultBoyEvent>              showingFeaturedItemVaultBoy;     // 190
		ManualCountdownTimer                                             displayTimer;                    // 1A8
		ManualCountdownTimer                                             postDisplayCooldownTimer;        // 1B4
		ManualCountdownTimer                                             syncedEventTimer;                // 1C0
		BSTObjectArena<ExperienceModelData, BSTObjectArenaHeapAlloc, 32> experienceUpdates;               // 1D0
		BSSpinLock                                                       experienceUpdatesLock;           // 208
		BSTValueEventSource<ExperienceMeterDisplayEvent>                 experienceMeter;                 // 210
		BSTOptional<XPChangeData>                                        currentSyncedXP;                 // 230
		ManualCountdownTimer                                             experienceDisplayTimer;          // 244
		ManualCountdownTimer                                             experienceSoundDelayTimer;       // 250
		ManualCountdownTimer                                             experienceDisplayCooldownTimer;  // 25C
		CountdownTimer                                                   experienceSoundCooldownTimer;    // 268
	};
	static_assert(sizeof(HUDNotificationsModel) == 0x280);

	/**
	 * An effect on the player that has an icon on the HUD.
	 */
	struct PlayerActiveEffectData
	{
	public:
		// members
		BSTSmartPointer<ActiveEffect> effect;  // 00
		std::int32_t                  icon;    // 08
		std::int32_t                  color;   // 0C
	};
	static_assert(sizeof(PlayerActiveEffectData) == 0x10);

	/**
	 * The effects on the player whose icons the HUD shows.
	 */
	class __declspec(novtable) HUDActiveEffectsModel :
		public BSTEventSink<PlayerActiveEffectChanged::Event>,  // 000
		public BSTEventSink<EndLoadGameEvent>                   // 008
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDActiveEffectsModel };
		static constexpr auto VTABLE{ VTABLE::HUDActiveEffectsModel };

		// override
		virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& a_event, BSTEventSource<PlayerActiveEffectChanged::Event>* a_source) override;  // 01
		virtual BSEventNotifyControl ProcessEvent(const EndLoadGameEvent& a_event, BSTEventSource<EndLoadGameEvent>* a_source) override;                                  // 01

		// members
		BSTSmallArray<PlayerActiveEffectData, 64>         activeEffects;      // 010
		BSSpinLock                                        activeEffectsLock;  // 420
		BSTValueEventSource<PlayerActiveEffectIconsEvent> currentIcons;       // 428
	};
	static_assert(sizeof(HUDActiveEffectsModel) == 0x460);

	/**
	 * Collects the compass's markers: quest targets, then places, a few of these at a time.
	 */
	struct CalculateCompassMarkersFunctor
	{
	public:
		/**
		 * Adds the reference to markers with its angle from where the camera looks; nothing for the player or once 48 are there.
		 * Every marker of the compass comes through here.
		 */
		void CalculateCompassAngle(const ObjectRefHandle& a_ref, MarkerIconTypes a_icon, bool a_showFloatingQuestMarker, bool a_hostile)
		{
			using func_t = decltype(&CalculateCompassMarkersFunctor::CalculateCompassAngle);
			static REL::Relocation<func_t> func{ REL::RelocationID(915287, 2220615) };  // VR: checked
			return func(this, a_ref, a_icon, a_showFloatingQuestMarker, a_hostile);
		}

		/**
		 * Adds the enemies near the player to the compass.
		 */
		void UpdateEnemyMarkers()
		{
			using func_t = decltype(&CalculateCompassMarkersFunctor::UpdateEnemyMarkers);
			static REL::Relocation<func_t> func{ REL::RelocationID(1005363, 2220618) };  // VR: checked
			return func(this);
		}

		/**
		 * Adds the map markers near the player to the compass.
		 */
		void UpdateLocationMarkers()
		{
			using func_t = decltype(&CalculateCompassMarkersFunctor::UpdateLocationMarkers);
			static REL::Relocation<func_t> func{ REL::RelocationID(1153736, 2220617) };  // VR: checked
			return func(this);
		}

		// members
		BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> markers;              // 00
		BSTArray<std::uint32_t>                                    locationIndices;      // 38
		std::uint32_t                                              locationUpdateIndex;  // 50
	};
	static_assert(sizeof(CalculateCompassMarkersFunctor) == 0x58);

	/**
	 * The name of a place as a widget of the HUD shows it for some seconds.
	 */
	class __declspec(novtable) FlashLocationText :
		public HUDComponentBase  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::FlashLocationText };
		static constexpr auto VTABLE{ VTABLE::FlashLocationText };

		/**
		 * Shows the text at once, for some seconds.
		 */
		void ShowLocationText(const char* a_text)
		{
			using func_t = decltype(&FlashLocationText::ShowLocationText);
			static REL::Relocation<func_t> func{ REL::RelocationID(889269, 2223245) };  // VR: checked
			return func(this, a_text);
		}

		// members
		ManualCountdownTimer timer;  // 0F8 - of the text shown
		BSFixedString        text;   // 108 - the last one shown
	};
	static_assert(sizeof(FlashLocationText) == 0x110);

	/**
	 * The HUD's own FlashLocationText, "LeftMeters_mc.LocationText_mc.RegionText": it doesn't show a name again too soon.
	 */
	class __declspec(novtable) HUDLocationText :
		public FlashLocationText  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDLocationText };
		static constexpr auto VTABLE{ VTABLE::HUDLocationText };

		// members
		BSTObjectArena<ThrottleMessageData, BSTObjectArenaHeapAlloc, 8> throttledNames;  // 110
	};
	static_assert(sizeof(HUDLocationText) == 0x148);

	/**
	 * A FlashDirectionalHitIndicators of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) DirectionalHitIndicators :
		public FlashDirectionalHitIndicators  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DirectionalHitIndicators };
		static constexpr auto VTABLE{ VTABLE::DirectionalHitIndicators };

		// override (FlashDirectionalHitIndicators)
		~DirectionalHitIndicators() override;  // 00
		void UpdateDisplayObject() override;   // 04

		// members
		std::uint8_t unk110[0x38];  // 110
	};
	static_assert(sizeof(DirectionalHitIndicators) == 0x148);

	/**
	 * A FlashExplosiveIndicators of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ExplosiveIndicators :
		public FlashExplosiveIndicators  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExplosiveIndicators };
		static constexpr auto VTABLE{ VTABLE::ExplosiveIndicators };

		// override (FlashExplosiveIndicators)
		~ExplosiveIndicators() override;      // 00
		void UpdateDisplayObject() override;  // 04

		// members
		std::uint8_t unk110[0x38];  // 110
	};
	static_assert(sizeof(ExplosiveIndicators) == 0x148);

	/**
	 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDCrosshair::FXCrosshairBase :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDCrosshair__FXCrosshairBase };
		static constexpr auto VTABLE{ VTABLE::HUDCrosshair__FXCrosshairBase };

		class FXCrosshairTicks;

		// members
		std::uint8_t unkB0[0x420];  // B0
	};
	static_assert(sizeof(HUDCrosshair::FXCrosshairBase) == 0x4D0);

	/**
	 * A HUDComponentBase of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDFlashLightWidget :
		public HUDComponentBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDFlashLightWidget };
		static constexpr auto VTABLE{ VTABLE::HUDFlashLightWidget };

		// override (HUDComponentBase)
		~HUDFlashLightWidget() override;      // 00
		void UpdateDisplayObject() override;  // 04

		// members
		std::uint8_t unkF8[0x18];  // F8
	};
	static_assert(sizeof(HUDFlashLightWidget) == 0x110);

	/**
	 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) HUDCrosshair::FXCrosshairBase::FXCrosshairTicks :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDCrosshair__FXCrosshairBase__FXCrosshairTicks };
		static constexpr auto VTABLE{ VTABLE::HUDCrosshair__FXCrosshairBase__FXCrosshairTicks };

		// members
		std::uint8_t unkB0[0x2C0];  // B0
	};
	static_assert(sizeof(HUDCrosshair::FXCrosshairBase::FXCrosshairTicks) == 0x370);
}
