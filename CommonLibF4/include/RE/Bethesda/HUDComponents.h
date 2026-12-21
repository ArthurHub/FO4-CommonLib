#pragma once

#include "RE/Bethesda/BSExtraData.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTOptional.h"
#include "RE/Bethesda/BSTimer.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/HUDModes.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class TESQuest;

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
		virtual bool Unk_02(void);                                        // 02 - { return false; }
		virtual void Unk_03(void);                                        // 03 - { return; }
		virtual void UpdateDisplayObject();                               // 04 - fades the widget, once a frame
		virtual void UpdateHUDMode(const BSTArray<HUDModeType>& a_mode);  // 05 - shows or hides it at once for the HUD's modes
		virtual void UpdateColor();                                       // 06 - { SetToHUDColor(displayWarningColor); }
		virtual bool CanBeVisible();                                      // 07
		virtual bool CanBeVisibleInHUDMode();                             // 08 - { return hudModes.canBeVisible; }

		// members
		std::uint64_t                            displayStartTime;      // B0 - in the UI clock's milliseconds, of a timed display
		std::uint64_t                            displayEndTime;        // B8
		bool                                     displayTimed;          // C0 - shown until displayEndTime only
		HUDModes                                 hudModes;              // C8
		float                                    fadeRate;              // E8 - alpha per second while fading in or out
		REX::EnumSet<DisplayState, std::int32_t> displayState;          // EC
		bool                                     unkF0;                 // F0
		bool                                     widgetDisplayEnabled;  // F1 - shown whatever the timer says
		bool                                     displayWarningColor;   // F2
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
	 * What the quick loot panel shows. Its six event sinks (MenuOpenCloseEvent at 10, then HUDModeEvent,
	 * OpenContainerMenuEventData, TESContainerChangedEvent, ClearQuickContainerEvent, MenuModeChangeEvent) and the data
	 * behind them aren't declared: it is larger than this class.
	 */
	class __declspec(novtable) HUDQuickContainerDataModel :
		public BSInputEventUser  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDQuickContainerDataModel };
		static constexpr auto VTABLE{ VTABLE::HUDQuickContainerDataModel };

		// Fills in the rows of the container the player looks at.
		void AddItemRows(QuickContainerStateData& a_state)
		{
			using func_t = decltype(&HUDQuickContainerDataModel::AddItemRows);
			static REL::Relocation<func_t> func{ REL::VariantID(793418, 2221647, 0xA948D0) };  // VR: checked
			return func(this, a_state);
		}
	};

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
}
