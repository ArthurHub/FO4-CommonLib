#pragma once

#include "RE/Bethesda/BGSInventoryInterface.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTPoint.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSNote;
	class BGSTerminal;
	class TESBoundObject;
	class TESObjectREFR;

	struct BSAnimationGraphEvent;

	class IsPipboyActiveEvent :
		public BSTValueEvent<bool>  // 00
	{
	public:
	};
	static_assert(sizeof(IsPipboyActiveEvent) == 0x02);

	class PipboyRadioController
	{
	public:
		// members
		float chaseStation;  // 00
	};
	static_assert(sizeof(PipboyRadioController) == 0x04);

	class __declspec(novtable) PipboyManager :
		public BSTEventSink<BSAnimationGraphEvent>,  // 00
		public BSInputEventUser,                     // 08
		public BSTSingletonSDM<PipboyManager>        // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyManager };
		static constexpr auto VTABLE{ VTABLE::PipboyManager };

		enum class LOWER_REASON
		{
			kNone = 0,
			kBook = 1,
			kPerkGrid = 2,
			kInspect = 3
		};

		enum class PipboyScreenEffectTriggerType
		{
			kPipboyOpen = 0,
			kTabChange = 1,
			kCategoryChange = 2,
			kSmallTransition = 3,
			kMapChange = 4
		};

		virtual ~PipboyManager();  // 00

		// override
		virtual BSEventNotifyControl ProcessEvent(const BSAnimationGraphEvent& a_event, BSTEventSource<BSAnimationGraphEvent>* a_source) override;  // 01
		virtual bool                 ShouldHandleEvent(const InputEvent*) override;                                                                 // 02
		virtual void                 OnButtonEvent(const ButtonEvent*) override;                                                                    // 09
		virtual void                 OnMouseMoveEvent(const MouseMoveEvent*) override;                                                              // 07
		virtual void                 OnThumbstickEvent(const ThumbstickEvent*) override;                                                            // 05

		[[nodiscard]] static PipboyManager* GetSingleton()
		{
			static REL::Relocation<PipboyManager**> singleton{ REL::RelocationID(553234, 2691945, 553234, 4799238) };
			return *singleton;
		}

		void AddMenuToPipboy(IMenu& a_menu, const NiRect<float>& a_standVP, const NiRect<float>& a_powerVP)
		{
			using func_t = decltype(&PipboyManager::AddMenuToPipboy);
			static REL::Relocation<func_t> func{ REL::RelocationID(394568, 2225453) };
			return func(this, a_menu, a_standVP, a_powerVP);
		}

		void ClosedownPipboy()
		{
			using func_t = decltype(&PipboyManager::ClosedownPipboy);
			static REL::Relocation<func_t> func{ REL::RelocationID(731410, 2225480) };
			return func(this);
		}

		void DisablePipboyShader()
		{
			using func_t = decltype(&PipboyManager::DisablePipboyShader);
			static REL::Relocation<func_t> func{ REL::VariantID(662519, 2225485, 0xC35220) };  // VR: checked
			return func(this);
		}

		void EnablePipboyShader()
		{
			using func_t = decltype(&PipboyManager::EnablePipboyShader);
			static REL::Relocation<func_t> func{ REL::VariantID(157921, 2225484, 0xC34EC0) };  // VR: checked (VR inlines RefreshPipboyRenderSurface into it)
			return func(this);
		}

		void InitPipboy()
		{
			using func_t = decltype(&PipboyManager::InitPipboy);
			static REL::Relocation<func_t> func{ REL::RelocationID(1477369, 2225479) };
			return func(this);
		}

		void LowerPipboy(LOWER_REASON a_reason)
		{
			using func_t = decltype(&PipboyManager::LowerPipboy);
			static REL::Relocation<func_t> func{ REL::VariantID(1444875, 2225454, 0xC33450) };  // VR: checked
			return func(this, a_reason);
		}

		void OnPipboyCloseAnim()
		{
			using func_t = decltype(&PipboyManager::OnPipboyCloseAnim);
			static REL::Relocation<func_t> func{ REL::VariantID(1231000, 2225457, 0xC337A0) };  // VR: checked
			return func(this);
		}

		void OnPipboyCloseAnimFailed()
		{
			using func_t = decltype(&PipboyManager::OnPipboyCloseAnimFailed);
			static REL::Relocation<func_t> func{ REL::VariantID(1362084, 2225459, 0xC33B60) };
			return func(this);
		}

		void OnPipboyClosed()
		{
			using func_t = decltype(&PipboyManager::OnPipboyClosed);
			static REL::Relocation<func_t> func{ REL::RelocationID(592088, 2225458) };
			return func(this);
		}

		void OnPipboyOpenAnim()
		{
			using func_t = decltype(&PipboyManager::OnPipboyOpenAnim);
			static REL::Relocation<func_t> func{ REL::RelocationID(1500318, 2225448) };
			return func(this);
		}

		void OnPipboyOpenAnimFailed()
		{
			using func_t = decltype(&PipboyManager::OnPipboyOpenAnimFailed);
			static REL::Relocation<func_t> func{ REL::VariantID(702357, 2225449, 0xC33060) };
			return func(this);
		}

		void OnPipboyOpened()
		{
			using func_t = decltype(&PipboyManager::OnPipboyOpened);
			static REL::Relocation<func_t> func{ REL::RelocationID(1299608, 2225450) };
			return func(this);
		}

		void PlayItemAnimOnClose()
		{
			using func_t = decltype(&PipboyManager::PlayItemAnimOnClose);
			static REL::Relocation<func_t> func{ REL::RelocationID(377837, 2225461) };
			return func(this);
		}

		void PlayPipboyCloseAnim(bool a_noAnim)
		{
			using func_t = decltype(&PipboyManager::PlayPipboyCloseAnim);
			static REL::Relocation<func_t> func{ REL::RelocationID(273927, 2225456) };
			return func(this, a_noAnim);
		}

		void PlayPipboyGenericOpenAnim(const BSFixedString& a_menu, const BSFixedString& a_anim, bool a_noAnim)
		{
			using func_t = decltype(&PipboyManager::PlayPipboyGenericOpenAnim);
			static REL::Relocation<func_t> func{ REL::RelocationID(809076, 2225447) };
			return func(this, a_menu, a_anim, a_noAnim);
		}

		void PlayPipboyLoadHolotapeAnim(BGSNote* a_holotape, bool a_noAnim)
		{
			using func_t = decltype(&PipboyManager::PlayPipboyLoadHolotapeAnim);
			static REL::Relocation<func_t> func{ REL::RelocationID(477096, 2225446) };
			return func(this, a_holotape, a_noAnim);
		}
