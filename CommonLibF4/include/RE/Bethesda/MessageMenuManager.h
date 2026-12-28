#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/UIMessage.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	namespace Scaleform::GFx
	{
		class Value;
	}

	class ContainerMenuBase;
	class LooksMenu;
	class MainMenu;

	class BGSConstructibleObject;
	class BarterMenu;

	class TESObjectREFR;

	enum class UI_DEPTH_PRIORITY;

	enum class WARNING_TYPES
	{
		kDefault,
		kSystem,
		kCombat,
		kAnimation,
		kAI,
		kScripts,
		kSaveLoad,
		kDialogue,
		kQuests,
		kPackages,
		kEditor,
		kModels,
		kTextures,
		kPlugins,
		kMasterFile,
		kForms,
		kMagic,
		kShaders,
		kRendering,
		kPathfinding,
		kMenus,
		kAudio,
		kCells,
		kHavok,
		kFaceGen,
		kWater,
		kInGameMessage,
		kMemory,
		kPerformance,
		kLootJoy,
		kVATS,
		kDismember,
		kCompanion,
		kWorkshop,
	};

	/**
	 * A message box's button callback. 8-byte aligned, as the engine's are: its subclasses need not be multiples of
	 * 0x10 (the engine allocates Workshop::RequestStoreCallback with 0x48 on every runtime).
	 */
	class IMessageBoxCallback :
		public BSIntrusiveRefCounted  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IMessageBoxCallback };
		static constexpr auto VTABLE{ VTABLE::IMessageBoxCallback };

		virtual ~IMessageBoxCallback() = default;  // 00

		// add
		virtual void operator()(std::uint8_t a_buttonIdx) = 0;  // 01
	};
	static_assert(sizeof(IMessageBoxCallback) == 0x10);

	class __declspec(novtable) MessageBoxData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MessageBoxData };
		static constexpr auto VTABLE{ VTABLE::MessageBoxData };

		/**
		 * The button the cancel key presses, -1 for none. Only 1.11.x has one: at 68, after the members below, which
		 * makes the box 0x70 long there. The other runtimes give -1.
		 */
		[[nodiscard]] std::int32_t GetCancelButtonIndex() const noexcept
		{
			return REL::Module::IsAE() ? REL::RelocateMember<const std::int32_t>(this, 0x68) : -1;
		}

		// members, at 1.10.x's and VR's offsets
		BSStringT<char>                                headerText;      // 18
		BSStringT<char>                                bodyText;        // 28
		BSTArray<BSStringT<char>>                      buttonText;      // 38
		REX::EnumSet<WARNING_TYPES, std::uint32_t>     warningContext;  // 50
		BSTSmartPointer<IMessageBoxCallback>           callback;        // 58
		REX::EnumSet<UI_DEPTH_PRIORITY, std::uint32_t> menuDepth;       // 60
		bool                                           modal;           // 64
		bool                                           ensureUnique;    // 65
	};
	static_assert(sizeof(MessageBoxData) == 0x68);  // 1.10.x's and VR's; 1.11.x's is 0x70

	class MessageMenuManager :
		public BSTSingletonSDM<MessageMenuManager>  // 00
	{
	public:
		[[nodiscard]] static MessageMenuManager* GetSingleton()
		{
			static REL::Relocation<MessageMenuManager**> singleton{ REL::RelocationID(959572, 2689087, 959572, 4796373) };
			return *singleton;
		}

		/**
		 * Shows a message box with up to four buttons. a_cancelButtonIndex is 1.11.x's: the button the cancel key
		 * presses, -1 for none; the other runtimes' function has no such argument and never reads it.
		 */
		void Create(
			const char*          a_headerText,
			const char*          a_bodyText,
			IMessageBoxCallback* a_callback,
			WARNING_TYPES        a_warningContext,
			const char*          a_button1Text = nullptr,
			const char*          a_button2Text = nullptr,
			const char*          a_button3Text = nullptr,
			const char*          a_button4Text = nullptr,
			bool                 a_ensureUnique = false,
			std::int32_t         a_cancelButtonIndex = -1)
		{
			using func_t = decltype(&MessageMenuManager::Create);
			static REL::Relocation<func_t> func{ REL::RelocationID(89563, 2249456) };  // VR: checked
			return func(this, a_headerText, a_bodyText, a_callback, a_warningContext, a_button1Text, a_button2Text, a_button3Text, a_button4Text, a_ensureUnique, a_cancelButtonIndex);
		}

		/**
		 * Shows a message box with one button, "$OK"; the callback gets 0 when it is pressed.
		 */
		void CreateOKMessage(const char* a_headerText, const char* a_bodyText, IMessageBoxCallback* a_callback, WARNING_TYPES a_warningContext, bool a_ensureUnique = false)
		{
			using func_t = decltype(&MessageMenuManager::CreateOKMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1216502, 2249458, 1216502, 4486572) };  // VR: tested
			return func(this, a_headerText, a_bodyText, a_callback, a_warningContext, a_ensureUnique);
		}

		/**
		 * Shows a message box with "$Yes" as button 0 and "$No" as button 1, the other way round when a_noFirst is set.
		 * a_cancelButtonIndex is 1.11.x's: the button the cancel key presses, -1 for none; the other runtimes' function
		 * has no such argument and never reads it.
		 */
		void CreateYesNoMessage(
			const char*          a_headerText,
			const char*          a_bodyText,
			IMessageBoxCallback* a_callback,
			WARNING_TYPES        a_warningContext,
			bool                 a_noFirst = false,
			bool                 a_ensureUnique = false,
			std::int32_t         a_cancelButtonIndex = -1)
		{
			using func_t = decltype(&MessageMenuManager::CreateYesNoMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(245555, 2249459, 245555, 4486573) };  // VR: tested
			return func(this, a_headerText, a_bodyText, a_callback, a_warningContext, a_noFirst, a_ensureUnique, a_cancelButtonIndex);
		}

		/**
		 * Shows a message box with any number of buttons. The callback gets the index of the one pressed; the queue keeps a
		 * reference to it. a_cancelButtonIndex is 1.11.x's: the button the cancel key presses, -1 for none. The message is
		 * dropped without a word while the game quits, when 20 wait already, or when a_warningContext is suppressed.
		 */
		void QueueMessage(
			const char*                          a_headerText,
			const char*                          a_bodyText,
			IMessageBoxCallback*                 a_callback,
			WARNING_TYPES                        a_warningContext,
			const BSScrapArray<BSStringT<char>>* a_buttonText,
			bool                                 a_modal = true,
			bool                                 a_ensureUnique = false,
			std::int32_t                         a_cancelButtonIndex = -1)
		{
			using func_t = decltype(&MessageMenuManager::QueueMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1191794, 2249457) };  // VR: verified
			return func(this, a_headerText, a_bodyText, a_callback, a_warningContext, a_buttonText, a_modal, a_ensureUnique, a_cancelButtonIndex);
		}

		/**
		 * Whether a box of a_warningType may be shown. Always while TES runs no cell tests (runningCellTests,
		 * runningCellTests2); otherwise not for a type disabledWarnings turns off, nor while 20 boxes or more wait
		 * (kInGameMessage excepted).
		 */
		[[nodiscard]] bool CanShowMessage(WARNING_TYPES a_warningType)
		{
			using func_t = decltype(&MessageMenuManager::CanShowMessage);
			static REL::Relocation<func_t> func{ REL::VariantID(152385, 2249460, 0x13299D0) };  // VR: tested
			return func(this, a_warningType);
		}

		/**
		 * Takes the newest box off messages and returns it, deleting on the way the newer ones disabledWarnings turns
		 * off; null when none is left. The caller owns the box: MessageBoxMenu shows it.
		 */
		[[nodiscard]] MessageBoxData* GetNextMessage()
		{
			using func_t = decltype(&MessageMenuManager::GetNextMessage);
			static REL::Relocation<func_t> func{ REL::VariantID(311206, 2249462, 0x1329B30) };  // VR: tested
			return func(this);
		}

		/**
		 * Queues a show message for MessageBoxMenu when boxes wait in messages and the menu isn't open.
		 */
		void ShowMessages()
		{
			using func_t = decltype(&MessageMenuManager::ShowMessages);
			static REL::Relocation<func_t> func{ REL::VariantID(843289, 2249461, 0x1329AD0) };  // VR: tested
			return func(this);
		}

		// members
		BSReadWriteLock                            messageRWLock;          // 04
		BSTArray<MessageBoxData*>                  messages;               // 10
		REX::EnumSet<WARNING_TYPES, std::uint32_t> currentWarningContext;  // 28
		bool                                       disabledWarnings[34];   // 2C
	};
	static_assert(sizeof(MessageMenuManager) == 0x50);

	namespace Workshop
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) RequestRepairCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__RequestRepairCallback };
			static constexpr auto VTABLE{ VTABLE::Workshop__RequestRepairCallback };

			// members
			ObjectRefHandle               repairRef;  // 10
			const BGSConstructibleObject* recipe;     // 18
		};
		static_assert(sizeof(RequestRepairCallback) == 0x20);
	}

	namespace TerminalMenuUtils
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) HolotapeSelectionCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::TerminalMenuUtils__HolotapeSelectionCallback };
			static constexpr auto VTABLE{ VTABLE::TerminalMenuUtils__HolotapeSelectionCallback };

			// members
			BSTArray<std::uint32_t> holotapes;  // 10 - one for each button
		};
		static_assert(sizeof(HolotapeSelectionCallback) == 0x28);
	}

	namespace Workshop
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) RequestStoreCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__RequestStoreCallback };
			static constexpr auto VTABLE{ VTABLE::Workshop__RequestStoreCallback };

			// members
			NiPointer<TESObjectREFR> storeRef;     // 10 - what is to be stored
			std::uint8_t             unk18[0x30];  // 18
		};
		static_assert(sizeof(RequestStoreCallback) == 0x48);
	}

	namespace nsBarterMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) ConfirmInvestmentCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsBarterMenu__ConfirmInvestmentCallback };
			static constexpr auto VTABLE{ VTABLE::nsBarterMenu__ConfirmInvestmentCallback };

			// members
			BarterMenu*   barterMenu;  // 10
			std::uint32_t caps;        // 18
		};
		static_assert(sizeof(ConfirmInvestmentCallback) == 0x20);
	}

	namespace nsBarterMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) HideMenuCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsBarterMenu__HideMenuCallback };
			static constexpr auto VTABLE{ VTABLE::nsBarterMenu__HideMenuCallback };

			// members
			std::uint8_t unk10[0x8];  // 10
		};
		static_assert(sizeof(HideMenuCallback) == 0x18);
	}

	namespace nsContainerMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) ConfirmTakeAllTheThingsCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsContainerMenu__ConfirmTakeAllTheThingsCallback };
			static constexpr auto VTABLE{ VTABLE::nsContainerMenu__ConfirmTakeAllTheThingsCallback };

			// members
			ContainerMenuBase* menu;  // 10
		};
		static_assert(sizeof(ConfirmTakeAllTheThingsCallback) == 0x18);
	}

	namespace nsMainMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's. It adds no fields to IMessageBoxCallback.
		 */
		class __declspec(novtable) DeviceSelectCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsMainMenu__DeviceSelectCallback };
			static constexpr auto VTABLE{ VTABLE::nsMainMenu__DeviceSelectCallback };
		};
		static_assert(sizeof(DeviceSelectCallback) == 0x10);
	}

	namespace nsMainMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's. It adds no fields to IMessageBoxCallback.
		 */
		class __declspec(novtable) NoDurangoUserSignedInCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsMainMenu__NoDurangoUserSignedInCallback };
			static constexpr auto VTABLE{ VTABLE::nsMainMenu__NoDurangoUserSignedInCallback };
		};
		static_assert(sizeof(NoDurangoUserSignedInCallback) == 0x10);
	}

	namespace nsPauseMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's. It adds no fields to IMessageBoxCallback.
		 */
		class __declspec(novtable) UserDisengagedCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsPauseMenu__UserDisengagedCallback };
			static constexpr auto VTABLE{ VTABLE::nsPauseMenu__UserDisengagedCallback };
		};
		static_assert(sizeof(UserDisengagedCallback) == 0x10);
	}

	namespace nsSPECIALMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) ConfirmResetPointsCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsSPECIALMenu__ConfirmResetPointsCallback };
			static constexpr auto VTABLE{ VTABLE::nsSPECIALMenu__ConfirmResetPointsCallback };

			// members
			Scaleform::GFx::Value* menuObj;  // 10
		};
		static_assert(sizeof(ConfirmResetPointsCallback) == 0x18);
	}

	/**
	 * A IMessageBoxCallback of the engine's.
	 */
	class __declspec(novtable) DefaultMessageBoxCallback :
		public IMessageBoxCallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DefaultMessageBoxCallback };
		static constexpr auto VTABLE{ VTABLE::DefaultMessageBoxCallback };

		// members
		void* function;  // 10 - called with the button
	};
	static_assert(sizeof(DefaultMessageBoxCallback) == 0x18);

	namespace LooksMenuUtils
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) ExitConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LooksMenuUtils__ExitConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::LooksMenuUtils__ExitConfirmCallback };

			// members
			bool* changesCanceled;  // 10
		};
		static_assert(sizeof(ExitConfirmCallback) == 0x18);
	}

	namespace nsBarterMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) CancelTradeInProgressCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsBarterMenu__CancelTradeInProgressCallback };
			static constexpr auto VTABLE{ VTABLE::nsBarterMenu__CancelTradeInProgressCallback };

			// members
			BarterMenu* menu;  // 10
		};
		static_assert(sizeof(CancelTradeInProgressCallback) == 0x18);
	}

	namespace nsBarterMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) ConfirmTradeCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsBarterMenu__ConfirmTradeCallback };
			static constexpr auto VTABLE{ VTABLE::nsBarterMenu__ConfirmTradeCallback };

			// members
			BarterMenu* menu;  // 10
		};
		static_assert(sizeof(ConfirmTradeCallback) == 0x18);
	}

	namespace nsBarterMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) VendorCapsTooLowCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsBarterMenu__VendorCapsTooLowCallback };
			static constexpr auto VTABLE{ VTABLE::nsBarterMenu__VendorCapsTooLowCallback };

			// members
			BarterMenu* menu;  // 10
		};
		static_assert(sizeof(VendorCapsTooLowCallback) == 0x18);
	}

	namespace nsMainMenu
	{
		/**
		 * A IMessageBoxCallback of the engine's. Its fields are not mapped.
		 */
		struct __declspec(novtable) DLCChanged_ConfirmResetCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsMainMenu__DLCChanged_ConfirmResetCallback };
			static constexpr auto VTABLE{ VTABLE::nsMainMenu__DLCChanged_ConfirmResetCallback };

			// members
			std::uint8_t unk10[0x8];  // 10
		};
		static_assert(sizeof(DLCChanged_ConfirmResetCallback) == 0x18);
	}

	namespace LooksMenuUtils
	{
		/**
		 * A IMessageBoxCallback of the engine's.
		 */
		class __declspec(novtable) ChangePresetConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LooksMenuUtils__ChangePresetConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::LooksMenuUtils__ChangePresetConfirmCallback };

			// members
			LooksMenu*    menu;            // 10
			std::uint32_t newPresetIndex;  // 18
		};
		static_assert(sizeof(ChangePresetConfirmCallback) == 0x20);

		/**
		 * Opens the looks menu on a_ref, as Papyrus's Game.ShowRaceMenu does, with its arguments.
		 */
		inline void ShowLooksMenu(TESObjectREFR* a_ref, std::uint32_t a_mode, TESObjectREFR* a_femaleSpouse, TESObjectREFR* a_maleSpouse, TESObjectREFR* a_vendor)
		{
			using func_t = decltype(&ShowLooksMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(411372, 2223366) };  // VR: checked
			return func(a_ref, a_mode, a_femaleSpouse, a_maleSpouse, a_vendor);
		}
	}

	namespace CreationClub
	{
		/**
		 * An IMessageBoxCallback of the engine's. It adds no fields. 1.10.163 and 1.10.984 have it, 1.11 and VR do not.
		 */
		class __declspec(novtable) CreationChanged_ConfirmResetCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::CreationClub__CreationChanged_ConfirmResetCallback };
			static constexpr auto VTABLE{ VTABLE::CreationClub__CreationChanged_ConfirmResetCallback };

			// override (IMessageBoxCallback)
			~CreationChanged_ConfirmResetCallback() override;    // 00
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(CreationChanged_ConfirmResetCallback) == 0x10);
	}

	namespace nsIncludedContentMessage
	{
		/**
		 * An IMessageBoxCallback of the engine's. It adds no fields. Only 1.10.984 and 1.11 have it.
		 */
		class __declspec(novtable) IncludedContentMessageDialogCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsIncludedContentMessage__IncludedContentMessageDialogCallback };
			static constexpr auto VTABLE{ VTABLE::nsIncludedContentMessage__IncludedContentMessageDialogCallback };

			// override (IMessageBoxCallback)
			~IncludedContentMessageDialogCallback() override;    // 00
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(IncludedContentMessageDialogCallback) == 0x10);
	}
}
