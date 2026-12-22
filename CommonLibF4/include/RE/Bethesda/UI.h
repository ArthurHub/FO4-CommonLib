#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSInputEventReceiver.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTimer.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/Scaleform/GFx/GFx_Player.h"

namespace RE
{
	enum class UI_MESSAGE_TYPE;

	class MenuModeChangeEvent;
	class MenuModeCounterChangedEvent;
	class MenuOpenCloseEvent;
	class TutorialEvent;
	class UIMessage;

	struct UIMenuEntry
	{
	public:
		using Create_t = IMenu*(const UIMessage&);
		using StaticUpdate_t = void();

		// members
		Scaleform::Ptr<IMenu> menu;                     // 00
		Create_t*             create;                   // 08
		StaticUpdate_t*       staticUpdate{ nullptr };  // 10
	};
	static_assert(sizeof(UIMenuEntry) == 0x18);

	class __declspec(novtable) UI :
		public BSInputEventReceiver,                         // 000
		public BSTSingletonSDM<UI>,                          // 010
		public BSTEventSource<MenuOpenCloseEvent>,           // 018
		public BSTEventSource<MenuModeChangeEvent>,          // 070
		public BSTEventSource<MenuModeCounterChangedEvent>,  // 0C8
		public BSTEventSource<TutorialEvent>                 // 120
	{
	public:
		static constexpr auto RTTI{ RTTI::UI };
		static constexpr auto VTABLE{ VTABLE::UI };

		using Create_t = typename UIMenuEntry::Create_t;
		using StaticUpdate_t = typename UIMenuEntry::StaticUpdate_t;

		// add
		virtual ~UI() = default;  // 01

		/**
		 * Advances the open menus' movies, as the main loop does once a frame. Hook it rather than call it: a second
		 * call advances the menus twice.
		 */
		void AdvanceMenus()
		{
			using func_t = decltype(&UI::AdvanceMenus);
			static REL::Relocation<func_t> func{ REL::VariantID(910928, 2284755, 0x20CC210) };  // VR: checked
			return func(this);
		}

		/**
		 * Starts the UI's render pass: begins the Scaleform renderer's frame and readies the menus that render this
		 * frame (PreDisplay). The render loop calls it once a frame.
		 */
		void BeginRender()
		{
			using func_t = decltype(&UI::BeginRender);
			static REL::Relocation<func_t> func{ REL::VariantID(1056045, 2284756, 0x20CC490) };  // VR: checked
			return func(this);
		}

		[[nodiscard]] bool CustomRendererHasQuads(const BSFixedString& a_customRendererName)
		{
			using func_t = decltype(&UI::CustomRendererHasQuads);
			static REL::Relocation<func_t> func{ REL::VariantID(1401451, 2284757, 0x20CC510) };
			return func(this, a_customRendererName);
		}

		template <class T>
		[[nodiscard]] BSTEventSource<T>* GetEventSource()
		{
			return static_cast<RE::BSTEventSource<T>*>(this);
		}

		[[nodiscard]] static BSReadWriteLock& GetMenuMapRWLock()
		{
			static REL::Relocation<BSReadWriteLock*> menuMapRWLock{ REL::RelocationID(578487, 2707105) };
			return *menuMapRWLock;
		}

		[[nodiscard]] static UI* GetSingleton()
		{
			static REL::Relocation<UI**> singleton{ REL::RelocationID(548587, 2689028, 548587, 4796314) };  // VR: tested
			return *singleton;
		}

		[[nodiscard]] Scaleform::Ptr<IMenu> GetMenu(const BSFixedString& a_name) const
		{
			BSAutoReadLock l{ GetMenuMapRWLock() };
			const auto     it = menuMap.find(a_name);
			return it != menuMap.end() ? it->second.menu : nullptr;
		}

		template <class T>
		[[nodiscard]] Scaleform::Ptr<T> GetMenu() const  //
			requires(requires { T::MENU_NAME; })
		{
			const auto ptr = GetMenu(T::MENU_NAME);
			return Scaleform::Ptr{ static_cast<T*>(ptr.get()) };
		}

		[[nodiscard]] bool GetMenuOpen(const BSFixedString& a_name) const
		{
			const auto menu = GetMenu(a_name);
			return menu ? menu->OnStack() : false;
		}

		template <class T>
		[[nodiscard]] bool GetMenuOpen() const  //
			requires(requires { T::MENU_NAME; })
		{
			return GetMenuOpen(T::MENU_NAME);
		}

		/**
		 * Hands the queued UI messages to their menus: opens and closes menus, as the game does once a frame. Call it on
		 * the game's main thread only.
		 */
		void ProcessMessages()
		{
			using func_t = decltype(&UI::ProcessMessages);
			static REL::Relocation<func_t> func{ REL::RelocationID(239710, 2284754) };  // VR: tested
			return func(this);
		}

		void RefreshCursor()
		{
			using func_t = decltype(&UI::RefreshCursor);
			static REL::Relocation<func_t> func{ REL::VariantID(1436639, 2284772, 0x20CD070) };
			return func(this);
		}

		void RegisterMenu(const char* a_menu, Create_t* a_create, StaticUpdate_t* a_staticUpdate = nullptr)
		{
			using func_t = decltype(&UI::RegisterMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(1519575, 2284766) };
			return func(this, a_menu, a_create, a_staticUpdate);
		}

		template <class T>
		void RegisterSink(BSTEventSink<T>* a_sink)
		{
			GetEventSource<T>()->RegisterSink(a_sink);
		}

		void UpdateControllerType()
		{
			using func_t = decltype(&UI::UpdateControllerType);
			static REL::Relocation<func_t> func{ REL::RelocationID(175796, 2284768) };
			return func(this);
		}

		template <class T>
		void UnregisterSink(BSTEventSink<T>* a_sink)
		{
			GetEventSource<T>()->UnregisterSink(a_sink);
		}

		/**
		 * A member on the running game, as GetMember(&UI::menuSystemVisible). uiTimer is 0x10 larger on 1.11.x, so the members
		 * behind it, read directly, are 1.10.x's and VR's only.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T UI::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T UI::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// members, at 1.10.x's and VR's offsets
		BSTArray<BSFixedString>                releasedMovies;              // 178
		BSTArray<Scaleform::Ptr<IMenu>>        menuStack;                   // 190
		BSTHashMap<BSFixedString, UIMenuEntry> menuMap;                     // 1A8
		BSSpinLock                             processMessagesLock;         // 1D8
		std::uint32_t                          menuMode;                    // 1E0
		BSTAtomicValue<std::uint32_t>          itemMenuMode;                // 1E4
		BSTAtomicValue<std::uint32_t>          pauseMenuDisableCt;          // 1E8
		std::uint32_t                          freezeFrameMenuBG;           // 1EC
		std::uint32_t                          freezeFramePause;            // 1F0
		std::uint32_t                          savingDisabled;              // 1F4
		std::uint32_t                          disablesCompanion;           // 1F8
		std::uint32_t                          largeCacheRenderModeCount;   // 1FC
		std::uint32_t                          movementToDirectionalCount;  // 200
		BSTimer                                uiTimer;                     // 208
		bool                                   menuSystemVisible;           // 248
		bool                                   closingAllMenus;             // 249
		bool                                   freezeFrameScreenshotReady;  // 24A

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
			return offset + (REL::Module::IsAE() && offset >= 0x248 ? 0x10 : 0);
		}
	};
	static_assert(sizeof(UI) == 0x250);

	namespace UIUtils
	{
		inline void UpdateGamepadDependentButtonCodes(bool a_usingGamepad)
		{
			using func_t = decltype(&UpdateGamepadDependentButtonCodes);
			static REL::Relocation<func_t> func{ REL::RelocationID(190238, 2249714, 190238, 4483350) };
			return func(a_usingGamepad);
		}
	}
}