#ifdef ENABLE_FALLOUT_VR

		/**
		 * Fallout 4 VR only, no ID. Loads a terminal holotape, where PlayPipboyLoadHolotapeAnim sends one: on the Pip-Boy's
		 * screen when the game allows it there (power armor and two settings decide), otherwise as the terminal menu, which
		 * doesn't open at once: the Pip-Boy closes first, and a_terminal is kept until it has.
		 */
		void LoadTerminalHolotape(BGSTerminal* a_terminal)
		{
			using func_t = decltype(&PipboyManager::LoadTerminalHolotape);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xC33C60) };  // VR: verified
			return func(this, a_terminal);
		}
#endif

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		/**
		 * Opens the Pip-Boy at once with a menu in it (PipboyMenu::MENU_NAME), on the arm or projected as the settings say. The Pip-Boy's
		 * button and touch call it. Nothing while the player gets into or out of power armor. FO4VR only; the name is ours.
		 */
		void OpenPipboyVR(const BSFixedString& a_menuName)
		{
			using func_t = decltype(&PipboyManager::OpenPipboyVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xC32840) };  // VR: tested
			return func(this, a_menuName);
		}

		/**
		 * Closes the Pip-Boy OpenPipboyVR opened. FO4VR only; the name is ours.
		 */
		void ClosePipboyVR(const BSFixedString& a_menuName)
		{
			using func_t = decltype(&PipboyManager::ClosePipboyVR);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0xC32A20) };  // VR: tested
			return func(this, a_menuName);
		}
