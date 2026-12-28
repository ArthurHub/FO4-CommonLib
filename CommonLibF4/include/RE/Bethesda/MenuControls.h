#pragma once

#include "RE/Bethesda/BSInputEventReceiver.h"
#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	struct CameraZoomHandler;
	struct ClickHandler;
	struct GFxConvertHandler;
	struct QuickSaveLoadHandler;

	struct __declspec(novtable) MenuOpenHandler :
		public BSInputEventUser  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MenuOpenHandler };
		static constexpr auto VTABLE{ VTABLE::MenuOpenHandler };

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool canStartWorkshop;  // VR 10 - the button went down near a workshop, so holding it starts workshop mode
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(MenuOpenHandler) == 0x18);
#else
	static_assert(sizeof(MenuOpenHandler) == 0x10);
#endif

	// Opens and closes the Pip-Boy with its button.
	struct __declspec(novtable) PipboyHandler :
		public BSInputEventUser  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyHandler };
		static constexpr auto VTABLE{ VTABLE::PipboyHandler };

		// members
		bool buttonHoldDebounce;  // 10
		bool pressRegistered;     // 11
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool          unk12;  // VR 12
		std::uint32_t unk14;  // VR 14
#endif
		alignas(8) std::byte unk18[0x18];  // 18 - a BSTValueEventSink<BlockPipboyOpeningEvent>
	};
	static_assert(sizeof(PipboyHandler) == 0x30);

	class MenuControls :
		public BSInputEventReceiver,          // 00
		public BSTSingletonSDM<MenuControls>  // 10
	{
	public:
		[[nodiscard]] static MenuControls* GetSingleton()
		{
			static REL::Relocation<MenuControls**> singleton{ REL::RelocationID(520890, 2689089, 520890, 4796375) };  // VR: checked
			return *singleton;
		}

		/**
		 * Makes the menu input handlers and adds them to handlers. MenuControls' constructor calls it once; F4SE hooks it
		 * to add its own handler. A second call adds every handler again.
		 */
		void RegisterHandlers()
		{
			using func_t = decltype(&MenuControls::RegisterHandlers);
			static REL::Relocation<func_t> func{ REL::RelocationID(548136, 2249389) };  // VR: checked
			return func(this);
		}

		/**
		 * Pauses the game: presses the pause button, or while a menu-mode menu is open closes PauseMenu or opens it. On
		 * 1.10.984 and later it passes what the game's own callers do (false, the function's name).
		 */
		void ForcePauseGame()
		{
#if !defined(ENABLE_FALLOUT_VR) || defined(ENABLE_FALLOUT_NG) || defined(ENABLE_FALLOUT_F4)
			ForcePauseGame(false);
#else
			using func_t = void (*)(MenuControls*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1307560, 2249384) };  // VR: checked
			func(this);
#endif
		}

#if !defined(ENABLE_FALLOUT_VR) || defined(ENABLE_FALLOUT_NG) || defined(ENABLE_FALLOUT_F4)
		/**
		 * ForcePauseGame with 1.10.984's argument (a_ignoreBlocks) and 1.11.x's (a_caller), read only while a menu-mode menu
		 * is open and PauseMenu isn't: a_ignoreBlocks opens PauseMenu where the game's own checks refuse it, unless MainMenu
		 * is open; a_caller names the caller (1.11.240 ignores it). 1.10.163 and VR read neither.
		 */
		void ForcePauseGame(bool a_ignoreBlocks, const char* a_caller = "MenuControls::ForcePauseGame")
		{
			using func_t = void (*)(MenuControls*, bool, const char*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1307560, 2249384) };  // VR: checked
			func(this, a_ignoreBlocks, a_caller);
		}
#endif

		// Ends what ForcePauseGame() began.
		void ForceResumeGame()
		{
			using func_t = decltype(&MenuControls::ForceResumeGame);
			static REL::Relocation<func_t> func{ REL::RelocationID(668856, 2249385) };  // VR: tested
			return func(this);
		}

		// Enables the handler (inputEventHandlingEnabled) and adds it behind the others, even if it is there already.
		void RegisterHandler(BSInputEventUser* a_handler)
		{
			using func_t = decltype(&MenuControls::RegisterHandler);
			static REL::Relocation<func_t> func{ REL::VariantID(827678, 2249387, 0x1323720) };  // VR: verified
			return func(this, a_handler);
		}

		void UnregisterHandler(BSInputEventUser* a_handler)
		{
			using func_t = decltype(&MenuControls::UnregisterHandler);
			static REL::Relocation<func_t> func{ REL::RelocationID(734727, 2249388) };  // VR: verified
			return func(this, a_handler);
		}

		bool QueueScreenshot() const
		{
			if (!screenshotHandler || screenshotHandler->screenshotQueued) {
				return false;
			}
			screenshotHandler->screenshotQueued = true;
			return true;
		}

		// members
		BSTArray<BSInputEventUser*> handlers;              // 18
		GFxConvertHandler*          convertHandler;        // 30
		DisconnectHandler*          disconnectHandler;     // 38
		ClickHandler*               clickHandler;          // 40
		QuickSaveLoadHandler*       quickSaveLoadHandler;  // 48
		MenuOpenHandler*            menuOpenHandler;       // 50
		ScreenshotHandler*          screenshotHandler;     // 58
		CameraZoomHandler*          cameraZoomHandler;     // 60
		PipboyHandler*              pipboyHandler;         // 68
	};
	static_assert(sizeof(MenuControls) == 0x70);
}