#endif

		void PlayPipboyOpenAnim(const RE::BSFixedString& a_menuName)
		{
			using func_t = decltype(&PipboyManager::PlayPipboyOpenAnim);
			static REL::Relocation<func_t> func{ REL::VariantID(663900, 2225444, 0xC32530) };  // VR: checked
			return func(this, a_menuName);
		}

		void PlayPipboyOpenTerminalAnim(BGSTerminal* a_terminal)
		{
			using func_t = decltype(&PipboyManager::PlayPipboyOpenTerminalAnim);
			static REL::Relocation<func_t> func{ REL::VariantID(743427, 2225445, 0xC32CD0) };  // VR: checked
			return func(this, a_terminal);
		}

		void ProcessLoweringReason()
		{
			using func_t = decltype(&PipboyManager::ProcessLoweringReason);
			static REL::Relocation<func_t> func{ REL::RelocationID(302903, 2225486) };
			return func(this);
		}

		bool QPipboyActive()
		{
			using func_t = decltype(&PipboyManager::QPipboyActive);
			static REL::Relocation<func_t> func{ REL::RelocationID(470886, 2225460) };
			return func(this);
		}

		void RaisePipboy()
		{
			using func_t = decltype(&PipboyManager::RaisePipboy);
			static REL::Relocation<func_t> func{ REL::VariantID(726763, 2225455, 0xC335A0) };  // VR: checked
			return func(this);
		}

		void RefreshPipboyRenderSurface()
		{
			using func_t = decltype(&PipboyManager::RefreshPipboyRenderSurface);
			static REL::Relocation<func_t> func{ REL::RelocationID(81339, 2225478) };  // VR: broken (inlined into EnablePipboyShader on VR; VR's other caller drops it)
			return func(this);
		}

		void StartAnimationGraphListening()
		{
			using func_t = decltype(&PipboyManager::StartAnimationGraphListening);
			static REL::Relocation<func_t> func{ REL::RelocationID(714713, 2225490) };
			return func(this);
		}

		void StopAnimationGraphListening()
		{
			using func_t = decltype(&PipboyManager::StopAnimationGraphListening);
			static REL::Relocation<func_t> func{ REL::RelocationID(621144, 2225491) };
			return func(this);
		}

		void UpdateCursorConstraint(bool a_enable)
		{
			using func_t = decltype(&PipboyManager::UpdateCursorConstraint);
			static REL::Relocation<func_t> func{ REL::VariantID(900802, 2225488, 0xC35430) };  // VR: checked
			return func(this, a_enable);
		}

		/**
		 * A strong burst of static on the Pip-Boy's screen. Nothing without the Pip-Boy's renderer.
		 */
		void TriggerLargeBurst()
		{
			using func_t = decltype(&PipboyManager::TriggerLargeBurst);
			static REL::Relocation<func_t> func{ REL::RelocationID(1159120, 2225472) };  // VR: tested
			return func(this);
		}

		/**
		 * A weak burst of static, as TriggerLargeBurst.
		 */
		void TriggerSmallBurst()
		{
			using func_t = decltype(&PipboyManager::TriggerSmallBurst);
			static REL::Relocation<func_t> func{ REL::RelocationID(627297, 2225473) };  // VR: tested
			return func(this);
		}

		/**
		 * A shudder of the Pip-Boy's picture. Nothing without the Pip-Boy's renderer.
		 */
		void TriggerShudder()
		{
			using func_t = decltype(&PipboyManager::TriggerShudder);
			static REL::Relocation<func_t> func{ REL::RelocationID(95048, 2225474) };  // VR: tested
			return func(this);
		}

		/**
		 * A roll of the Pip-Boy's picture. Nothing without the Pip-Boy's renderer.
		 */
		void TriggerVHold()
		{
			using func_t = decltype(&PipboyManager::TriggerVHold);
			static REL::Relocation<func_t> func{ REL::RelocationID(1145232, 2225475) };  // VR: verified
			return func(this);
		}

		/**
		 * Switches the Pip-Boy's 3D renderer on or off. The name is FO4-CommonLib's.
		 */
		void EnableRenderer(bool a_enable)
		{
			using func_t = decltype(&PipboyManager::EnableRenderer);
			static REL::Relocation<func_t> func{ REL::VariantID(309057, 2225468, 0xC34340) };  // VR: checked
			return func(this, a_enable);
		}

		/**
		 * A scan line that runs down the Pip-Boy's picture. Nothing without the Pip-Boy's renderer. The name is FO4-CommonLib's.
		 */
		void TriggerVScan()
		{
			using func_t = decltype(&PipboyManager::TriggerVScan);
			static REL::Relocation<func_t> func{ REL::VariantID(613441, 2225476, 0xC34720) };  // VR: checked
			return func(this);
		}

		/**
		 * A flicker of the Pip-Boy's picture. Nothing without the Pip-Boy's renderer. The name is FO4-CommonLib's.
		 */
		void TriggerFlicker()
		{
			using func_t = decltype(&PipboyManager::TriggerFlicker);
			static REL::Relocation<func_t> func{ REL::VariantID(347152, 2225477, 0xC34750) };  // VR: checked
			return func(this);
		}

		// members
		BSSoundHandle                            pipboyHumSound;          // 01C
		BSTPoint2<float>                         inputVector;             // 024
		BSTPoint2<float>                         newInput;                // 02C
		NiPointer<BSTriShape>                    debugModeGeom;           // 038
		Inventory3DManager                       inv3DModelManager;       // 040
		BGSNote*                                 holotapeToLoad;          // 180
		BGSTerminal*                             terminalToLoad;          // 188
		BSFixedString                            menuToOpen;              // 190
		BSFixedString                            openAnimEvent;           // 198
		BSFixedString                            closeAnimEvent;          // 1A0
		REX::EnumSet<LOWER_REASON, std::int32_t> loweringReason;          // 1A8
		PipboyRadioController                    radioController;         // 1AC
		TESBoundObject*                          itemAnimOnClose;         // 1B0
		ObjectRefHandle                          fastTravelLocation;      // 1B8
		InventoryInterface::Handle               inspectRequestItem;      // 1BC
		std::uint32_t                            inspectRequestStack;     // 1C0
		bool                                     pipboyExamineMode;       // 1C4
		bool                                     pipboyExamineDirtyFlag;  // 1C5
		bool                                     pipboyOpening;           // 1C6
		bool                                     pipboyClosing;           // 1C7
		BSTValueEventSource<IsPipboyActiveEvent> pipboyActive;            // 1C8
		bool                                     ignoreOpeningFlag;       // 1E0
		bool                                     autoSaveOnClose;         // 1E1
		bool                                     pipboyMenuCloseQueued;   // 1E2
		bool                                     pipboyRaising;           // 1E3
		bool                                     wasMotionBlurActive;     // 1E4
		bool                                     wasPipboyLightActive;    // 1E5
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	// VR's larger Inventory3DManager puts every member after it 0x10 higher. Read from Fallout4VR.exe:
	// PlayPipboyLoadHolotapeAnim 0xC32D50, PlayPipboyGenericOpenAnim 0xC32ED0, ProcessLoweringReason 0xC352C0,
	// OnPipboyClosed 0xC339B0, PlayItemAnimOnClose 0xC33DD0, QPipboyActive 0xC33D60, InitPipboy 0xC34780 (saves
	// wasMotionBlurActive and IsPipboyLightOn() into wasPipboyLightActive, then hides the light when it's set).
	static_assert(offsetof(PipboyManager, holotapeToLoad) == 0x190);
	static_assert(offsetof(PipboyManager, closeAnimEvent) == 0x1B0);
	static_assert(offsetof(PipboyManager, loweringReason) == 0x1B8);
	static_assert(offsetof(PipboyManager, itemAnimOnClose) == 0x1C0);
	static_assert(offsetof(PipboyManager, fastTravelLocation) == 0x1C8);
	static_assert(offsetof(PipboyManager, pipboyOpening) == 0x1D6);
	static_assert(offsetof(PipboyManager, pipboyActive) == 0x1D8);
	static_assert(offsetof(PipboyManager, autoSaveOnClose) == 0x1F1);
	static_assert(offsetof(PipboyManager, wasMotionBlurActive) == 0x1F4);
	static_assert(offsetof(PipboyManager, wasPipboyLightActive) == 0x1F5);
	static_assert(sizeof(PipboyManager) == 0x200);
#else
	static_assert(sizeof(PipboyManager) == 0x1F0);
#endif
}
