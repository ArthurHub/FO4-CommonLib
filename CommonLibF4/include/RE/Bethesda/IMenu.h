#pragma once

#include "RE/Bethesda/Atomic.h"
#include "RE/Bethesda/BGSCreatedObjectManager.h"
#include "RE/Bethesda/BGSInventoryInterface.h"
#include "RE/Bethesda/BGSInventoryItem.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSInputEventReceiver.h"
#include "RE/Bethesda/BSInputEventSingleUser.h"
#include "RE/Bethesda/BSInputEventUser.h"
#include "RE/Bethesda/BSModelDB.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSResource.h"
#include "RE/Bethesda/BSSoundHandle.h"
#include "RE/Bethesda/BSStorage.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTInterpolator.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTOptional.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/BSTimer.h"
#include "RE/Bethesda/Events.h"
#include "RE/Bethesda/GamePlayFormulas.h"
#include "RE/Bethesda/HUDMenuUtils.h"
#include "RE/Bethesda/ImageSpaceData.h"
#include "RE/Bethesda/InventoryUserUIUtils.h"
#include "RE/Bethesda/MessageMenuManager.h"
#include "RE/Bethesda/SWFToCodeFunctionHandler.h"
#include "RE/Bethesda/SendHUDMessage.h"
#include "RE/Bethesda/Settings.h"
#include "RE/Bethesda/TESForms.h"
#include "RE/Bethesda/TESObjectREFRs.h"
#include "RE/Bethesda/UIMessage.h"
#include "RE/Bethesda/UIShaderFXInfo.h"
#include "RE/Bethesda/UserEvents.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiQuaternion.h"
#include "RE/NetImmerse/NiRect.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTexture.h"

namespace RE
{
	class BSGeometry;

	class BGSConstructibleObject;
	class IFadeDoneCallback;
	class IPromptMenuRequest;

	class PipboyObject;
	class NiCamera;
	class NiNode;

	class TESObjectBOOK;

	// What the container menu was opened for. The quick container passes 1, 6 and 8 too; what they are isn't known.
	enum class ContainerMenuMode
	{
		kLoot = 0,
		kPickpocket = 2,
		kTeammate = 3,
		kPowerArmor = 4,
	};

	// How a menu's list marks an item.
	enum class EQUIP_TYPE
	{
		kNone = 0,
		kEquipped = 1,
		kLeftHandEquip = 2,
		kRightHandEquip = 3,
		kBothHandEquip = 4,
		kWillEquipAgain = 5  // armor with BGSInventoryItem::Stack::Flag::kInvShouldEquip
	};

	namespace Workshop
	{
		struct BuildableAreaEvent;
		struct PlacementStatusEvent;
	}

	class BGSTerminal;
	class BSInputEnableLayer;

	namespace Scaleform::GFx
	{
		class DisplayObject;
	}

	class BSGFxFunctionBase;
	class BSGFxShaderFXTarget;
	class ExamineMenu;
	class ExtraDataList;
	class HUDComponentBase;
	class MenuOpenCloseEvent;
	class MessageBoxData;
	class NiAVObject;
	class NiControllerManager;
	class NiControllerSequence;
	class NiTexture;
	class TESBoundObject;
	class TESForm;
	class TESObjectREFR;
	class UserEventEnabledEvent;
	class UsesBSGFXFunctionHandler;
	class WorkshopMenuGeometry;

	struct IdleInputEvent;
	struct InvInterfaceStateChangeEvent;
	struct LoadedInventoryModel;
	struct ProcessObjectsLocal;
	struct PickRefUpdateEvent;
	struct PrimaryPickRefUpdateEvent;
	struct PipboyValueChangedEvent;
	struct QueueSurvivalBumpDownMessage;
	struct RequestHUDModesEvent;
	struct RevertPlayerCharacterEvent;
	struct SaveLoadMessageTypeEvent;
	struct UIAdvanceMenusFunctionCompleteEvent;
	struct UIHUDOpacityUpdateEvent;

	enum class HUDColorTypes
	{
		kNoColorMultiplier = 0,
		kMenuNoColorBackground = 1,
		kGameplayHUDColor = 2,
		kPlayerSetColor = 3,
		kPowerArmorColorOnly = 4,
		kWarningColor = 5,
		kAltWarningColor = 6,
		kCustomColor = 7
	};

	enum class MENU_RENDER_CONTEXT : std::int32_t
	{
		kMenuDelete,
		kPreDisplay,
		kRenderScreenspace,
		kRenderCopyQuads,
		kRenderImagespace,
		kEnsureDisplayMenuCalled,
		kPostDisplay
	};

	enum class PIPBOY_PAGES : std::uint32_t
	{
		kStat,
		kInv,
		kData,
		kMap,
		kRadio
	};

	enum class UI_DEPTH_PRIORITY
	{
		kUndefined,
		k3DUnderHUD,  // WorkshopMenu3D
		kBook,        // BookMenu
		kScope,       // ScopeMenu
		kSWFLoader,
		kHUD,
		kStandard,         // PipboyMenu, PowerArmorRenderer, HUDRainRenderer, LockpickingMenu3D
		kStandard3DModel,  // Container3D, WorkbenchItem3D
		kPipboy,
		kTerminal,
		kGameMessage,
		kPauseMenu,
		kLoadingFader,
		kLoading3DModel,  // BackgroundScreenModel
		kLoadingMenu,
		kMessage,
		kButtonBarMenu,  // FlatScreenModel, HUDScreenModel
		kButtonBarSupressingMenu,
		kDebug,
		kConsole,
		kCursor
	};

	enum class UI_MENU_FLAGS : std::uint32_t
	{
		kPausesGame = 1 << 0,
		kAlwaysOpen = 1 << 1,
		kUsesCursor = 1 << 2,
		kUsesMenuContext = 1 << 3,
		kModal = 1 << 4,
		kFreezeFrameBackground = 1 << 5,
		kOnStack = 1 << 6,
		kDisablePauseMenu = 1 << 7,
		kRequiresUpdate = 1 << 8,
		kTopmostRenderedMenu = 1 << 9,
		kUpdateUsesCursor = 1 << 10,
		kAllowSaving = 1 << 11,
		kRendersOffscreenTargets = 1 << 12,
		kInventoryItemMenu = 1 << 13,
		kDontHideCursorWhenTopmost = 1 << 14,
		kCustomRendering = 1 << 15,
		kAssignCursorToRenderer = 1 << 16,
		kApplicationMenu = 1 << 17,
		kHasButtonBar = 1 << 18,
		kIsTopButtonBar = 1 << 19,
		kAdvancesUnderPauseMenu = 1 << 20,
		kRendersUnderPauseMenu = 1 << 21,
		kUsesBlurredBackground = 1 << 22,
		kCompanionAppAllowed = 1 << 23,
		kFreezeFramePause = 1 << 24,
		kSkipRenderDuringFreezeFrameScreenshot = 1 << 25,
		kLargeScaleformRenderCacheMode = 1 << 26,
		kUsesMovementToDirection = 1 << 27
	};

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: an interface surface that stands in the world as a model, the base of FlatScreenModel. Its added virtual
	 * functions' arguments aren't mapped.
	 */
	class __declspec(novtable) WSUIModel :
		public BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>,  // 00
		public BSTEventSink<UIHUDOpacityUpdateEvent>               // 08
	{
	public:
		// add
		virtual void Unk_02() = 0;  // 02
		virtual void Unk_03();      // 03
		virtual void Unk_04();      // 04

		// members
		NiPointer<NiAVObject> model;               // 10
		bool                  unk18;               // 18
		bool                  unk19;               // 19
		BSFixedString         unk20;               // 20
		BSFixedString         customRendererName;  // 28
	};
	static_assert(sizeof(WSUIModel) == 0x30);
#endif

	class __declspec(novtable) FlatScreenModel :
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		public WSUIModel,                        // 00
		public BSTSingletonSDM<FlatScreenModel>  // 30
#else
		public BSTEventSink<UIAdvanceMenusFunctionCompleteEvent>,  // 00
		public BSTSingletonSDM<FlatScreenModel>                    // 08
#endif
	{
	public:
		static constexpr auto RTTI{ RTTI::FlatScreenModel };
		static constexpr auto VTABLE{ VTABLE::FlatScreenModel };

		[[nodiscard]] static FlatScreenModel* GetSingleton()
		{
			static REL::Relocation<FlatScreenModel**> singleton{ REL::VariantID(847741, 2694427, 0x5AC0EB0, 4801718) };  // VR: tested
			return *singleton;
		}

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		void* unk38;  // 38
	};
	static_assert(sizeof(FlatScreenModel) == 0x40);
#else
		BSFixedString customRendererName;                          // 10
		void*         model;                                       // 18 - TODO
	};
	static_assert(sizeof(FlatScreenModel) == 0x20);
#endif

	class __declspec(novtable) GameUIModel :
		public BSTSingletonSDM<GameUIModel>,                   // 28
		public BSTEventSink<ColorUpdateEvent>,                 // 00 CHANGED: was BSTEventSink<ApplyColorUpdateEvent>
		public BSTEventSink<RevertPlayerCharacterEvent>,       // 08
		public BSTEventSink<DoBeforeNewOrLoadCompletedEvent>,  // 10
		public BSTEventSink<SaveLoadMessageTypeEvent>,         // 18
		public BSTEventSink<QueueSurvivalBumpDownMessage>      // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::GameUIModel };
		static constexpr auto VTABLE{ VTABLE::GameUIModel };

		[[nodiscard]] static GameUIModel* GetSingleton()
		{
			static REL::Relocation<GameUIModel**> singleton{ REL::RelocationID(17419, 2695523, 17419, 4802814) };
			return *singleton;
		}

		// Passes the HUD's colors (HUDMenuUtils::GetGameplayHUDColor and the others) on to the shaders and the movies.
		void SetGameColors()
		{
			using func_t = decltype(&GameUIModel::SetGameColors);
			static REL::Relocation<func_t> func{ REL::RelocationID(523665, 2220911) };  // VR: tested
			return func(this);
		}

		void UpdateDataModels()
		{
			using func_t = decltype(&GameUIModel::UpdateDataModels);
			static REL::Relocation<func_t> func{ REL::VariantID(1269653, 2220905, 0xA54B70) };
			return func(this);
		}

		// members
		BSTValueEventSource<SaveLoadMessageStringEvent> messageString;          // 30 - what the HUD shows about a save or load
		BSTValueEventSink<FaderMenuDisplayState>        faderState;             // 58
		BSTOptional<std::uint32_t>                      messageType;            // 80 - the save or load that goes on
		CountdownTimer                                  messageTimer;           // 88
		std::int32_t                                    survivalBumpDownDelay;  // A0 - updates until the message about survival mode's end
	};
	static_assert(sizeof(GameUIModel) == 0xA8);

	class IMenu :
		public SWFToCodeFunctionHandler,  // 00
		public BSInputEventUser           // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::IMenu };
		static constexpr auto VTABLE{ VTABLE::IMenu };

		using SWFToCodeFunctionHandler::operator new;
		using SWFToCodeFunctionHandler::operator delete;

		// NOLINTNEXTLINE(modernize-use-override)
		virtual ~IMenu()  // 00
		{
			if (uiMovie) {
				const auto id = Scaleform::GetCurrentThreadId();
				uiMovie->SetCaptureThread(id);

				const auto heap = uiMovie->GetHeap();
				if (heap) {
					heap->AssignToCurrentThread();
				}
			}
		}

		// override (BSInputEventUser)
		bool ShouldHandleEvent(const InputEvent* a_event) override  // 01
		{
			using func_t = decltype(&IMenu::ShouldHandleEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(1241790, 2287392) };
			return func(this, a_event);
		}

		void OnButtonEvent(const ButtonEvent* a_event) override  // 08
		{
			if (menuObj.IsObject()) {
				auto strUserEvent = a_event->QUserEvent();
				if (a_event->disabled && CanHandleWhenDisabled(a_event)) {
					strUserEvent = a_event->QRawUserEvent();
				}

				if (inputEventHandlingEnabled && menuObj.HasMember("ProcessUserEvent")) {
					Scaleform::GFx::Value args[2];
					args[0] = strUserEvent.c_str();
					args[1] = a_event->QJustPressed();
					menuObj.Invoke("ProcessUserEvent", nullptr, args, 2);
				}
			}
		}

		// add
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message)  // 03
		{
			switch (*a_message.type) {
			case UI_MESSAGE_TYPE::kShow:
			case UI_MESSAGE_TYPE::kHide:
				return UI_MESSAGE_RESULTS::kHandled;
			case UI_MESSAGE_TYPE::kScaleformEvent:
				return ProcessScaleformEvent(uiMovie.get(), a_message.QData());
			case UI_MESSAGE_TYPE::kUpdateController:
				RefreshPlatform();
				return UI_MESSAGE_RESULTS::kPassOn;
			default:
				return UI_MESSAGE_RESULTS::kPassOn;
			}
		}

		virtual void AdvanceMovie(float a_timeDelta, [[maybe_unused]] std::uint64_t a_time)  // 04
		{
			if (uiMovie) {
				DoAdvanceMovie(a_timeDelta);
				hasDoneFirstAdvanceMovie = true;
			}
		}

		virtual void PreDisplay() { return; }   // 05
		virtual void PostDisplay() { return; }  // 06

		virtual bool PassesRenderConditionText(MENU_RENDER_CONTEXT a_reason, const BSFixedString& a_customRendererName) const  // 07
		{
			using func_t = decltype(&IMenu::PassesRenderConditionText);
			static REL::Relocation<func_t> func{ REL::RelocationID(937304, 2287379) };
			return func(this, a_reason, a_customRendererName);
		}

		virtual void SetIsTopButtonBar([[maybe_unused]] bool a_isTopButtonBar) { return; }  // 08

		virtual void OnMenuStackChanged(const BSFixedString& a_topMenuName, bool a_passesTopMenuTest)  // 09
		{
			const bool topMenuTest = a_passesTopMenuTest || (a_topMenuName == "PauseMenu"sv && RendersUnderPauseMenu());
			if (passesTopMenuTest != topMenuTest) {
				passesTopMenuTest = topMenuTest;
				OnMenuDisplayStateChanged();
			}
		}

		virtual void OnMenuDisplayStateChanged() { return; }  // 0A

		virtual void OnAddedToMenuStack()  // 0B
		{
			menuFlags.set(UI_MENU_FLAGS::kOnStack);
			OnMenuDisplayStateChanged();
		}

		virtual void OnRemovedFromMenuStack()  // 0C
		{
			menuFlags.reset(UI_MENU_FLAGS::kOnStack);
			OnMenuDisplayStateChanged();
		}

		virtual bool CanAdvanceMovie(bool a_pauseMenuShowing)  // 0D
		{
			return !a_pauseMenuShowing || depthPriority.get() > UI_DEPTH_PRIORITY::kGameMessage || AdvancesUnderPauseMenu();
		}

		virtual bool CanHandleWhenDisabled([[maybe_unused]] const ButtonEvent* a_event) { return false; }                      // 0E
		virtual bool OnButtonEventRelease([[maybe_unused]] const BSFixedString& a_eventName) { return false; }                 // 0F
		virtual bool CacheShaderFXQuadsForRenderer_Impl() { return false; }                                                    // 10
		virtual void TransferCachedShaderFXQuadsForRenderer([[maybe_unused]] const BSFixedString& a_rendererName) { return; }  // 11
		virtual void SetViewportRect([[maybe_unused]] const NiRect<float>& a_viewportRect) { return; }                         // 12

		[[nodiscard]] bool AdvancesUnderPauseMenu() const noexcept { return menuFlags.all(UI_MENU_FLAGS::kAdvancesUnderPauseMenu); }
		[[nodiscard]] bool AssignsCursorToRenderer() const noexcept { return menuFlags.all(UI_MENU_FLAGS::kAssignCursorToRenderer); }

		void DoAdvanceMovie(float a_timeDelta)
		{
			++advanceWithoutRenderCount;
			uiMovie->Advance(a_timeDelta);
		}

		/**
		 * Captures the movie's latest frame for the Scaleform renderer and draws it when a_draw is set and the menu
		 * system is visible. The UI's render pass calls it, between BSScaleformRenderer::BeginScene and EndScene.
		 */
		void DisplayMenu(bool a_draw)
		{
			using func_t = decltype(&IMenu::DisplayMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(218939, 2287380) };  // VR: checked
			return func(this, a_draw);
		}

		void OnSetSafeRect()
		{
			using func_t = decltype(&IMenu::OnSetSafeRect);
			static REL::Relocation<func_t> func{ REL::RelocationID(964859, 2287375) };
			return func(this);
		}

		[[nodiscard]] bool OnStack() const noexcept { return menuFlags.all(UI_MENU_FLAGS::kOnStack); }

		UI_MESSAGE_RESULTS ProcessScaleformEvent(Scaleform::GFx::Movie* a_movie, const IUIMessageData* a_data)
		{
			using func_t = decltype(&IMenu::ProcessScaleformEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(150211, 2287395, 0x21998A0) };
			return func(this, a_movie, a_data);
		}

		void RefreshPlatform()
		{
			using func_t = decltype(&IMenu::RefreshPlatform);
			static REL::Relocation<func_t> func{ REL::RelocationID(1071829, 2287374) };
			return func(this);
		}

		[[nodiscard]] bool RendersUnderPauseMenu() const noexcept { return menuFlags.all(UI_MENU_FLAGS::kRendersUnderPauseMenu); }

		[[nodiscard]] constexpr bool IsMenuDisplayEnabled() const noexcept { return passesTopMenuTest && menuCanBeVisible; }

		/**
		 * Makes the calling thread the one that captures the movie's frames (Movie::SetCaptureThread).
		 */
		void SetCaptureThreadID()
		{
			using func_t = decltype(&IMenu::SetCaptureThreadID);
			static REL::Relocation<func_t> func{ REL::RelocationID(1469556, 2287378) };  // VR: tested
			return func(this);
		}

		/**
		 * Sets whether the menu may be shown; a change calls OnMenuDisplayStateChanged.
		 */
		void SetMenuCanBeVisible(bool a_canBeVisible)
		{
			using func_t = decltype(&IMenu::SetMenuCanBeVisible);
			static REL::Relocation<func_t> func{ REL::RelocationID(1507913, 2287390) };  // VR: tested
			return func(this, a_canBeVisible);
		}

		void SetMenuCodeObject(Scaleform::GFx::Movie& a_movie, stl::zstring a_menuObjPath)
		{
			a_movie.GetVariable(std::addressof(menuObj), a_menuObjPath.data());
			RegisterCodeObject(a_movie, menuObj);
		}

		void UpdateFlag(UI_MENU_FLAGS a_flag, bool a_set) noexcept
		{
			if (a_set) {
				menuFlags.set(a_flag);
			} else {
				menuFlags.reset(a_flag);
			}
		}

		/**
		 * Caches the menu's shader-FX quads for its custom renderer (CacheShaderFXQuadsForRenderer_Impl) and keeps
		 * whether it has any in hasQuadsForCumstomRenderer, as the engine's function does.
		 */
		void CacheShaderFXQuadsForRenderer()
		{
			hasQuadsForCumstomRenderer = CacheShaderFXQuadsForRenderer_Impl();
		}

		/**
		 * Unregisters menuObj as the menu's code object (UnregisterCodeObject) and releases it: menuObj is undefined
		 * after, and the movie's code can't call the menu any more. The engine never calls it: IMenu's destructor
		 * only releases menuObj, without unregistering it.
		 */
		void ReleaseMenuCodeObject()
		{
			using func_t = decltype(&IMenu::ReleaseMenuCodeObject);
			static REL::Relocation<func_t> func{ REL::VariantID(857853, 2287377, 0x2199110) };  // VR: tested
			return func(this);
		}

		/**
		 * Asks the movie to stop rendering, without waiting (Movie::ShutdownRendering(false)); nothing without a movie.
		 */
		void ShutdownRendering()
		{
			if (uiMovie) {
				uiMovie->ShutdownRendering(false);
			}
		}

		/**
		 * Whether the movie's rendering has stopped (Movie::IsShutdownRenderingComplete); true without a movie.
		 */
		[[nodiscard]] bool IsShutdownRenderingComplete() const
		{
			return uiMovie ? uiMovie->IsShutdownRenderingComplete() : true;
		}

		[[nodiscard]] bool UsesCursor() const noexcept { return menuFlags.all(UI_MENU_FLAGS::kUsesCursor); }

		// members
		Scaleform::GFx::Value                      menuObj;                              // 20
		Scaleform::Ptr<Scaleform::GFx::Movie>      uiMovie;                              // 40
		BSFixedString                              customRendererName;                   // 48
		BSFixedString                              menuName;                             // 50
		REX::EnumSet<UI_MENU_FLAGS, std::uint32_t> menuFlags;                            // 58
		BSTAtomicValue<std::uint32_t>              advanceWithoutRenderCount{ 0 };       // 5C
		bool                                       passesTopMenuTest{ true };            // 60
		bool                                       menuCanBeVisible{ true };             // 61
		bool                                       hasQuadsForCumstomRenderer{ false };  // 62
		bool                                       hasDoneFirstAdvanceMovie{ false };    // 63
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool unk64{ true };  // VR 64
#endif
		REX::EnumSet<UI_DEPTH_PRIORITY, std::uint8_t>            depthPriority{ UI_DEPTH_PRIORITY::kStandard };        // 64, VR 65
		REX::EnumSet<UserEvents::INPUT_CONTEXT_ID, std::int32_t> inputContext{ UserEvents::INPUT_CONTEXT_ID::kNone };  // 68
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(IMenu, depthPriority) == 0x65);
#endif
	static_assert(sizeof(IMenu) == 0x70);

	class HUDModeType
	{
	public:
		HUDModeType(const char* a_modeString) :
			modeString(a_modeString)
		{}

		// members
		BSFixedString modeString;  // 0
	};
	static_assert(sizeof(HUDModeType) == 0x8);

	class __declspec(novtable) BSGFxFunctionHandler :
		public Scaleform::GFx::FunctionHandler  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGFxFunctionHandler };
		static constexpr auto VTABLE{ VTABLE::BSGFxFunctionHandler };

		virtual ~BSGFxFunctionHandler();  // 00

		// override
		virtual void Call(const Scaleform::GFx::FunctionHandler::Params&) override;  // 01

		// members
		Scaleform::GFx::Value flashTarget;                 // 10
		Scaleform::GFx::Value originalFunctionDefinition;  // 30
		BSFixedStringCS       funcName;                    // 50
		BSGFxFunctionBase*    owner;                       // 58
	};
	static_assert(sizeof(BSGFxFunctionHandler) == 0x60);

	class __declspec(novtable) BSGFxFunctionBase
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGFxFunctionBase };
		static constexpr auto VTABLE{ VTABLE::BSGFxFunctionBase };

		virtual ~BSGFxFunctionBase();  // 00

		// add
		virtual void CallFlashFunction(const Scaleform::GFx::FunctionHandler::Params&) = 0;

		// members
		Scaleform::Ptr<BSGFxFunctionHandler> handler;   // 08
		BSFixedStringCS                      funcName;  // 10
		UsesBSGFXFunctionHandler*            owner;     // 18
	};
	static_assert(sizeof(BSGFxFunctionBase) == 0x20);

	class UsesBSGFXFunctionHandler
	{
	public:
		static constexpr auto RTTI{ RTTI::UsesBSGFXFunctionHandler };

		// members
		BSTArray<msvc::unique_ptr<BSGFxFunctionBase>> functions;  // 00
	};
	static_assert(sizeof(UsesBSGFXFunctionHandler) == 0x18);

	class BSGFxObject :
		public Scaleform::GFx::Value,    // 00
		public UsesBSGFXFunctionHandler  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGFxObject };

		BSGFxObject(const Scaleform::GFx::Value& a_flashObject) :
			Scaleform::GFx::Value(a_flashObject)
		{}

		BSGFxObject(const Scaleform::GFx::Value& a_flashObject, const char* a_relativePathToMember)
		{
			AcquireFlashObjectByMemberName(a_flashObject, a_relativePathToMember);
		}

		BSGFxObject(const Scaleform::GFx::Movie& a_parentMovie, const char* a_pathToObject)
		{
			AcquireFlashObjectByPath(a_parentMovie, a_pathToObject);
		}

		Scaleform::GFx::Value* AcquireFlashObjectByMemberName(const Scaleform::GFx::Value& a_flashObject, const char* a_relativePathToMember)
		{
			using func_t = decltype(&BSGFxObject::AcquireFlashObjectByMemberName);
			static REL::Relocation<func_t> func{ REL::RelocationID(1172680, 2287014) };
			return func(this, a_flashObject, a_relativePathToMember);
		}

		Scaleform::GFx::Value* AcquireFlashObjectByPath(const Scaleform::GFx::Movie& a_parentMovie, const char* a_absolutePathToMember)
		{
			using func_t = decltype(&BSGFxObject::AcquireFlashObjectByPath);
			static REL::Relocation<func_t> func{ REL::VariantID(1065592, 2287015, 0x217B3A0) };
			return func(this, a_parentMovie, a_absolutePathToMember);
		}

		/**
		 * The member a_name as a bool.
		 */
		[[nodiscard]] bool GetMemberBool(const char* a_name) const
		{
			using func_t = decltype(&BSGFxObject::GetMemberBool);
			static REL::Relocation<func_t> func{ REL::RelocationID(443200, 2287003) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * The member a_name as a float: an Int, UInt or Number is converted; another type gives no meaningful value.
		 */
		[[nodiscard]] float GetMemberFloat(const char* a_name) const
		{
			using func_t = decltype(&BSGFxObject::GetMemberFloat);
			static REL::Relocation<func_t> func{ REL::RelocationID(1480326, 2287006) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * The member a_name as an int: a Number is truncated, an Int or UInt taken as it is.
		 */
		[[nodiscard]] std::int32_t GetMemberInt(const char* a_name) const
		{
			using func_t = decltype(&BSGFxObject::GetMemberInt);
			static REL::Relocation<func_t> func{ REL::RelocationID(350031, 2287004) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * The text of the string member a_name, valid while the member keeps that string. Meaningless for a member of
		 * another type.
		 */
		[[nodiscard]] const char* GetMemberString(const char* a_name) const
		{
			using func_t = decltype(&BSGFxObject::GetMemberString);
			static REL::Relocation<func_t> func{ REL::RelocationID(536907, 2287002) };  // VR: tested
			return func(this, a_name);
		}

		/**
		 * The member a_name as a uint: a Number is truncated, an Int or UInt taken as it is.
		 */
		[[nodiscard]] std::uint32_t GetMemberUInt(const char* a_name) const
		{
			using func_t = decltype(&BSGFxObject::GetMemberUInt);
			static REL::Relocation<func_t> func{ REL::RelocationID(696075, 2287005) };  // VR: tested
			return func(this, a_name);
		}

		void SetMemberBool(const char* a_name, bool a_value)
		{
			using func_t = decltype(&BSGFxObject::SetMemberBool);
			static REL::Relocation<func_t> func{ REL::RelocationID(1027273, 2287008) };  // VR: tested
			return func(this, a_name, a_value);
		}

		/**
		 * Sets the member a_name to a Number of a_value.
		 */
		void SetMemberFloat(const char* a_name, float a_value)
		{
			using func_t = decltype(&BSGFxObject::SetMemberFloat);
			static REL::Relocation<func_t> func{ REL::RelocationID(747945, 2287011) };  // VR: tested
			return func(this, a_name, a_value);
		}

		/**
		 * Sets the member a_name to an Int of a_value.
		 */
		void SetMemberInt(const char* a_name, std::int32_t a_value)
		{
			using func_t = decltype(&BSGFxObject::SetMemberInt);
			static REL::Relocation<func_t> func{ REL::RelocationID(934153, 2287009) };  // VR: tested
			return func(this, a_name, a_value);
		}

		/**
		 * Sets the member a_name to a string of a_value: Scaleform keeps a copy.
		 */
		void SetMemberString(const char* a_name, const char* a_value)
		{
			using func_t = decltype(&BSGFxObject::SetMemberString);
			static REL::Relocation<func_t> func{ REL::RelocationID(1120588, 2287007) };  // VR: tested
			return func(this, a_name, a_value);
		}

		void SetMemberUInt(const char* a_name, std::uint32_t a_value)
		{
			using func_t = decltype(&BSGFxObject::SetMemberUInt);
			static REL::Relocation<func_t> func{ REL::RelocationID(840966, 2287010) };  // VR: verified
			return func(this, a_name, a_value);
		}

		/**
		 * Element a_index of an array value; for another object, its member named by the index in decimal ("3").
		 * Undefined when there is none.
		 */
		[[nodiscard]] Scaleform::GFx::Value GetElement(std::uint32_t a_index) const
		{
			using func_t = Scaleform::GFx::Value* (*)(const BSGFxObject*, Scaleform::GFx::Value*, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1093177, 2287012) };  // VR: tested
			Scaleform::GFx::Value          result;
			func(this, std::addressof(result), a_index);
			return result;
		}
	};
	static_assert(sizeof(BSGFxObject) == 0x38);

	class BSGFxDisplayObject :
		public BSGFxObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGFxDisplayObject };
		static constexpr auto VTABLE{ VTABLE::BSGFxDisplayObject };

		struct InitialDisplayState
		{
		public:
			// members
			float originalWidth;   // 00
			float originalHeight;  // 04
		};
		static_assert(sizeof(InitialDisplayState) == 0x08);

		BSGFxDisplayObject(const Scaleform::GFx::Value& a_flashObject) :
			BSGFxObject(a_flashObject)
		{
			ctor_shared();
		}

		BSGFxDisplayObject(const Scaleform::GFx::Value& a_flashObject, const char* a_relativePathToMember) :
			BSGFxObject(a_flashObject, a_relativePathToMember)
		{
			ctor_shared();
		}

		BSGFxDisplayObject(const Scaleform::GFx::Movie& a_parentMovie, const char* a_pathToObject) :
			BSGFxObject(a_parentMovie, a_pathToObject)
		{
			ctor_shared();
		}

		virtual ~BSGFxDisplayObject()
		{
			if (parentDisplayObject) {
				parentDisplayObject->RemoveChild(*this);
			}
		}

		void RemoveChild(const BSGFxDisplayObject& a_child) const
		{
			Scaleform::GFx::Value self{ *this };
			self.Invoke("removeChild", nullptr, &a_child, 1);
		}

		/**
		 * This object's bounds in pixels in the coordinate space of its member a_targetSpace, as AS3's getBounds of that
		 * member ("parent", "root"). a_targetSpace must name another display object: for this object itself, or a
		 * missing member, the engine transforms by a matrix it never set.
		 */
		[[nodiscard]] NiRect<float> GetBounds(const char* a_targetSpace) const
		{
			using func_t = decltype(&BSGFxDisplayObject::GetBounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(1533653, 2287334) };  // VR: tested
			return func(this, a_targetSpace);
		}

		/**
		 * The alpha the object is drawn with: its own alpha multiplier times every parent's up the display list.
		 */
		[[nodiscard]] float GetBlendedAlpha() const
		{
			using func_t = decltype(&BSGFxDisplayObject::GetBlendedAlpha);
			static REL::Relocation<func_t> func{ REL::RelocationID(521513, 2287337) };  // VR: tested
			return func(this);
		}

		/**
		* The GFx display object behind this object's Flash value (the value's object data, then its display object
		* pointer); CL declares the class only forward.
		*/
		[[nodiscard]] Scaleform::GFx::DisplayObject* GetDisplayObject() const
		{
			using func_t = decltype(&BSGFxDisplayObject::GetDisplayObject);
			static REL::Relocation<func_t> func{ REL::RelocationID(348565, 2287335) };  // VR: tested
			return func(this);
		}

		// members
		const BSGFxDisplayObject* parentDisplayObject{ nullptr };  // 40
		InitialDisplayState       initialState;                    // 48

	private:
		void ctor_shared()
		{
			if (HasMember("height")) {
				Scaleform::GFx::Value height;
				if (GetMember("height", &height)) {
					if (height.IsNumber()) {
						initialState.originalHeight = static_cast<float>(height.GetNumber());
					}
				}
			}

			if (HasMember("width")) {
				Scaleform::GFx::Value width;
				if (GetMember("width", &width)) {
					if (width.IsNumber()) {
						initialState.originalWidth = static_cast<float>(width.GetNumber());
					}
				}
			}
		}
	};
	static_assert(sizeof(BSGFxDisplayObject) == 0x50);

	/**
	 * Changes a display object's display info: reads it when made, and writes the changes made through it back
	 * to the object when destroyed.
	 */
	class BSGFxDisplayObjectScopedUpdate
	{
	public:
		explicit BSGFxDisplayObjectScopedUpdate(BSGFxDisplayObject& a_target)
		{
			ctor(a_target);
		}

		BSGFxDisplayObjectScopedUpdate(const BSGFxDisplayObjectScopedUpdate&) = delete;
		BSGFxDisplayObjectScopedUpdate& operator=(const BSGFxDisplayObjectScopedUpdate&) = delete;

		~BSGFxDisplayObjectScopedUpdate()
		{
			dtor();
		}

		/**
		 * Sets the object's alpha in DisplayInfo's 0 to 100 (the Flash property's 0 to 1): shown above 0, hidden at 0.
		 */
		void SetAlpha(float a_alpha)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::SetAlpha);
			static REL::Relocation<func_t> func{ REL::RelocationID(480147, 2287345) };  // VR: tested
			return func(this, a_alpha);
		}

		/**
		 * Where AlignHorizontal puts the object: the left edge, the middle or the right edge of its bounds at the position.
		 * The enumerator names are ours (the PDB gives the type only).
		 */
		enum class HORIZONTAL_ALIGNMENT : std::int32_t
		{
			kLeft = 0,
			kCenter = 1,
			kRight = 2
		};

		/**
		 * Where AlignVertical puts the object: the bounds' bottom (their largest y), middle or top (their smallest y) at
		 * the position. The enumerator names are ours (the PDB gives the type only).
		 */
		enum class VERTICAL_ALIGNMENT : std::int32_t
		{
			kBottom = 0,
			kCenter = 1,
			kTop = 2
		};

		/**
		 * Sets the object's x when it differs from the one read when the update was made.
		 */
		void SetX(float a_value)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::SetX);
			static REL::Relocation<func_t> func{ REL::RelocationID(1198912, 2287340) };  // VR: tested
			return func(this, a_value);
		}

		/**
		 * Sets the object's y when it differs from the one read when the update was made.
		 */
		void SetY(float a_value)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::SetY);
			static REL::Relocation<func_t> func{ REL::RelocationID(1371212, 2287341) };  // VR: tested
			return func(this, a_value);
		}

		/**
		 * Sets the object's rotation (degrees) when it differs from the one read when the update was made.
		 */
		void SetRotation(float a_value)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::SetRotation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1544325, 2287342) };  // VR: tested
			return func(this, a_value);
		}

		/**
		 * Sets the object's x scale in percent (100 is the Flash property's 1) when it differs from the one read when the update was made.
		 */
		void SetXScale(float a_value)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::SetXScale);
			static REL::Relocation<func_t> func{ REL::RelocationID(134701, 2287343) };  // VR: tested
			return func(this, a_value);
		}

		/**
		 * Sets the object's y scale in percent (100 is the Flash property's 1) when it differs from the one read when the update was made.
		 */
		void SetYScale(float a_value)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::SetYScale);
			static REL::Relocation<func_t> func{ REL::RelocationID(307427, 2287344) };  // VR: tested
			return func(this, a_value);
		}

		/**
		 * Shows or hides the object when a_visible differs from its visibility when the update was made.
		 */
		void SetVisible(bool a_visible)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::SetVisible);
			static REL::Relocation<func_t> func{ REL::RelocationID(998226, 2287346) };  // VR: tested
			return func(this, a_visible);
		}

		/**
		 * Scales the object evenly so it is a_height high: both scales to a_height / the target's original height, in
		 * percent.
		 */
		void ScaleToHeight(float a_height)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::ScaleToHeight);
			static REL::Relocation<func_t> func{ REL::RelocationID(359317, 2287347) };  // VR: tested
			return func(this, a_height);
		}

		/**
		 * Moves the object up or down so the edge a_alignment names of its bounds in "parent" space is at a_position.
		 * The object must have that member: the engine's GetBounds reads it unchecked, and the game crashes without it.
		 */
		void AlignVertical(VERTICAL_ALIGNMENT a_alignment, float a_position)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::AlignVertical);
			static REL::Relocation<func_t> func{ REL::RelocationID(1143651, 2287348) };  // VR: tested
			return func(this, a_alignment, a_position);
		}

		/**
		 * Moves the object sideways so the edge a_alignment names of its bounds in "_parent" space is at a_position
		 * (the engine asks for the ActionScript 2 name here, "parent" in AlignVertical). The object must have that
		 * member: the engine's GetBounds reads it unchecked, and the game crashes without it (VR's PauseMenu panel).
		 */
		void AlignHorizontal(HORIZONTAL_ALIGNMENT a_alignment, float a_position)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::AlignHorizontal);
			static REL::Relocation<func_t> func{ REL::VariantID(79755, 2287349, 0x2198150) };  // VR: tested
			return func(this, a_alignment, a_position);
		}

		/**
		 * Adds a_delta to the alpha read when the update was made (DisplayInfo's 0 to 100), clamps it to 0..100, sets
		 * it as SetAlpha does and returns it.
		 */
		float ModifyAlpha(float a_delta)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::ModifyAlpha);
			static REL::Relocation<func_t> func{ REL::RelocationID(598139, 2287350) };  // VR: tested
			return func(this, a_delta);
		}

		// members
		BSGFxDisplayObject*                target;        // 00
		Scaleform::GFx::Value::DisplayInfo originalInfo;  // 10
		Scaleform::GFx::Value::DisplayInfo newInfo;       // F0

	private:
		BSGFxDisplayObjectScopedUpdate* ctor(BSGFxDisplayObject& a_target)
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1132908, 2287338) };  // VR: tested
			return func(this, a_target);
		}

		void dtor()
		{
			using func_t = decltype(&BSGFxDisplayObjectScopedUpdate::dtor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1025809, 2287339) };  // VR: tested
			return func(this);
		}
	};
	static_assert(sizeof(BSGFxDisplayObjectScopedUpdate) == 0x1D0);

	class BSGFxShaderFXTarget :
		public BSGFxDisplayObject,                  // 00
		public BSTEventSink<ApplyColorUpdateEvent>  // 50
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGFxShaderFXTarget };
		static constexpr auto VTABLE{ VTABLE::BSGFxShaderFXTarget };

		BSGFxShaderFXTarget(const Scaleform::GFx::Value& a_flashObject) :
			BSGFxDisplayObject(a_flashObject)
		{
			ctor_shared();
		}

		BSGFxShaderFXTarget(const Scaleform::GFx::Value& a_flashObject, const char* a_relativePathToMember) :
			BSGFxDisplayObject(a_flashObject, a_relativePathToMember)
		{
			ctor_shared();
		}

		BSGFxShaderFXTarget(const Scaleform::GFx::Movie& a_parentMovie, const char* a_pathToObject) :
			BSGFxDisplayObject(a_parentMovie, a_pathToObject)
		{
			ctor_shared();
		}

		virtual ~BSGFxShaderFXTarget()
		{
			if (auto source = ApplyColorUpdateEvent::GetEventSource()) {
				source->UnregisterSink(this);
			}
		}

		// override
		virtual BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& a_event, BSTEventSource<ApplyColorUpdateEvent>* a_source) override  // 01
		{
			// the engine's function is in the sink's vtable, so it takes the sink at 50 and not the whole object
			using func_t = BSEventNotifyControl (*)(BSTEventSink<ApplyColorUpdateEvent>*, const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*);
			static REL::Relocation<func_t> func{ REL::VariantID(848563, 2287033, 0x217BE30) };
			return func(this, a_event, a_source);
		}

		// add
		virtual void AppendShaderFXInfos(BSTAlignedArray<UIShaderFXInfo>& a_colorFXInfo, BSTAlignedArray<UIShaderFXInfo>& a_backgroundFXInfo)  // 02
		{
			using func_t = decltype(&BSGFxShaderFXTarget::AppendShaderFXInfos);
			static REL::Relocation<func_t> func{ REL::RelocationID(544646, 2287021) };
			return func(this, a_colorFXInfo, a_backgroundFXInfo);
		}

		void CreateAndSetFiltersToColor(const NiColor& a_color, float a_brightness)
		{
			using func_t = void (BSGFxShaderFXTarget::*)(const NiColor&, float);
			static REL::Relocation<func_t> func{ REL::VariantID(1487925, 2287028, 0x217BC40) };
			func(this, a_color, a_brightness);
		}

		void CreateAndSetFiltersToColor(std::uint8_t a_r, std::uint8_t a_g, std::uint8_t a_b, float a_brightness)
		{
			using func_t = void (BSGFxShaderFXTarget::*)(std::uint8_t, std::uint8_t, std::uint8_t, float);
			static REL::Relocation<func_t> func{ REL::RelocationID(783104, 2287029) };
			func(this, a_r, a_g, a_b, a_brightness);
		}

		void CreateAndSetFiltersToHUD(HUDColorTypes a_colorType, float a_scale = 1.0)
		{
			using func_t = decltype(&BSGFxShaderFXTarget::CreateAndSetFiltersToHUD);
			static REL::Relocation<func_t> func{ REL::RelocationID(876001, 2287027) };
			func(this, a_colorType, a_scale);
		}

		void EnableShadedBackground(HUDColorTypes a_colorType, float a_scale = 1.0)
		{
			using func_t = decltype(&BSGFxShaderFXTarget::EnableShadedBackground);
			static REL::Relocation<func_t> func{ REL::RelocationID(278402, 2287022) };
			func(this, a_colorType, a_scale);
		}

		/**
		 * Tints the target: sets shaderFX's color multipliers to the color and its brightness, and turns them on.
		 */
		void EnableColorMultipliers(const NiColor& a_color, float a_brightness)
		{
			using func_t = decltype(&BSGFxShaderFXTarget::EnableColorMultipliers);
			static REL::Relocation<func_t> func{ REL::RelocationID(1256920, 2287039) };  // VR: tested
			func(this, a_color, a_brightness);
		}

		void SetToHUDColor(bool a_useWarningColor)
		{
			auto colorType = (a_useWarningColor) ? HUDColorTypes::kWarningColor : HUDColorTypes::kGameplayHUDColor;
			CreateAndSetFiltersToHUD(colorType, 1.0);
		}

		/**
		 * Sets shaderFX's background colors to the ones backgroundColorType names. It doesn't redraw the filters.
		 */
		void ApplyBackgroundColorFromType()
		{
			using func_t = decltype(&BSGFxShaderFXTarget::ApplyBackgroundColorFromType);
			static REL::Relocation<func_t> func{ REL::RelocationID(85881, 2287040) };  // VR: tested
			return func(this);
		}

		/**
		 * The color HUDColorType names (the player's HUD color, the warning color, ...); black for an unknown type.
		 */
		[[nodiscard]] NiColor GetColorMultipliersFromType() const
		{
			using func_t = decltype(&BSGFxShaderFXTarget::GetColorMultipliersFromType);
			static REL::Relocation<func_t> func{ REL::RelocationID(165455, 2287041) };  // VR: tested
			return func(this);
		}

		/**
		 * Turns the shaded background on or off; turning it on applies the background color of backgroundColorType
		 * (unless it is kMenuNoColorBackground).
		 */
		void SetBackgroundEnabled(bool a_enabled)
		{
			using func_t = decltype(&BSGFxShaderFXTarget::SetBackgroundEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(530788, 2287025) };  // VR: tested
			return func(this, a_enabled);
		}

		/**
		 * Whether the target's display object and every parent up the chain are visible with a non-zero alpha.
		 */
		[[nodiscard]] bool ShouldProvideQuads()
		{
			using func_t = decltype(&BSGFxShaderFXTarget::ShouldProvideQuads);
			static REL::Relocation<func_t> func{ REL::RelocationID(1567406, 2287031) };  // VR: tested
			return func(this);
		}

		/**
		 * Turns on the shaded background's vertical gradient (shaderFX's kVerticalGradient), then applies the background
		 * color of backgroundColorType unless that is 4 (kPowerArmorColorOnly).
		 */
		void EnableVerticalGradient()
		{
			using func_t = decltype(&BSGFxShaderFXTarget::EnableVerticalGradient);
			static REL::Relocation<func_t> func{ REL::RelocationID(1235532, 2287024) };  // VR: tested
			return func(this);
		}

		/**
		 * Appends to a_infos the quads of the shaded background of this target when it is on (kBackgroundQuad) and
		 * ShouldProvideQuads: what AppendShaderFXInfos gives as its background infos.
		 */
		void GetBackgroundQuads(BSTAlignedArray<UIShaderFXInfo>& a_infos)
		{
			using func_t = decltype(&BSGFxShaderFXTarget::GetBackgroundQuads);
			static REL::Relocation<func_t> func{ REL::RelocationID(1550461, 2287038, 1550461, 8522523) };  // VR: tested
			return func(this, a_infos);
		}

		/**
		 * Appends to a_infos the color-multiplier quads of this target when they are on (kColorMultiplier) and
		 * ShouldProvideQuads: what AppendShaderFXInfos gives as its color infos.
		 */
		void GetColorQuads(BSTAlignedArray<UIShaderFXInfo>& a_infos)
		{
			using func_t = decltype(&BSGFxShaderFXTarget::GetColorQuads);
			static REL::Relocation<func_t> func{ REL::RelocationID(541571, 2287037) };  // VR: tested
			return func(this, a_infos);
		}

		/**
		 * The target's bounds (GetBounds of "root") mapped through its movie's viewport into screen space, as fractions
		 * of the screen.
		 */
		[[nodiscard]] NiRect<float> GetScreenSpaceBounds() const
		{
			using func_t = decltype(&BSGFxShaderFXTarget::GetScreenSpaceBounds);
			static REL::Relocation<func_t> func{ REL::RelocationID(1352934, 2287036) };  // VR: tested
			return func(this);
		}

		/**
		 * Keeps a_colors as the game's UI colors and sends ApplyColorUpdateEvent, which every shader-FX target takes
		 * to recolor itself.
		 */
		static void SetGameColors(const GameColorData& a_colors)
		{
			using func_t = decltype(&BSGFxShaderFXTarget::SetGameColors);
			static REL::Relocation<func_t> func{ REL::RelocationID(64326, 2287032) };  // VR: tested
			return func(a_colors);
		}

		/**
		 * Sets or clears shaderFX's kUseAlphaForDropshadow, as the engine's setter does; it doesn't redraw the filters.
		 */
		void SetUseAlphaForDropshadow(bool a_use) noexcept
		{
			if (a_use) {
				shaderFX.enabledStates.set(UIShaderColors::Flags::kUseAlphaForDropshadow);
			} else {
				shaderFX.enabledStates.reset(UIShaderColors::Flags::kUseAlphaForDropshadow);
			}
		}

		/**
		 * One rectangle a menu draws behind its text, in the color of its kind. Its fields are not mapped.
		 */
		struct ShaderFXBounds;

		/**
		 * Collects the rectangles behind the target's parts.
		 */
		void GetColorBoundRects(BSTObjectArena<ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>& a_bounds)
		{
			using func_t = decltype(&BSGFxShaderFXTarget::GetColorBoundRects);
			static REL::Relocation<func_t> func{ REL::RelocationID(1539756, 2287035) };  // VR: checked
			return func(this, a_bounds);
		}

		/**
		 * Reads bUseShadedBackground and the color, brightness and size that go with it from the movie clip into the
		 * settings GetColorBoundRects draws with.
		 */
		void GetFlashObjectShadedBackgroundSettings()
		{
			using func_t = decltype(&BSGFxShaderFXTarget::GetFlashObjectShadedBackgroundSettings);
			static REL::Relocation<func_t> func{ REL::VariantID(755653, 2287034, 0x217BEA0) };  // VR: checked
			return func(this);
		}

		// members
		UIShaderColors                             shaderFX{};           // 58
		BSTArray<BSGFxShaderFXTarget*>             shaderFXObjects;      // 90
		REX::EnumSet<HUDColorTypes, std::uint32_t> HUDColorType;         // A8
		REX::EnumSet<HUDColorTypes, std::uint32_t> backgroundColorType;  // AC

	private:
		void ctor_shared()
		{
			shaderFX.colorBrightness = 1.0F;

			if (HasMember("bUseShadedBackground")) {
				Scaleform::GFx::Value bUseShadedBackground;
				if (GetMember("bUseShadedBackground", &bUseShadedBackground)) {
					if (bUseShadedBackground.IsBoolean()) {
						if (bUseShadedBackground.GetBoolean()) {
							EnableShadedBackground(HUDColorTypes::kMenuNoColorBackground);
						}
					}
				}
			}

			if (auto source = ApplyColorUpdateEvent::GetEventSource()) {
				source->RegisterSink(this);
			}
		}
	};
	static_assert(sizeof(BSGFxShaderFXTarget) == 0xB0);

	class __declspec(novtable) ButtonHintBar :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ButtonHintBar };
		static constexpr auto VTABLE{ VTABLE::ButtonHintBar };

		/**
		 * Marks the bar as the top one (isTopButtonBar). A bar that redirects to ButtonBarMenu (redirectToButtonBarMenu)
		 * shows its buttons there when it becomes the top one and hides them otherwise.
		 */
		void SetIsTopButtonBar(bool a_isTopButtonBar)
		{
			using func_t = decltype(&ButtonHintBar::SetIsTopButtonBar);
			static REL::Relocation<func_t> func{ REL::RelocationID(620224, 2219851) };  // VR: tested
			return func(this, a_isTopButtonBar);
		}

		// members
		Scaleform::GFx::Value sourceButtons;            // B0
		bool                  redirectToButtonBarMenu;  // D0
		bool                  isTopButtonBar;           // D1
	};
	static_assert(sizeof(ButtonHintBar) == 0xD8);

	class GameMenuBase :
		public IMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GameMenuBase };
		static constexpr auto VTABLE{ VTABLE::GameMenuBase };

		// Renders through FlatScreenModel on every runtime. The game's own constructor differs on VR (0xB53E20): it
		// leaves the name empty, so the game's VR menus don't draw through the flat-screen model as a mod's menu does.
		GameMenuBase()
		{
			customRendererName = "FlatScreenModel";
		}

		virtual ~GameMenuBase() = default;

		// override
		virtual void SetIsTopButtonBar(bool a_isTopButtonBar) override  // 08
		{
			using func_t = decltype(&GameMenuBase::SetIsTopButtonBar);
			static REL::Relocation<func_t> func{ REL::VariantID(1367353, 2223204, 0xB543C0) };
			return func(this, a_isTopButtonBar);
		}

		virtual void OnMenuDisplayStateChanged() override  // 0A
		{
			using func_t = decltype(&GameMenuBase::OnMenuDisplayStateChanged);
			static REL::Relocation<func_t> func{ REL::VariantID(1274450, 2223205, 0xB54430) };
			return func(this);
		}

		virtual void OnAddedToMenuStack() override  // 0B
		{
			IMenu::OnAddedToMenuStack();
			if (this->menuHUDMode.has_value()) {
				SendHUDMessage::PushHUDMode(this->menuHUDMode.value());
			}
		}

		virtual void OnRemovedFromMenuStack() override  // 0C
		{
			IMenu::OnRemovedFromMenuStack();
			if (this->menuHUDMode.has_value()) {
				SendHUDMessage::PopHUDMode(this->menuHUDMode.value());
			}
		}

		virtual bool CacheShaderFXQuadsForRenderer_Impl() override  // 10
		{
			using func_t = decltype(&GameMenuBase::CacheShaderFXQuadsForRenderer_Impl);
			static REL::Relocation<func_t> func{ REL::RelocationID(863029, 2223200) };
			return func(this);
		}

		virtual void TransferCachedShaderFXQuadsForRenderer(const BSFixedString& a_rendererName) override  // 11
		{
			using func_t = decltype(&GameMenuBase::TransferCachedShaderFXQuadsForRenderer);
			static REL::Relocation<func_t> func{ REL::RelocationID(65166, 2223201) };
			return func(this, a_rendererName);
		}

		virtual void SetViewportRect(const NiRect<float>& a_viewportRect) override  // 12
		{
			using func_t = decltype(&GameMenuBase::SetViewportRect);
			static REL::Relocation<func_t> func{ REL::VariantID(1554334, 2223202, 0xB542E0) };
			return func(this, a_viewportRect);
		}

		// add
		virtual void AppendShaderFXInfos(BSTAlignedArray<UIShaderFXInfo>& a_colorFXInfos, BSTAlignedArray<UIShaderFXInfo>& a_backgroundFXInfos) const  // 13
		{
			using func_t = decltype(&GameMenuBase::AppendShaderFXInfos);
			static REL::Relocation<func_t> func{ REL::VariantID(583584, 2223203, 0xB54330) };
			return func(this, a_colorFXInfos, a_backgroundFXInfos);
		}

		void SetUpButtonBar(BSGFxShaderFXTarget& a_parentObject, const char* a_buttonBarPath, HUDColorTypes a_colorType)
		{
			using func_t = decltype(&GameMenuBase::SetUpButtonBar);
			static REL::Relocation<func_t> func{ REL::RelocationID(531584, 2223197) };
			func(this, a_parentObject, a_buttonBarPath, a_colorType);
		}

		/**
		 * Sets the HUD mode the menu pushes while it is on the stack. A menu on the stack already pushes it at once,
		 * without popping the one it had.
		 */
		void SetMenuHUDMode(const HUDModeType& a_mode)
		{
			using func_t = decltype(&GameMenuBase::SetMenuHUDMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(783883, 2223198) };  // VR: tested
			return func(this, a_mode);
		}

		/**
		 * Drops the menu's HUD mode (menuHUDMode); a menu on the stack pops it first.
		 */
		void ClearMenuHUDMode()
		{
			using func_t = decltype(&GameMenuBase::ClearMenuHUDMode);
			static REL::Relocation<func_t> func{ REL::VariantID(251751, 2223199, 0xB54190) };  // VR: tested
			return func(this);
		}

		/**
		 * Makes the button bar the top one (ButtonHintBar::SetIsTopButtonBar) when the menu has kIsTopButtonBar, is on
		 * the stack and is shown (IsMenuDisplayEnabled), and not the top one otherwise. Nothing without a bar.
		 */
		void UpdateButtonBarVisibility()
		{
			using func_t = decltype(&GameMenuBase::UpdateButtonBarVisibility);
			static REL::Relocation<func_t> func{ REL::VariantID(742645, 2223206, 0xB54490) };  // VR: tested
			return func(this);
		}

		// members
		BSTArray<BSGFxShaderFXTarget*>        shaderFXObjects;              // 70
		msvc::unique_ptr<BSGFxShaderFXTarget> filterHolder;                 // 88
		msvc::unique_ptr<ButtonHintBar>       buttonHintBar;                // 90
		BSTAlignedArray<UIShaderFXInfo>       cachedColorFXInfos;           // 98
		BSTAlignedArray<UIShaderFXInfo>       cachedBackgroundFXInfos;      // B0
		BSReadWriteLock                       cachedQuadsLock;              // C8
		BSTOptional<HUDModeType>              menuHUDMode{ std::nullopt };  // D0
	};
	static_assert(sizeof(GameMenuBase) == 0xE0);

	struct Rumble
	{
	public:
		enum RUMBLE_TYPE : std::uint32_t
		{
			kBigMotor = 0,
			kSmallMotor = 1
		};

		enum RUMBLE_PATTERN : std::uint32_t
		{
			kConstant = 0,
			kPeriodicSquare = 1,
			kPeriodicTriangle = 2,
			kPeriodicSawtooth = 3
		};

		struct AutoRumblePause
		{
		public:
		};
		static_assert(std::is_empty_v<AutoRumblePause>);

		/**
		 * Changes the strength of a rumble that goes on until it is stopped, by the handle it was started with.
		 */
		static void ModifyContinuous(std::uint32_t a_handle, float a_strength)
		{
			using func_t = decltype(&Rumble::ModifyContinuous);
			static REL::Relocation<func_t> func{ REL::VariantID(1205875, 2268320, 0x1BB2430) };  // VR: checked
			return func(a_handle, a_strength);
		}
	};
	static_assert(std::is_empty_v<Rumble>);

	struct __declspec(novtable) Console :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Console };
		static constexpr auto VTABLE{ VTABLE::Console };
		static constexpr auto MENU_NAME{ "Console"sv };

		static void ExecuteCommand(const char* a_command)
		{
			using func_t = decltype(&Console::ExecuteCommand);
			static REL::Relocation<func_t> func{ REL::RelocationID(1061864, 2248537) };  // VR: tested
			return func(a_command);
		}

		// Runs the commands queued for the console (ExecuteCommand's and the batch files'); Main calls it each frame.
		static void RunQueuedCommands()
		{
			using func_t = decltype(&Console::RunQueuedCommands);
			static REL::Relocation<func_t> func{ REL::VariantID(675475, 2248538, 0x12DC740) };  // VR: tested
			return func();
		}

		/**
		 * Opens the console, or closes it when it is open, as its key does. The key's own checks, survival mode among them, are the caller's.
		 */
		static void ToggleOpenConsole()
		{
			using func_t = decltype(&Console::ToggleOpenConsole);
			static REL::Relocation<func_t> func{ REL::VariantID(1484235, 2248542, 0x12DCD00) };  // VR: tested
			return func();
		}

		[[nodiscard]] static decltype(auto) GetCurrentPickIndex()
		{
			static REL::Relocation<std::int32_t*> currentPickIndex{ REL::RelocationID(1407033, 2701382) };
			return *currentPickIndex;
		}

		[[nodiscard]] static decltype(auto) GetPickRef()
		{
			static REL::Relocation<ObjectRefHandle*> ref{ REL::RelocationID(170742, 2701395) };
			return *ref;
		}

		[[nodiscard]] static decltype(auto) GetPickRefs()
		{
			static REL::Relocation<BSTArray<ObjectRefHandle>*> pickRefs{ REL::RelocationID(875116, 2701391) };
			return *pickRefs;
		}

		[[nodiscard]] static ObjectRefHandle GetCurrentPickREFR()
		{
			const auto  idx = GetCurrentPickIndex();
			const auto& refs = GetPickRefs();
			return 0 <= idx && static_cast<std::size_t>(idx) < refs.size() ?
			           refs[static_cast<std::size_t>(idx)] :
			           ObjectRefHandle{};
		}

		// Draws the debug text about a reference that picking it in the console shows. The console itself isn't read.
		void DisplayRef(NiPointer<TESObjectREFR>& a_ref)
		{
			using func_t = decltype(&Console::DisplayRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(1107782, 2248550) };  // VR: tested
			return func(this, a_ref);
		}

		void SetCurrentPickREFR(stl::not_null<ObjectRefHandle*> a_refr)
		{
			using func_t = decltype(&Console::SetCurrentPickREFR);
			static REL::Relocation<func_t> func{ REL::RelocationID(79066, 2248551) };
			return func(this, a_refr);
		}

		/**
		* Collects the references under the console's cursor, as a click in the console does.
		*/
		static void CalculateConsolePickRefs()
		{
			using func_t = decltype(&Console::CalculateConsolePickRefs);
			static REL::Relocation<func_t> func{ REL::RelocationID(46678, 2248549) };  // VR: tested
			return func();
		}

		/**
		 * What the console's pick hit when it has no reference. CalculateConsolePickRefs clears it.
		 */
		[[nodiscard]] static NiPointer<NiAVObject>& GetPicked3D()
		{
			static REL::Relocation<NiPointer<NiAVObject>*> data{ REL::VariantID(1533513, 2701394, 0x5B3CC48) };  // VR: checked
			return *data;
		}

		// members
		Rumble::AutoRumblePause* rumbleLock;  // E0
		bool                     minimized;   // E8
	};
	static_assert(sizeof(Console) == 0xF0);

	struct __declspec(novtable) HUDMenu :
		public GameMenuBase,                         // 000
		public BSTEventSink<UserEventEnabledEvent>,  // 0E0
		public BSTEventSink<RequestHUDModesEvent>    // 0E8
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDMenu };
		static constexpr auto VTABLE{ VTABLE::HUDMenu };
		static constexpr auto MENU_NAME{ "HUDMenu"sv };

		enum class ShowMenuState
		{
			kConstructed = 0,
			kShown,
			kHidden,
			kReshowOnDestructor
		};

		/**
		 * Shows and hides the HUD's parts for its new mode.
		 */
		void OnHUDModeChanged()
		{
			using func_t = decltype(&HUDMenu::OnHUDModeChanged);
			static REL::Relocation<func_t> func{ REL::RelocationID(1224312, 2248859) };  // VR: tested
			return func(this);
		}

		/**
		 * Updates the HUD's parts for this frame.
		 */
		void UpdateHUD()
		{
			using func_t = decltype(&HUDMenu::UpdateHUD);
			static REL::Relocation<func_t> func{ REL::RelocationID(83681, 2248849) };  // VR: tested
			return func(this);
		}

		// members
		BSTSmallArray<msvc::unique_ptr<HUDComponentBase>, 32> hudObjects;        // 0F0
		BSTArray<HUDModeType>                                 hudModes;          // 200
		REX::EnumSet<ShowMenuState, std::uint32_t>            hudShowMenuState;  // 218
	};
	static_assert(sizeof(HUDMenu) == 0x220);

	struct BaseLoadedInventoryModel
	{
	public:
		// members
		CreatedObjPtr<TESForm> itemBase;             // 00
		TESBoundObject*        modelObj;             // 08
		NiPointer<NiAVObject>  model;                // 10
		NiPoint2               panMinima;            // 18
		NiPoint2               panMaxima;            // 20
		float                  initialDistance;      // 28
		float                  boundRadius;          // 2C
		float                  horizontalBound;      // 30
		float                  verticalBound;        // 34
		float                  verticalBoundOffset;  // 38
	};
	static_assert(sizeof(BaseLoadedInventoryModel) == 0x40);

	struct alignas(0x10) DisplayItemModel :
		public BaseLoadedInventoryModel  // 00
	{
	public:
		// members
		float itemRotation;  // 40
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		float unk44;  // VR 44
#endif
		std::uint32_t uniqueIndex;  // 44, VR 48
		std::uint16_t column;       // 48, VR 4C
		std::uint16_t index;        // 4A, VR 4E
		std::uint16_t row;          // 4C, VR 50
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(DisplayItemModel) == 0x60);
#else
	static_assert(sizeof(DisplayItemModel) == 0x50);
#endif

	// An item's 3D in Inventory3DManager::loadedModels; the last one is the one shown.
	struct alignas(0x10) LoadedInventoryModel :
		public BaseLoadedInventoryModel  // 00
	{
	public:
		// members
		std::byte     interpolator[0x44];  // 40 - the move from one place and turn to the next
		bool          interpolated;        // 84 - that move is over
		NiNode*       node;                // 88 - its own, moved along with the model
		std::uint64_t index;               // 90
		NiCamera*     camera;              // 98
	};
	static_assert(sizeof(LoadedInventoryModel) == 0xA0);

	namespace nsInventory3DManager
	{
		class NewInventoryMenuItemLoadTask;
	}

	class __declspec(novtable) Inventory3DManager :
		public BSInputEventUser  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::Inventory3DManager };
		static constexpr auto VTABLE{ VTABLE::Inventory3DManager };

		void Begin3D()
		{
			using func_t = decltype(&Inventory3DManager::Begin3D);
			static REL::Relocation<func_t> func{ REL::VariantID(662659, 2249084, 0x1306D90) };
			return func(this);
		}

		void ClearModel()
		{
			using func_t = decltype(&Inventory3DManager::ClearModel);
			static REL::Relocation<func_t> func{ REL::VariantID(63218, 2249113, 0x13092F0) };  // VR: checked (VR first handles a VR-only member, then runs the flat body)
			return func(this);
		}

		void DisableRendering(const BSFixedString& a_userID)
		{
			using func_t = decltype(&Inventory3DManager::DisableRendering);
			static REL::Relocation<func_t> func{ REL::RelocationID(255893, 2249099) };
			return func(this, a_userID);
		}

		void EnableRendering(const BSFixedString& a_userID)
		{
			using func_t = decltype(&Inventory3DManager::EnableRendering);
			static REL::Relocation<func_t> func{ REL::RelocationID(176578, 2249098) };
			return func(this, a_userID);
		}

		void End3D()
		{
			using func_t = decltype(&Inventory3DManager::End3D);
			static REL::Relocation<func_t> func{ REL::VariantID(1512675, 2249086, 0x1307050) };  // VR: checked
			return func(this);
		}

		void SetModelScale(float a_scale)
		{
			using func_t = decltype(&Inventory3DManager::SetModelScale);
			static REL::Relocation<func_t> func{ REL::VariantID(1319701, 2249097, 0x1307FF0) };  // VR: checked
			return func(this, a_scale);
		}

		void SetModelScreenPosition(const NiPoint3& a_position, bool a_screenCoords)
		{
			using func_t = decltype(&Inventory3DManager::SetModelScreenPosition);
			static REL::Relocation<func_t> func{ REL::VariantID(2967, 2249096, 0x1307FC0) };  // VR: checked
			return func(this, a_position, a_screenCoords);
		}

		/**
		 * Loads the 3D of an item, with what a_extra (which may be null) changes on it, and shows it.
		 */
		void LoadInventoryItem(TESForm* a_item, const ExtraDataList* a_extra, std::uint32_t a_count)
		{
			using func_t = decltype(&Inventory3DManager::LoadInventoryItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(75489, 2249088) };  // VR: checked
			return func(this, a_item, a_extra, a_count);
		}

		/**
		 * Takes the shown item's 3D away.
		 */
		void UnloadInventoryItem()
		{
			using func_t = decltype(&Inventory3DManager::UnloadInventoryItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(524897, 2249089) };  // VR: tested
			return func(this);
		}

		/**
		 * Turns the shown model by a_input, as the mouse or the stick does.
		 */
		void RotateModel(const NiPoint2& a_input)
		{
			using func_t = decltype(&Inventory3DManager::RotateModel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1210026, 2249111) };  // VR: tested
			return func(this, a_input);
		}

		/**
		 * One frame of the shown model: starts the queued item's load, takes a finished load over and places the model. The menu
		 * that owns the manager calls it each frame; without it nothing loads.
		 */
		void Display()
		{
			using func_t = decltype(&Inventory3DManager::Display);
			static REL::Relocation<func_t> func{ REL::VariantID(475804, 2249085, 0x1306E70) };  // VR: tested
			return func(this);
		}

		/**
		 * Whether an item's 3D is loaded and no other is on its way.
		 */
		[[nodiscard]] bool GetModelAvailable()
		{
			using func_t = decltype(&Inventory3DManager::GetModelAvailable);
			static REL::Relocation<func_t> func{ REL::RelocationID(1081279, 2249092) };  // VR: tested
			return func(this);
		}

		/**
		 * Where the shown model's object is in the world, not in its scene (local.translate); zero with none.
		 */
		[[nodiscard]] NiPoint3 GetModelTranslate()
		{
			using func_t = decltype(&Inventory3DManager::GetModelTranslate);
			static REL::Relocation<func_t> func{ REL::RelocationID(815475, 2249093) };  // VR: tested
			return func(this);
		}

		/**
		 * How the shown model's object is turned in the world; the identity with none.
		 */
		[[nodiscard]] NiMatrix3 GetModelRotation()
		{
			using func_t = decltype(&Inventory3DManager::GetModelRotation);
			static REL::Relocation<func_t> func{ REL::RelocationID(722483, 2249094) };  // VR: tested
			return func(this);
		}

		/**
		 * The shown model's own scale (local.scale); 1 with none.
		 */
		[[nodiscard]] float GetModelScale()
		{
			using func_t = decltype(&Inventory3DManager::GetModelScale);
			static REL::Relocation<func_t> func{ REL::RelocationID(974177, 2249095) };  // VR: tested
			return func(this);
		}

		/**
		 * Moves the shown model away from the viewer by a_distance times its scale; nearer for a negative one.
		 */
		void Zoom(float a_distance)
		{
			using func_t = decltype(&Inventory3DManager::Zoom);
			static REL::Relocation<func_t> func{ REL::RelocationID(736185, 2249091) };  // VR: tested
			return func(this, a_distance);
		}

		/**
		 * Outlines one part of the shown model with V.A.T.S.' highlight, as the workbench does for the part a mod changes. Kept
		 * for a model that is still loading.
		 */
		void HighlightPart(std::uint32_t a_part)
		{
			using func_t = decltype(&Inventory3DManager::HighlightPart);
			static REL::Relocation<func_t> func{ REL::RelocationID(1251271, 2249106) };  // VR: tested
			return func(this, a_part);
		}

		/**
		 * Remembers the shown model's place, which the next one takes while useStoredModelPosition is set.
		 */
		void StoreModelPosition()
		{
			using func_t = decltype(&Inventory3DManager::StoreModelPosition);
			static REL::Relocation<func_t> func{ REL::RelocationID(785034, 2249108) };  // VR: tested
			return func(this);
		}

		/**
		 * Remembers in storedXRotation how far the shown model is turned.
		 */
		void StoreModelXRotation()
		{
			using func_t = decltype(&Inventory3DManager::StoreModelXRotation);
			static REL::Relocation<func_t> func{ REL::RelocationID(1396119, 2249109) };  // VR: tested
			return func(this);
		}

		/**
		 * The bound of all geometry under a_object that shows, which the preview is centered and scaled by.
		 */
		static void CalcWorldBound(NiAVObject* a_object, NiBound& a_bound)
		{
			using func_t = decltype(&Inventory3DManager::CalcWorldBound);
			static REL::Relocation<func_t> func{ REL::RelocationID(780608, 2249129) };  // VR: tested
			return func(a_object, a_bound);
		}

		// members
		bool     useBoundForScale: 1;                                                     // 010:0
		bool     startedZoomThisFrame: 1;                                                 // 010:1
		bool     useStoredModelPosition: 1;                                               // 010:2
		bool     rotating: 1;                                                             // 010:3
		bool     modelPositionInScreenCoords: 1;                                          // 010:4
		bool     centerOnBoundCenter: 1;                                                  // 010:5
		NiPoint3 modelPosition;                                                           // 014
		float    modelScale;                                                              // 020
		alignas(0x10) BSTArray<LoadedInventoryModel> loadedModels;                        // 030
		NiPoint3                                                      initialPosition;    // 048
		NiPoint3                                                      storedPostion;      // 054
		NiMatrix3                                                     initialRotation;    // 060
		NiQuaternion                                                  storedRotation;     // 090
		NiPoint2                                                      previousInput;      // 0A0
		NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask> loadTask;           // 0A8
		TESObjectREFR*                                                tempRef;            // 0B0
		BSTSmartPointer<ExtraDataList>                                originalExtra;      // 0B8
		BSFixedString                                                 str3DRendererName;  // 0C0
		BGSInventoryItem                                              queuedDisplayItem;  // 0C8
		std::uint32_t                                                 itemExtraIndex;     // 0D8
		TESForm*                                                      itemBase;           // 0E0
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
		// VR adds a ref-counted object and a byte here, so disableInputUserCount is at 0F1 and every member from
		// disableRendererUsers on sits 8 higher than on flat, making the manager 0x150 (and every PipboyManager
		// member after it 0x10 higher). Read from Fallout4VR.exe: the constructor 0x13068B0, the destructor
		// 0x1306BC0 (releases unkE8), ShouldHandleEvent 0x13081D0 (handles input only while disableInputUserCount
		// is 0, which PipboyManager::InitPipboy increments), StoreModelXRotation (storedXRotation at 128) and
		// HighlightPart (hightlightedPart at 13C).
		NiPointer<NiRefObject> unkE8;                  // 0E8
		std::int8_t            unkF0;                  // 0F0
		std::int8_t            disableInputUserCount;  // 0F1
#else
		std::int8_t disableInputUserCount;  // 0E8
#endif
		BSTSet<BSFixedString> disableRendererUsers;      // 0F0
		float                 storedXRotation;           // 120
		float                 zoomDirection;             // 124
		float                 zoomProgress;              // 128
		float                 minZoomModifier;           // 12C
		float                 maxZoomModifier;           // 130
		std::uint32_t         hightlightedPart;          // 134
		bool                  queueShowItem;             // 138
		bool                  mouseRotation;             // 139
		bool                  prevUsesCursorFlag;        // 13A
		bool                  prevUpdateUsesCursorFlag;  // 13B
		bool                  addedLightsToScene;        // 13C
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(offsetof(Inventory3DManager, disableRendererUsers) == 0xF8);
	static_assert(offsetof(Inventory3DManager, hightlightedPart) == 0x13C);
	static_assert(sizeof(Inventory3DManager) == 0x150);
#else
	static_assert(sizeof(Inventory3DManager) == 0x140);
#endif

	class __declspec(novtable) WorkshopMenu :
		public GameMenuBase,                                // 000
		public BSTEventSink<UserEventEnabledEvent>,         // 0E0
		public BSTEventSink<Workshop::BuildableAreaEvent>,  // 0E8
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		public BSTEventSink<PrimaryPickRefUpdateEvent>,  // VR 0F0
#endif
		public BSTEventSink<PickRefUpdateEvent>,             // 0F0, VR 0F8
		public BSTEventSink<Workshop::PlacementStatusEvent>  // 0F8, VR 100
	{
	public:
		static constexpr auto RTTI{ RTTI::WorkshopMenu };
		static constexpr auto VTABLE{ VTABLE::WorkshopMenu };
		static constexpr auto MENU_NAME{ "WorkshopMenu"sv };

		enum class TAG_FOR_SEARCH_RESULT
		{
			kNone = 0,
			kTaggedComponents = 1,
			kUntaggedComponents = 2
		};

		class FXWorkshopMenu :
			public BSGFxShaderFXTarget  // 000
		{
		public:
			// members
			msvc::unique_ptr<BSGFxShaderFXTarget> happyBackground1;  // 0B0
			msvc::unique_ptr<BSGFxShaderFXTarget> happyBackground2;  // 0B8
			msvc::unique_ptr<BSGFxShaderFXTarget> happyBackground3;  // 0C0
			msvc::unique_ptr<BSGFxShaderFXTarget> happyBackground4;  // 0C8
			msvc::unique_ptr<BSGFxShaderFXTarget> happyBackground5;  // 0D0
			msvc::unique_ptr<BSGFxShaderFXTarget> happyBackground6;  // 0D8
			msvc::unique_ptr<BSGFxShaderFXTarget> happyBackground7;  // 0E0
			msvc::unique_ptr<BSGFxShaderFXTarget> happyBackground8;  // 0E8
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
			msvc::unique_ptr<BSGFxShaderFXTarget> buttonBackground;  // 0F0
#endif
			msvc::unique_ptr<BSGFxShaderFXTarget> iconCardBackground;          // 0F8, VR 0F0
			msvc::unique_ptr<BSGFxShaderFXTarget> requirementsListBackground;  // 100, VR 0F8
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessPeopleBase;         // 108, VR 100
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessFoodBase;           // 110, VR 108
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessWaterBase;          // 118, VR 110
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessPowerBase;          // 120, VR 118
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessSafetyBase;         // 128, VR 120
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessBedsBase;           // 130, VR 128
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessHappyValue;         // 138, VR 130
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessHappyLabel;         // 140, VR 138
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessHappyIcon;          // 148, VR 140
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessHappyArrow;         // 150, VR 148
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessSizeBase;           // 158, VR 150
			msvc::unique_ptr<BSGFxShaderFXTarget> happinessBarBrackets;        // 160, VR 158
			msvc::unique_ptr<BSGFxShaderFXTarget> requirementsBase;            // 168, VR 160
			msvc::unique_ptr<BSGFxShaderFXTarget> itemName;                    // 170, VR 168
			msvc::unique_ptr<BSGFxShaderFXTarget> selectionBracket;            // 178, VR 170
			msvc::unique_ptr<BSGFxShaderFXTarget> itemCounts;                  // 180, VR 178
			msvc::unique_ptr<BSGFxShaderFXTarget> newRecipeIcon;               // 188, VR 180
			msvc::unique_ptr<BSGFxShaderFXTarget> iconCardBracketsAndText;     // 190, VR 188
			msvc::unique_ptr<BSGFxShaderFXTarget> producesIcons;               // 198, VR 190
			msvc::unique_ptr<BSGFxShaderFXTarget> requiresIcon1;               // 1A0, VR 198
			msvc::unique_ptr<BSGFxShaderFXTarget> requiresIcon2;               // 1A8, VR 1A0
			msvc::unique_ptr<BSGFxShaderFXTarget> assignmentIcon;              // 1B0, VR 1A8
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
			msvc::unique_ptr<BSGFxShaderFXTarget> rowBrackets;  // 1B8
#endif
			msvc::unique_ptr<BSGFxShaderFXTarget> displayPath;      // 1C0, VR 1B0
			msvc::unique_ptr<BSGFxShaderFXTarget> perkPanel1;       // 1C8, VR 1B8
			msvc::unique_ptr<BSGFxShaderFXTarget> perkPanel2;       // 1D0, VR 1C0
			msvc::unique_ptr<BSGFxShaderFXTarget> descriptionBase;  // 1D8, VR 1C8
			msvc::unique_ptr<BSGFxShaderFXTarget> iconBackground;   // 1E0, VR 1D0
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			msvc::unique_ptr<BSGFxShaderFXTarget> backgroundRing_mc;  // VR 1D8
			msvc::unique_ptr<BSGFxShaderFXTarget> cursor_mc;          // VR 1E0
			void*                                 unk1E8;             // VR 1E8 - owned
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(FXWorkshopMenu) == 0x1F0);
#else
		static_assert(sizeof(FXWorkshopMenu) == 0x1E8);
#endif

		struct IconBG
		{
		public:
			BSTAlignedArray<UIShaderFXInfo> cachedColorFXInfos;       // 00
			BSTAlignedArray<UIShaderFXInfo> cachedBackgroundFXInfos;  // 18
			BSReadWriteLock                 cachedQuadsLock;          // 30
		};
		static_assert(sizeof(IconBG) == 0x38);

		void CheckAndSetItemForPlacement()
		{
			using func_t = decltype(&WorkshopMenu::CheckAndSetItemForPlacement);
			static REL::Relocation<func_t> func{ REL::VariantID(1541862, 2224991, 0xC03100) };  // VR: checked
			return func(this);
		}

		void UpdateButtonText()
		{
			using func_t = decltype(&WorkshopMenu::UpdateButtonText);
			static REL::Relocation<func_t> func{ REL::VariantID(1089189, 2224992, 0xC03210) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether the selected recipe has components to tag for search, and whether they are tagged by now.
		 */
		[[nodiscard]] TAG_FOR_SEARCH_RESULT ShouldShowTagForSearch()
		{
			using func_t = decltype(&WorkshopMenu::ShouldShowTagForSearch);
			static REL::Relocation<func_t> func{ REL::VariantID(215177, 2225009, 0xC08190) };  // VR: tested
			return func(this);
		}

		/**
		 * Writes the components, perks and power the selected recipe needs into the movie; with a_wire a wire's.
		 */
		void UpdateRequirements(bool a_wire)
		{
			using func_t = decltype(&WorkshopMenu::UpdateRequirements);
			static REL::Relocation<func_t> func{ REL::VariantID(931840, 2225003, 0xC063C0) };  // VR: tested
			return func(this, a_wire);
		}

		/**
		 * Drops or cancels the item in hand, leaves edit mode and forgets the selected item.
		 */
		void ResetInput()
		{
			using func_t = decltype(&WorkshopMenu::ResetInput);
			static REL::Relocation<func_t> func{ REL::VariantID(1078490, 2224988, 0xC02880) };  // VR: checked
			return func(this);
		}

		/**
		 * The reference the player would activate now; null for none. Nothing holds it.
		 */
		[[nodiscard]] static TESObjectREFR* GetPickRef()
		{
			using func_t = decltype(&WorkshopMenu::GetPickRef);
			static REL::Relocation<func_t> func{ REL::VariantID(706207, 2225011, 0xC08490) };  // VR: checked
			return func();
		}

		// members
		BSTArray<NiPoint3>                                                                          item3DPositions[4];                      // 100, VR 108
		BSTArray<BSTTuple<DisplayItemModel, TESObjectREFR*>>                                        displayItemModels;                       // 160, VR 168 - the reference is the load task's own, deleted with the task: it dangles
		IconBG                                                                                      iconBG;                                  // 178, VR 180
		Inventory3DManager                                                                          inv3DModelManager;                       // 1B0, VR 1C0
		BSTArray<BSTTuple<NiPointer<nsInventory3DManager::NewInventoryMenuItemLoadTask>, NiPoint3>> loadTasks;                               // 2F0, VR 310
		BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor>                      upDownGlassAnimationInterpolator;        // 308, VR 328
		BSTInterpolator<float, EaseOutInterpolator, GetCurrentPositionFunctor>                      leftRightGlassAnimationInterpolator[4];  // 320, VR 340
		BSTSmartPointer<WorkshopMenuGeometry>                                                       displayGeometry;                         // 380, VR 3A0
		BSFixedString                                                                               dpadInput;                               // 388, VR 3A8
		BGSListForm                                                                                 includeList;                             // 390, VR 3B0
		BGSListForm                                                                                 excludeList;                             // 3D8, VR 3F8
		long double                                                                                 lastBudget;                              // 420, VR 440
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint32_t unk448;  // VR 448
		bool          unk44C;  // VR 44C
#endif
		std::uint16_t topMenuCount;               // 428, VR 44E
		bool          inputAdjustMode;            // 42A, VR 450
		bool          verticalAdjustment;         // 42B, VR 451
		bool          disableAdjustOnThumbEvent;  // 42C, VR 452
		bool          initialized;                // 42D, VR 453
		bool          inEditMode;                 // 42E, VR 454
		bool          electricalDevice;           // 42F, VR 455
		bool          useMovementAsDirectional;   // 430, VR 456
		bool          motionBlurActive;           // 431, VR 457
		bool          exitDebounce;               // 432, VR 458
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		void* unk460;  // VR 460
#endif
		msvc::unique_ptr<FXWorkshopMenu> workshopMenuBase;  // 438, VR 468
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSTTuple<DisplayItemModel, TESObjectREFR*>) == 0x70);
	static_assert(offsetof(WorkshopMenu, loadTasks) == 0x310);
	static_assert(offsetof(WorkshopMenu, inputAdjustMode) == 0x450);
	static_assert(sizeof(WorkshopMenu) == 0x470);
#else
	static_assert(sizeof(BSTTuple<DisplayItemModel, TESObjectREFR*>) == 0x60);
	static_assert(sizeof(WorkshopMenu) == 0x440);
#endif

	class __declspec(novtable) PipboySubMenu :
		public BSTEventSink<PipboyValueChangedEvent>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboySubMenu };
		static constexpr auto VTABLE{ VTABLE::PipboySubMenu };

		// override (BSTEventSink<PipboyValueChangedEvent>)
		BSEventNotifyControl ProcessEvent(const PipboyValueChangedEvent& a_event, BSTEventSource<PipboyValueChangedEvent>* a_source) override
		{
			using func_t = decltype(&PipboySubMenu::ProcessEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(893703, 2224270, 0xBB0800) };
			return func(this, a_event, a_source);
		}

		// add
		virtual void UpdateData() = 0;  // 02

		// members
		Scaleform::GFx::Value& dataObj;  // 08
		Scaleform::GFx::Value& menuObj;  // 10
	};
	static_assert(sizeof(PipboySubMenu) == 0x18);

	class __declspec(novtable) PipboyStatsMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyStatsMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyStatsMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboyStatsMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(332518, 2224261, 0xBAEE00) };
			return func(this);
		}

		// Passes the active effects of the data model on to the page.
		void UpdateActiveEffects()
		{
			using func_t = decltype(&PipboyStatsMenu::UpdateActiveEffects);
			static REL::Relocation<func_t> func{ REL::VariantID(236337, 2224262, 0xBAF5E0) };  // VR: checked
			return func(this);
		}

		// members
		BSSoundHandle perkSound;  // 18
	};
	static_assert(sizeof(PipboyStatsMenu) == 0x20);

	class __declspec(novtable) PipboySpecialMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboySpecialMenu };
		static constexpr auto VTABLE{ VTABLE::PipboySpecialMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboySpecialMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(1426810, 2224256, 0xBAE390) };
			return func(this);
		}
	};
	static_assert(sizeof(PipboySpecialMenu) == 0x18);

	class __declspec(novtable) PipboyPerksMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyPerksMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyPerksMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboyPerksMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(783380, 2224224, 0xBA8C60) };
			return func(this);
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// members
		Scaleform::GFx::Value unk18;  // VR 18
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(PipboyPerksMenu) == 0x38);
#else
	static_assert(sizeof(PipboyPerksMenu) == 0x18);
#endif

	class __declspec(novtable) PipboyInventoryMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyInventoryMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyInventoryMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboyInventoryMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(762897, 2224143, 0xB99C30) };
			return func(this);
		}

		// Makes a row of PipboyInventoryData::sortedItems the favorite of a slot (a FavoritesManager::FAVORITE_SLOT).
		void SetQuickkey(std::int32_t a_selectedIndex, std::int32_t a_quickkeyIndex)
		{
			using func_t = decltype(&PipboyInventoryMenu::SetQuickkey);
			static REL::Relocation<func_t> func{ REL::VariantID(539741, 2224159, 0xB9B5A0) };  // VR: tested
			return func(this, a_selectedIndex, a_quickkeyIndex);
		}

		// Sorts by the next field the tab of the page offers.
		static void SortItems(std::uint32_t a_filterIndex)
		{
			using func_t = decltype(&PipboyInventoryMenu::SortItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(1082239, 2224164) };  // VR: tested
			return func(a_filterIndex);
		}

		// Uses or equips an item of the player's, by its InventoryInterface::Handle and stack. a_used says whether it was used;
		// a_taught is only set for a book: whether reading it taught something.
		static void UseItem(std::uint32_t a_handleID, std::uint32_t a_stackID, bool& a_used, bool& a_taught)
		{
			using func_t = decltype(&PipboyInventoryMenu::UseItem);
			static REL::Relocation<func_t> func{ REL::VariantID(591762, 2224162, 0xB9B890) };  // VR: tested
			return func(a_handleID, a_stackID, a_used, a_taught);
		}

		// Drops an item of the player's; a quest item only gets the game's message.
		static void DropItem(std::uint32_t a_handleID, const BSTArray<std::uint32_t>& a_stackIDs, std::uint32_t a_count)
		{
			using func_t = decltype(&PipboyInventoryMenu::DropItem);
			static REL::Relocation<func_t> func{ REL::VariantID(311743, 2224163, 0xB9B9E0) };  // VR: tested
			return func(a_handleID, a_stackIDs, a_count);
		}

		/**
		 * Plays a holotape, as choosing it in the Pip-Boy does: the current one is paused while it plays, or goes on.
		 */
		static void PlayHolotape(TESBoundObject* a_holotape)
		{
			using func_t = decltype(&PipboyInventoryMenu::PlayHolotape);
			static REL::Relocation<func_t> func{ REL::RelocationID(634650, 2224169) };  // VR: tested
			return func(a_holotape);
		}

		/**
		 * Reads a book of the player's, as choosing it in the Pip-Boy does. One that teaches is used up and sets a_taught; any
		 * other opens the book menu.
		 */
		static bool ReadItem(TESBoundObject* a_book, std::uint32_t a_handleID, std::uint32_t a_stackID, bool& a_taught)
		{
			using func_t = decltype(&PipboyInventoryMenu::ReadItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1273528, 2224168) };  // VR: tested
			return func(a_book, a_handleID, a_stackID, a_taught);
		}

		/**
		 * Fills the item card of the movie from a row of PipboyInventoryData, in place of what it showed. Hook it to add lines.
		 */
		void PopulateItemcard(PipboyObject* a_row, Scaleform::GFx::Value& a_card)
		{
			using func_t = decltype(&PipboyInventoryMenu::PopulateItemcard);
			static REL::Relocation<func_t> func{ REL::RelocationID(284223, 2224165) };  // VR: checked
			return func(this, a_row, a_card);
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// members
		Scaleform::GFx::Value unk18;  // VR 18
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(PipboyInventoryMenu) == 0x38);
#else
	static_assert(sizeof(PipboyInventoryMenu) == 0x18);
#endif

	class __declspec(novtable) PipboyQuestMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyQuestMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyQuestMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboyQuestMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(1495929, 2224231, 0xBA9B50) };
			return func(this);
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// members
		Scaleform::GFx::Value unk18;  // VR 18
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(PipboyQuestMenu) == 0x38);
#else
	static_assert(sizeof(PipboyQuestMenu) == 0x18);
#endif

	class __declspec(novtable) PipboyWorkshopMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyWorkshopMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyWorkshopMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboyWorkshopMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(1370368, 2224273, 0xBB0C20) };
			return func(this);
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// members
		Scaleform::GFx::Value unk18;  // VR 18
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(PipboyWorkshopMenu) == 0x38);
#else
	static_assert(sizeof(PipboyWorkshopMenu) == 0x18);
#endif

	class __declspec(novtable) PipboyLogMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyLogMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyLogMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboyLogMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(672256, 2224052, 0xB90A20) };
			return func(this);
		}
	};
	static_assert(sizeof(PipboyLogMenu) == 0x18);

	class BSScaleformExternalTexture
	{
	public:
		void SetTexture(NiTexture* niTexture)
		{
			using func_t = decltype(&BSScaleformExternalTexture::SetTexture);
			static REL::Relocation<func_t> func{ REL::RelocationID(119731, 2287494) };  // VR: checked
			return func(this, niTexture);
		}

		void ReleaseTexture()
		{
			using func_t = decltype(&BSScaleformExternalTexture::ReleaseTexture);
			static REL::Relocation<func_t> func{ REL::RelocationID(651971, 2287493) };  // VR: checked
			return func(this);
		}

		// members
		NiPointer<NiTexture> gamebryoTexture;  // 00
		std::uint32_t        renderTarget;     // 08
		BSFixedString        texturePath;      // 10
	};
	static_assert(sizeof(BSScaleformExternalTexture) == 0x18);

	class __declspec(novtable) PipboyMapMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyMapMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyMapMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboyMapMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(92696, 2224074, 0xB91D40) };
			return func(this);
		}

		/**
		 * Whether the player can travel to the map marker with this ID among the Pip-Boy's data; tells him why when he can't.
		 */
		[[nodiscard]] bool CheckFastTravel(std::uint32_t a_markerID)
		{
			using func_t = decltype(&PipboyMapMenu::CheckFastTravel);
			static REL::Relocation<func_t> func{ REL::VariantID(465406, 2224072, 0xB91B80) };  // VR: checked
			return func(this, a_markerID);
		}

		// members
		BSScaleformExternalTexture worldMapTexture;                 // 18
		Scaleform::GFx::Value      mapPageObj;                      // 30
		std::uint32_t              centeredQuestMarkerID;           // 50
		std::uint32_t              centeredMapMarkerID;             // 54
		std::uint32_t              queuedFastTravelId;              // 58
		bool                       mapTexturesSentToMenu;           // 5C
		bool                       requestedDelayedLocalMapRender;  // 5D
	};
	static_assert(sizeof(PipboyMapMenu) == 0x60);

	class __declspec(novtable) PipboyRadioMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyRadioMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyRadioMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboyRadioMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(713423, 2224242, 0xBAB950) };
			return func(this);
		}

		bool radioModeOn;  // 18
	};
	static_assert(sizeof(PipboyRadioMenu) == 0x20);

	class __declspec(novtable) PipboyPlayerInfoMenu :
		public PipboySubMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyPlayerInfoMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyPlayerInfoMenu };

		// override (PipboySubMenu)
		void UpdateData() override
		{
			using func_t = decltype(&PipboyPlayerInfoMenu::UpdateData);
			static REL::Relocation<func_t> func{ REL::VariantID(426990, 2224248, 0xBAC980) };
			return func(this);
		}
	};
	static_assert(sizeof(PipboyPlayerInfoMenu) == 0x18);

	class __declspec(novtable) PipboyMenu :
		public GameMenuBase,                      // 000
		public BSTEventSink<MenuOpenCloseEvent>,  // 0E0
		public BSTEventSink<IdleInputEvent>       // 0E8
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyMenu };
		static constexpr auto MENU_NAME{ "PipboyMenu"sv };

		// Sends TravelMarkerStateChange for each of the player's map markers.
		void RefreshMapMarkers(std::uint32_t a_markerID)
		{
			using func_t = decltype(&PipboyMenu::RefreshMapMarkers);
			static REL::Relocation<func_t> func{ REL::VariantID(434114, 2224187, 0xBA20E0) };  // VR: tested
			return func(this, a_markerID);
		}

		/**
		 * The page the Pip-Boy shows, counted from 0: STAT, INV, DATA, MAP, RADIO.
		 */
		[[nodiscard]] static std::uint32_t& GetCurrentPage()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::VariantID(1287022, 2696944, 0x5AC9F54, 4804316) };  // VR: checked
			return *data;
		}

		/**
		 * The constructor.
		 */
		[[nodiscard]] PipboyMenu* ctor()
		{
			using func_t = decltype(&PipboyMenu::ctor);
			static REL::Relocation<func_t> func{ REL::VariantID(712982, 2224179, 0xB9F710) };  // VR: checked
			return func(this);
		}

		/**
		 * Shows the menu's cursor, or hides it with a gamepad in use, except on the map's page while no question is on the screen. FO4VR
		 * always hides it.
		 */
		void RefreshCursor()
		{
			using func_t = decltype(&PipboyMenu::RefreshCursor);
			static REL::Relocation<func_t> func{ REL::RelocationID(1533778, 2224196) };  // VR: tested
			return func(this);
		}

		// members
		Scaleform::GFx::Value dataObj;                    // 0F0
		PipboyStatsMenu       statsMenuObj;               // 110
		PipboySpecialMenu     specialMenuObj;             // 130
		PipboyPerksMenu       perksMenuObj;               // 148
		PipboyInventoryMenu   inventoryMenuObj;           // 160, VR 180
		PipboyQuestMenu       questMenuObj;               // 178, VR 1B8
		PipboyWorkshopMenu    workshopMenuObj;            // 190, VR 1F0
		PipboyLogMenu         logMenuObj;                 // 1A8, VR 228
		PipboyMapMenu         mapMenuObj;                 // 1C0, VR 240
		PipboyRadioMenu       radioMenuObj;               // 220, VR 2A0
		PipboyPlayerInfoMenu  playerInfoMenuObj;          // 240, VR 2C0
		std::int8_t           disableInputCounter;        // 258, VR 2D8
		bool                  pipboyCursorEnabled;        // 259, VR 2D9
		bool                  showingModalMessage;        // 25A, VR 2DA
		bool                  pipboyHiddenByAnotherMenu;  // 25B, VR 2DB
		bool                  performFastTravelCheck;     // 25C, VR 2DC
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool          unk2DD;  // VR 2DD
		bool          unk2DE;  // VR 2DE
		std::uint32_t unk2E0;  // VR 2E0
		bool          unk2E4;  // VR 2E4
		bool          unk2E5;  // VR 2E5
		bool          unk2E6;  // VR 2E6
		std::uint32_t unk2E8;  // VR 2E8
		bool          unk2EC;  // VR 2EC
		std::uint32_t unk2F0;  // VR 2F0
		std::uint32_t unk2F4;  // VR 2F4
		void*         unk2F8;  // VR 2F8 - ref-counted
		bool          unk300;  // VR 300
		bool          unk301;  // VR 301
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(PipboyMenu, inventoryMenuObj) == 0x180);
	static_assert(offsetof(PipboyMenu, pipboyCursorEnabled) == 0x2D9);
	static_assert(sizeof(PipboyMenu) == 0x308);
#else
	static_assert(sizeof(PipboyMenu) == 0x260);
#endif

	class __declspec(novtable) CursorMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CursorMenu };
		static constexpr auto VTABLE{ VTABLE::CursorMenu };
		static constexpr auto MENU_NAME{ "CursorMenu"sv };

		// members
		msvc::unique_ptr<BSGFxShaderFXTarget> cursor;  // E0
	};
	static_assert(sizeof(CursorMenu) == 0xE8);

	struct DisableHeavyItemsFunc
	{
	public:
		// members
		float playerCurrEncumbrance;     // 00
		float playerMaxEncumbrance;      // 04
		float containerCurrEncumbrance;  // 08
		float containerMaxEncumbrance;   // 0C
	};
	static_assert(sizeof(DisableHeavyItemsFunc) == 0x10);

	struct InventoryUserUIInterfaceEntry
	{
	public:
		// members
		InventoryInterface::Handle      invHandle;   // 00
		BSTSmallArray<std::uint16_t, 4> stackIndex;  // 08
	};
	static_assert(sizeof(InventoryUserUIInterfaceEntry) == 0x20);

	class __declspec(novtable) InventoryUserUIInterface :
		public BSTEventSource<InvInterfaceStateChangeEvent>  // 00
	{
	public:
		// members
		ObjectRefHandle                         inventoryRef;    // 58
		BSTArray<InventoryUserUIInterfaceEntry> stackedEntries;  // 60
		bool                                    entriesInvalid;  // 78
	};
	static_assert(sizeof(InventoryUserUIInterface) == 0x80);

	class __declspec(novtable) ContainerMenuBase :
		public GameMenuBase,                                // 000
		public BSTEventSink<InvInterfaceStateChangeEvent>,  // 0E0
		public BSTEventSink<MenuOpenCloseEvent>             // 0E8
	{
	public:
		static constexpr auto RTTI{ RTTI::ContainerMenuBase };
		static constexpr auto VTABLE{ VTABLE::ContainerMenuBase };
		class IValidFunc;

		class __declspec(novtable) FXQuantityMenu :
			public BSGFxShaderFXTarget  // 000
		{
		public:
			// members
			BSGFxShaderFXTarget label;                  // 0B0
			BSGFxShaderFXTarget value;                  // 160
			BSGFxShaderFXTarget quantityBracketHolder;  // 210
		};
		static_assert(sizeof(FXQuantityMenu) == 0x2C0);

		struct ItemSorter
		{
		public:
			enum class SORT_ON_FIELD
			{
				kAlphabetical = 0,
				kDamage = 1,
				kRateOfFire = 2,
				kRange = 3,
				kAccuracy = 4,
				kValue = 5,
				kWeight = 6,
			};

			void IncrementSort()
			{
				using func_t = decltype(&ItemSorter::IncrementSort);
				static REL::Relocation<func_t> func{ REL::VariantID(1307263, 2222848, 0xB2A7C0) };
				return func(this);
			}

			void SetTab(std::uint32_t a_tab)
			{
				currentTab = a_tab;
			}

			// members
			REX::EnumSet<SORT_ON_FIELD, std::uint32_t> currentSort[14];  // 00
			std::uint32_t                              currentTab;       // 38
		};
		static_assert(sizeof(ItemSorter) == 0x3C);

		// override
		virtual void Call(const Params&) override;                                    // 01
		virtual void MapCodeObjectFunctions() override;                               // 02
		virtual void AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04
		virtual void PreDisplay() override;                                           // 05

		// add
		virtual void                                 ConfirmInvestment() { return; }                                                                                                                          // 14
		virtual void                                 DoItemTransfer(std::uint32_t a_itemIndex, std::uint32_t a_count, bool a_fromContainer) = 0;                                                              // 15
		virtual bool                                 GetDisplayBarterValues() { return false; }                                                                                                               // 16
		virtual bool                                 GetCanEquipItem([[maybe_unused]] std::uint32_t a_itemIndex, [[maybe_unused]] bool a_inContainer) { return false; }                                       // 17
		virtual bool                                 GetIsItemEquipped([[maybe_unused]] std::uint32_t a_itemIndex, [[maybe_unused]] bool a_inContainer) { return false; }                                     // 18
		virtual void                                 ToggleItemEquipped([[maybe_unused]] std::uint32_t a_itemIndex, [[maybe_unused]] bool a_inContainer) { return; }                                          // 19
		virtual std::uint32_t                        GetItemValue(std::uint32_t a_itemIndex, bool a_inContainer);                                                                                             // 1A
		virtual const InventoryUserUIInterfaceEntry* GetInventoryItemByListIndex(bool a_inContainer, std::uint32_t a_index);                                                                                  // 1B
		virtual void                                 PopulateMenuObj(const ObjectRefHandle& a_inventoryRef, const InventoryUserUIInterfaceEntry& a_entry, Scaleform::GFx::Value& a_menuObj) = 0;              // 1C
		virtual void                                 SetMenuSuppressed(bool a_suppressed);                                                                                                                    // 1D
		virtual void                                 UpdateEncumbranceAndCaps(bool a_inContainer, std::int32_t a_capsDifferential);                                                                           // 1E
		virtual void                                 UpdateItemPickpocketInfo([[maybe_unused]] std::int32_t a_index, [[maybe_unused]] bool a_inContainer, [[maybe_unused]] std::int32_t a_count) { return; }  // 1F
		virtual void                                 UpdateList(bool a_inContainer) = 0;                                                                                                                      // 20

		void SetMessageBoxMode(bool a_messageBoxMode)
		{
			if (menuObj.IsObject() && menuObj.HasMember("messageBoxIsActive"sv)) {
				menuObj.SetMember("messageBoxIsActive"sv, a_messageBoxMode);
			}
		}

		/**
		 * Fills one side's list with the items a_valid lets through: all of them, or only those in a_partial, which it empties.
		 * UpdateList calls it; hook it to filter a container's list.
		 */
		void UpdateList_Helper(InventoryUserUIInterface& a_inventory, BSTArray<const TESBoundObject*>& a_partial, Scaleform::GFx::Value& a_list, IValidFunc& a_valid, bool a_inContainer)
		{
			using func_t = decltype(&ContainerMenuBase::UpdateList_Helper);
			static REL::Relocation<func_t> func{ REL::RelocationID(980079, 2222869) };  // VR: checked
			return func(this, a_inventory, a_partial, a_list, a_valid, a_inContainer);
		}

		/**
		 * Makes a reference the container the menu shows, in containerRef and in the container side's inventory.
		 */
		void SetContainerRef(const ObjectRefHandle& a_container)
		{
			using func_t = decltype(&ContainerMenuBase::SetContainerRef);
			static REL::Relocation<func_t> func{ REL::RelocationID(679538, 2222851) };  // VR: tested
			return func(this, a_container);
		}

		/**
		 * Whether the player's inventory has the item's object too, by which a menu marks what the player has none of.
		 */
		[[nodiscard]] static bool GetPlayerOwnsItem(const BGSInventoryItem& a_item)
		{
			using func_t = decltype(&ContainerMenuBase::GetPlayerOwnsItem);
			static REL::Relocation<func_t> func{ REL::RelocationID(1529226, 2222854) };  // VR: tested
			return func(a_item);
		}

		// members
		ItemSorter                            containerItemSorter;            // 0F0
		ItemSorter                            playerItemSorter;               // 12C
		msvc::unique_ptr<BSGFxShaderFXTarget> playerBracketBackground_mc;     // 168
		msvc::unique_ptr<BSGFxShaderFXTarget> containerBracketBackground_mc;  // 170
		msvc::unique_ptr<BSGFxShaderFXTarget> containerList_mc;               // 178
		msvc::unique_ptr<BSGFxShaderFXTarget> playerInventory_mc;             // 180
		msvc::unique_ptr<BSGFxShaderFXTarget> containerInventory_mc;          // 188
		msvc::unique_ptr<BSGFxShaderFXTarget> itemCard_mc;                    // 190
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		msvc::unique_ptr<BSGFxShaderFXTarget> messageHolder_mc;  // VR 198
#endif
		msvc::unique_ptr<FXQuantityMenu>               quantityMenu_mc;             // 198, VR 1A0
		InventoryUserUIInterface                       playerInv;                   // 1A0, VR 1A8
		InventoryUserUIInterface                       containerInv;                // 220, VR 228
		Inventory3DManager                             inv3DModelManager;           // 2A0, VR 2B0
		BSTArray<const TESBoundObject*>                partialPlayerUpdateList;     // 3E0, VR 400
		BSTArray<const TESBoundObject*>                partialContainerUpdateList;  // 3F8, VR 418
		REX::EnumSet<ContainerMenuMode, std::uint32_t> menuMode;                    // 410, VR 430
		Rumble::AutoRumblePause                        autoRumblePause;             // 414, VR 434
		DisableHeavyItemsFunc                          disableHeavyFunc;            // 418, VR 438
		ObjectRefHandle                                containerRef;                // 428, VR 448
		bool                                           suppressed;                  // 42C, VR 44C
		bool                                           menuOpening;                 // 42D, VR 44D
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool unk44E;  // VR 44E
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(ContainerMenuBase, playerInv) == 0x1A8);
	static_assert(offsetof(ContainerMenuBase, partialPlayerUpdateList) == 0x400);
	static_assert(sizeof(ContainerMenuBase) == 0x450);
#else
	static_assert(sizeof(ContainerMenuBase) == 0x430);
#endif

	class __declspec(novtable) ContainerMenu :
		public ContainerMenuBase  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::ContainerMenu };
		static constexpr auto VTABLE{ VTABLE::ContainerMenu };
		static constexpr auto MENU_NAME{ "ContainerMenu"sv };

		// override
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                                                                                                    // 03
		virtual void               DoItemTransfer(std::uint32_t a_itemIndex, std::uint32_t a_count, bool a_fromContainer) override;                                                  // 15
		virtual bool               GetCanEquipItem(std::uint32_t a_itemIndex, bool a_inContainer) override;                                                                          // 17
		virtual bool               GetIsItemEquipped(std::uint32_t a_itemIndex, bool a_inContainer) override;                                                                        // 18
		virtual void               ToggleItemEquipped(std::uint32_t a_itemIndex, bool a_inContainer) override;                                                                       // 19
		virtual void               PopulateMenuObj(const ObjectRefHandle& a_inventoryRef, const InventoryUserUIInterfaceEntry& a_entry, Scaleform::GFx::Value& a_menuObj) override;  // 22
		virtual void               UpdateItemPickpocketInfo(std::int32_t a_index, bool a_inContainer, std::int32_t a_count) override;                                                // 25
		virtual void               UpdateList(bool a_inContainer) override;                                                                                                          // 26

		// Opens the menu on a container or an actor, without the activation's checks. Mode 0 loots; taking becomes stealing by itself.
		static void OpenContainerMenu(TESObjectREFR& a_container, ContainerMenuMode a_mode, bool a_animatingOpen)
		{
			using func_t = decltype(&ContainerMenu::OpenContainerMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(1105206, 2248608) };  // VR: tested
			return func(a_container, a_mode, a_animatingOpen);
		}

		/**
		 * Takes the container's items into the player's inventory and closes the menu. VR does it over the next frames, as a
		 * queued job (PreProcessPosesJobs), and ignores a call while one runs.
		 */
		void TakeAllItems()
		{
			using func_t = decltype(&ContainerMenu::TakeAllItems);
			static REL::Relocation<func_t> func{ REL::VariantID(1323703, 2248619, 0x12E71E0) };  // VR: checked
			return func(this);
		}

		/**
		 * Moves all of the player's junk to the container, as the button "store all junk" does. VR's menu has no such button and no
		 * such function: don't call it there.
		 */
		void StoreAllJunk()
		{
			using func_t = decltype(&ContainerMenu::StoreAllJunk);
			static REL::Relocation<func_t> func{ REL::VariantID(73456, 2248620, 0) };  // VR: broken (VR has none)
			return func(this);
		}

		/**
		 * Whether giving that item to the one pickpocketed plants a live explosive on them.
		 */
		[[nodiscard]] bool ShouldPlantExplosiveWeapon(const BGSInventoryItem& a_item)
		{
			using func_t = decltype(&ContainerMenu::ShouldPlantExplosiveWeapon);
			static REL::Relocation<func_t> func{ REL::RelocationID(177585, 2248623) };  // VR: tested
			return func(this, a_item);
		}

		// members
		msvc::unique_ptr<BSGFxShaderFXTarget> pickpocketInfo_mc;         // 430, VR 450
		std::uint32_t                         valueStolenFromContainer;  // 438, VR 458
		bool                                  containerAccessed;         // 43C, VR 45C
		bool                                  addedTempItems;            // 43D, VR 45D
		bool                                  plantedExplosiveWeapon;    // 43E, VR 45E
		bool                                  containerIsAnimatingOpen;  // 43F, VR 45F
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint32_t                           unk460;  // VR 460
		std::uint32_t                           unk464;  // VR 464 - an index into unk470
		std::uint32_t                           unk468;  // VR 468 - an index into unk470
		BSTArray<InventoryUserUIInterfaceEntry> unk470;  // VR 470
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(ContainerMenu, pickpocketInfo_mc) == 0x450);
	static_assert(sizeof(ContainerMenu) == 0x490);
#else
	static_assert(sizeof(ContainerMenu) == 0x440);
#endif

	class __declspec(novtable) DialogueMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DialogueMenu };
		static constexpr auto VTABLE{ VTABLE::DialogueMenu };
		static constexpr auto MENU_NAME{ "DialogueMenu"sv };

		// Members
		msvc::unique_ptr<BSGFxShaderFXTarget>                   dialogueButtonOBJs[4];
		msvc::unique_ptr<BSGFxShaderFXTarget>                   speechChallengeAnimObj;
		BSTValueEventSink<HUDPerkVaultBoySwfDisplayEvent>       CurrentVBPerk;
		BSTValueEventSource<ShowingDialogueSpeechChallengeAnim> ShowingSpeechChallenge;
		BSTSmartPointer<BSInputEnableLayer>                     inputLayer;
		UserEvents::INPUT_CONTEXT_ID                            CurrentContext;
		bool                                                    IsLookingAtPlayer;
		bool                                                    AreButtonsShown;
	};
	static_assert(sizeof(DialogueMenu) == 0x168);

	namespace DialogueMenuUtils
	{
		/**
		 * Opens the dialogue menu through the UI message queue.
		 */
		inline void OpenMenu()
		{
			using func_t = decltype(&DialogueMenuUtils::OpenMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(1562703, 2249658) };  // VR: tested
			return func();
		}

		/**
		 * Closes the dialogue menu through the UI message queue.
		 */
		inline void CloseMenu()
		{
			using func_t = decltype(&DialogueMenuUtils::CloseMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(764651, 2249659) };  // VR: tested
			return func();
		}

		/**
		 * Plays the Vault Boy animation of a speech challenge on the HUD (a HUDPerkVaultBoyData event).
		 */
		inline void ShowSpeechChallengeAnim()
		{
			using func_t = decltype(&DialogueMenuUtils::ShowSpeechChallengeAnim);
			static REL::Relocation<func_t> func{ REL::RelocationID(868159, 2249665) };  // VR: tested
			return func();
		}

		/**
		 * Sets the text of an answer of the dialogue menu, through the UI message queue. Nothing unless a_button is below 4 and
		 * a_challenge, the speech challenge's level, below 8.
		 */
		inline void SetButtonText(std::uint8_t a_button, const BSStringT<char>& a_text, std::uint8_t a_challenge, bool a_unk4)
		{
			using func_t = decltype(&SetButtonText);
			static REL::Relocation<func_t> func{ REL::RelocationID(643840, 2249662) };  // VR: tested
			return func(a_button, a_text, a_challenge, a_unk4);
		}

		/**
		 * Shows the dialogue menu's answers, through the UI message queue.
		 */
		inline void ShowButtons()
		{
			using func_t = decltype(&ShowButtons);
			static REL::Relocation<func_t> func{ REL::VariantID(191452, 2249663, 0x13395E0) };  // VR: tested
			return func();
		}
	}

	class __declspec(novtable) BarterMenuTentativeInventoryUIInterface :
		public InventoryUserUIInterface  // 00
	{
	public:
	};
	static_assert(sizeof(BarterMenuTentativeInventoryUIInterface) == 0x80);

	class __declspec(novtable) BarterMenu :
		public ContainerMenuBase  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BarterMenu };
		static constexpr auto VTABLE{ VTABLE::BarterMenu };
		static constexpr auto MENU_NAME{ "BarterMenu"sv };

		struct ItemBarterData
		{
		public:
			// members
			BSTHashMap<std::uint32_t, std::int32_t> stackQuantityMap;  // 00
			std::uint32_t                           capsOwedByPlayer;  // 30
		};
		static_assert(sizeof(ItemBarterData) == 0x38);

		// override
		virtual UI_MESSAGE_RESULTS                   ProcessMessage(UIMessage& a_message) override;                                                                                                    // 03
		virtual bool                                 OnButtonEventRelease(const BSFixedString& a_eventName) override;                                                                                  // 0F
		virtual void                                 ConfirmInvestment() override;                                                                                                                     // 14
		virtual void                                 DoItemTransfer(std::uint32_t a_itemIndex, std::uint32_t a_count, bool a_fromContainer) override;                                                  // 15
		virtual bool                                 GetDisplayBarterValues() override;                                                                                                                // 16
		virtual std::uint32_t                        GetItemValue(std::uint32_t a_itemIndex, bool a_inContainer) override;                                                                             // 1A
		virtual const InventoryUserUIInterfaceEntry* GetInventoryItemByListIndex(bool a_inContainer, std::uint32_t a_index) override;                                                                  // 1B
		virtual void                                 PopulateMenuObj(const ObjectRefHandle& a_inventoryRef, const InventoryUserUIInterfaceEntry& a_entry, Scaleform::GFx::Value& a_menuObj) override;  // 1C
		virtual void                                 SetMenuSuppressed(bool a_suppressed) override;                                                                                                    // 1D
		virtual void                                 UpdateEncumbranceAndCaps(bool a_inContainer, std::int32_t a_capsDifferential) override;                                                           // 1E
		virtual void                                 UpdateList(bool a_inContainer) override;                                                                                                          // 20

		void ClearTradingData()
		{
			using func_t = decltype(&BarterMenu::ClearTradingData);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112285, 2222700) };
			return func(this);
		}

		void CompleteTrade()
		{
			using func_t = decltype(&BarterMenu::CompleteTrade);
			static REL::Relocation<func_t> func{ REL::VariantID(379932, 2222701, 0xB18840) };
			return func(this);
		}

		[[nodiscard]] std::int64_t GetCapsOwedByPlayer()
		{
			using func_t = decltype(&BarterMenu::GetCapsOwedByPlayer);
			static REL::Relocation<func_t> func{ REL::RelocationID(672405, 2222714) };
			return func(this);
		}

		/**
		* Stops the vendor's dialogue and queues the barter menu with it, as Actor.ShowBarterMenu does.
		*/
		static void OpenBarterMenu(Actor& a_vendor)
		{
			using func_t = decltype(&BarterMenu::OpenBarterMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(1391806, 2222699) };  // VR: tested
			return func(a_vendor);
		}

		// members
		BSTHashMap<InventoryInterface::Handle*, ItemBarterData*> barteredItems;              // 430, VR 450
		msvc::unique_ptr<BSGFxShaderFXTarget>                    capsTransferInfo_mc;        // 460, VR 480
		msvc::unique_ptr<BSGFxShaderFXTarget>                    capsTransferBackground_mc;  // 468, VR 488
		ObjectRefHandle                                          vendorChestRef;             // 470, VR 490
		ObjectRefHandle                                          vendorActor;                // 474, VR 494
		BarterMenuTentativeInventoryUIInterface                  playerTentativeInv;         // 478, VR 498
		BarterMenuTentativeInventoryUIInterface                  containerTentativeInv;      // 4F8, VR 518
		bool                                                     confirmingTrade;            // 578, VR 598
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(BarterMenu, capsTransferInfo_mc) == 0x480);
	static_assert(sizeof(BarterMenu) == 0x5A0);
#else
	static_assert(sizeof(BarterMenu) == 0x580);
#endif

	class __declspec(novtable) MessageBoxMenu :
		public GameMenuBase,                      // 00
		public BSTEventSink<MenuModeChangeEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::MessageBoxMenu };
		static constexpr auto VTABLE{ VTABLE::MessageBoxMenu };
		static constexpr auto MENU_NAME{ "MessageBoxMenu"sv };

		class FXMessageBoxMenu;

		// override
		virtual void               Call(const Params&) override;         // 01
		virtual void               MapCodeObjectFunctions() override;    // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage&) override;  // 03

		/**
		 * Presses button a_button of the box on screen, as a click in the movie does: shows the next queued box, then
		 * calls the pressed box's callback with the button.
		 */
		void OnButtonPress(std::uint32_t a_button)
		{
			using func_t = decltype(&MessageBoxMenu::OnButtonPress);
			static REL::Relocation<func_t> func{ REL::VariantID(466970, 2249470, 0x132ADE0, 4486575) };  // VR: tested
			return func(this, a_button);
		}

		void ShowMessage()
		{
			using func_t = decltype(&MessageBoxMenu::ShowMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(442479, 2249469) };
			return func(this);
		}

		// currentMessage on every runtime (1.10.x E8, 1.11.x F0, VR F8): 1.11.x adds a byte at E8 and a dword at F8
		// around it and is 0x100 long, so flat's member below is right on 1.10.x only.
		[[nodiscard]] MessageBoxData*& GetCurrentMessage() noexcept { return REL::RelocateMember<MessageBoxData*>(this, CurrentMessageOffset()); }

		[[nodiscard]] MessageBoxData* const& GetCurrentMessage() const noexcept { return REL::RelocateMember<MessageBoxData* const>(this, CurrentMessageOffset()); }

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool  unkE8;  // VR E8
		void* unkF0;  // VR F0 - ref-counted
#endif
		MessageBoxData* currentMessage;  // E8, VR F8

	private:
		[[nodiscard]] static std::ptrdiff_t CurrentMessageOffset() noexcept
		{
			return REL::Module::IsVR() ? 0xF8 : (REL::Module::IsAE() ? 0xF0 : 0xE8);
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(MessageBoxMenu) == 0x100);
#else
	static_assert(sizeof(MessageBoxMenu) == 0xF0);
#endif

	class __declspec(novtable) WorkbenchMenuBase :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::WorkbenchMenuBase };
		static constexpr auto VTABLE{ VTABLE::WorkbenchMenuBase };

		// What the movie calls (Call's userData); ExamineMenu's own start at 9.
		enum class CodeObjectFunction : std::uint32_t
		{
			kRegisterComponents = 0,
			kPlaySound = 1,
			kStartAnimation = 2,
			kConfirmBuild = 3,
			kStartBuildConfirm = 4,
			kCancelConfirm = 5,
			kHideMenu = 6,
			kSendTutorialEvent = 7,
			kOnAlternateButton = 8
		};

		enum class HighlightMode
		{
			kModMenu,
			kAll,
			kWorld
		};

		struct InitParams
		{
		public:
			F4_HEAP_REDEFINE_NEW(InitParams);

			InitParams();

			// members; CHANGED: inspectMode false and showFeaturedItemMessage true, the engine constructor's defaults
			ObjectRefHandle            workbenchFurniture;               // 00
			ObjectRefHandle            inventorySource;                  // 04
			InventoryInterface::Handle item{ 0xFFFFFFFF };               // 08
			NiPointer<Actor>           actor{ nullptr };                 // 10
			std::uint32_t              stack{ 0 };                       // 18
			bool                       inspectMode{ false };             // 1C
			bool                       inspectingSingleItem{ false };    // 1D
			bool                       inspectingFeaturedItem{ false };  // 1E
			bool                       showFeaturedItemMessage{ true };  // 1F
			bool                       botCompanion{ false };            // 20
		};
		static_assert(sizeof(InitParams) == 0x28);

		struct ModChoiceData
		{
		public:
			// members
			union
			{
				BGSMod::Attachment::Mod* mod;
				TESBoundObject*          object;
			};                                                                              // 00
			const BGSConstructibleObject*                                   recipe;         // 08
			BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* requiredItems;  // 10
			BSTArray<BSTTuple<BGSPerk*, std::uint32_t>>                     requiredPerks;  // 18
			std::uint8_t                                                    rank;           // 30
			std::uint8_t                                                    index;          // 31
		};
		static_assert(sizeof(ModChoiceData) == 0x38);

		virtual ~WorkbenchMenuBase();  // 00

		// override (GameMenuBase)
		virtual void Call(const Params&) override;                                                               // 01
		virtual void MapCodeObjectFunctions() override;                                                          // 02
		virtual void PreDisplay() override;                                                                      // 05
		virtual void OnMenuStackChanged(const BSFixedString& a_topMenuName, bool a_passesTopMenuTest) override;  // 09

		// override (BSInputEventUser)
		virtual bool ShouldHandleEvent(const InputEvent*) override;       // 01
		virtual void OnThumbstickEvent(const ThumbstickEvent*) override;  // 04
		virtual void OnCursorMoveEvent(const CursorMoveEvent*) override;  // 05
		virtual void OnButtonEvent(const ButtonEvent*) override;          // 08

		// add
		virtual void                 OnHideMenu();                                 // 14
		virtual void                 UpdateMenu();                                 // 15
		virtual void                 BuildCanceled();                              // 16
		virtual void                 BuildConfirmed(bool a_ownerIsWorkbench) = 0;  // 17
		virtual bool                 GetWorkbenchHasInventory();                   // 18
		virtual const ModChoiceData* QCurrentModChoiceData();                      // 19
		virtual void                 ShowBuildFailureMessage();                    // 1A
		virtual bool                 TryCreate() = 0;                              // 1B

		// Fills optimizedAutoBuildInv from the container, sorted as the automatic choice of components takes them.
		void UpdateOptimizedAutoBuildInv()
		{
			using func_t = decltype(&WorkbenchMenuBase::UpdateOptimizedAutoBuildInv);
			static REL::Relocation<func_t> func{ REL::RelocationID(769581, 2224955) };  // VR: tested
			return func(this);
		}

		/**
		* Collects the components the workbench can use.
		*/
		void BuildSharedContainer()
		{
			using func_t = decltype(&WorkbenchMenuBase::BuildSharedContainer);
			static REL::Relocation<func_t> func{ REL::RelocationID(589226, 2224943) };  // VR: tested
			return func(this);
		}

		// members
		NiPointer<TESObjectREFR>                   sharedContainerRef;        // 0E0
		NiPointer<TESObjectREFR>                   workbenchContainerRef;     // 0E8
		BSTArray<NiPointer<TESObjectREFR>>         sharedContainers;          // 0F0
		Inventory3DManager                         inv3DModelManager;         // 110
		BGSInventoryList                           optimizedAutoBuildInv;     // 250
		BSTArray<ModChoiceData>                    modChoiceArray;            // 2D0
		std::uint32_t                              modChoiceIndex;            // 2E8
		std::uint32_t                              lastModChoiceIndex;        // 2EC
		bool                                       repairing;                 // 2F0
		bool                                       queueHide;                 // 2F1
		bool                                       hiding;                    // 2F2
		bool                                       VATSWasEnabled;            // 2F3
		NiPointer<TESObjectREFR>                   workbenchRef;              // 2F8
		BSTSmartPointer<ExtraDataList>             recipeExtraDataList;       // 300
		NiPointer<NiNode>                          item3DGeometry;            // 308
		BSTArray<TESForm*>                         queuedCraftingComponents;  // 310
		std::uint64_t                              soundTimer;                // 328
		REX::EnumSet<HighlightMode, std::uint32_t> highlightMode;             // 330
		Rumble::AutoRumblePause                    autoRumblePause;           // 334
		bool                                       initialized;               // 335
		bool                                       soundsQueued;              // 336
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(WorkbenchMenuBase) == 0x350);
#else
	static_assert(sizeof(WorkbenchMenuBase) == 0x340);
#endif

	class __declspec(novtable) ExamineConfirmMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExamineConfirmMenu };
		static constexpr auto VTABLE{ VTABLE::ExamineConfirmMenu };
		struct InitDataBuild;
		static constexpr auto MENU_NAME{ "ExamineConfirmMenu"sv };

		enum class CONFIRM_TYPE
		{
			kSimple,
			kBuild,
			kScrap,
			kRepairFailure
		};

		class __declspec(novtable) ICallback
		{
		public:
			static constexpr auto RTTI{ RTTI::ExamineConfirmMenu__ICallback };
			static constexpr auto VTABLE{ VTABLE::ExamineConfirmMenu__ICallback };

			ICallback(ExamineMenu* a_thisMenu) :
				thisMenu(a_thisMenu)
			{
				stl::emplace_vtable(this);
			}

			virtual ~ICallback() = default;  // 00

			// add
			virtual void OnAccept() = 0;  // 01

			F4_HEAP_REDEFINE_NEW(ICallback);

			// members
			ExamineMenu* thisMenu;  // 08
		};
		static_assert(sizeof(ICallback) == 0x10);

		class __declspec(novtable) InitData
		{
		public:
			static constexpr auto RTTI{ RTTI::ExamineConfirmMenu__InitData };
			static constexpr auto VTABLE{ VTABLE::ExamineConfirmMenu__InitData };

			InitData(BSFixedString a_confirmQuestion, BSFixedStringCS a_buttonLabel, CONFIRM_TYPE a_confirmType) :
				confirmQuestion(a_confirmQuestion),
				buttonLabel(a_buttonLabel),
				confirmType(a_confirmType)
			{
				stl::emplace_vtable(this);
			}

			virtual ~InitData() = default;  // 00

			F4_HEAP_REDEFINE_NEW(InitData);

			// members
			BSFixedString                            confirmQuestion;                       // 08
			BSFixedStringCS                          buttonLabel;                           // 10
			REX::EnumSet<CONFIRM_TYPE, std::int32_t> confirmType{ CONFIRM_TYPE::kSimple };  // 18
			bool                                     hasCancelButton{ true };               // 1C
		};
		static_assert(sizeof(InitData) == 0x20);

		class __declspec(novtable) InitDataScrap :
			public InitData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ExamineConfirmMenu__InitDataScrap };
			static constexpr auto VTABLE{ VTABLE::ExamineConfirmMenu__InitDataScrap };

			InitDataScrap(const char* a_confirmQuestion, const char* a_buttonLabel, const char* a_scrapSourceName, BSTArray<BSTTuple<TESBoundObject*, std::uint32_t>> a_scrapResults) :
				InitData(a_confirmQuestion, a_buttonLabel, CONFIRM_TYPE::kScrap),
				scrapSourceName(a_scrapSourceName),
				scrapResults(a_scrapResults)
			{
				stl::emplace_vtable(this);
			}

			virtual ~InitDataScrap() = default;  // 00

			F4_HEAP_REDEFINE_NEW(InitDataScrap);

			// members
			BSFixedStringCS                                    scrapSourceName;  // 20
			BSTArray<BSTTuple<TESBoundObject*, std::uint32_t>> scrapResults;     // 28
		};
		static_assert(sizeof(InitDataScrap) == 0x40);

		// Lists what a repair still needs. a_requiredItems has to outlive the menu.
		class __declspec(novtable) InitDataRepairFailure :
			public InitData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ExamineConfirmMenu__InitDataRepairFailure };
			static constexpr auto VTABLE{ VTABLE::ExamineConfirmMenu__InitDataRepairFailure };

			explicit InitDataRepairFailure(const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* a_requiredItems) :
				InitData(CannotRepairMessage(), "$OK", CONFIRM_TYPE::kRepairFailure),
				requiredItems(a_requiredItems)
			{
				stl::emplace_vtable(this);
				hasCancelButton = false;
			}

			virtual ~InitDataRepairFailure() = default;  // 00

			F4_HEAP_REDEFINE_NEW(InitDataRepairFailure);

			// members
			const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>>* requiredItems;        // 20
			BSTHashMap<TESBoundObject*, std::uint32_t>                            availableComponents;  // 28

		private:
			[[nodiscard]] static const char* CannotRepairMessage()
			{
				const auto settings = GameSettingCollection::GetSingleton();
				const auto message = settings ? settings->GetSetting("sCannotRepairMessage") : nullptr;
				return message ? message->GetString().data() : "";
			}
		};
		static_assert(sizeof(InitDataRepairFailure) == 0x58);

		// members
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool unkE0;  // VR E0
#endif
		Scaleform::GFx::Value confirmObj;  // E0, VR E8
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(ExamineConfirmMenu) == 0x108);
#else
	static_assert(sizeof(ExamineConfirmMenu) == 0x100);
#endif

	class __declspec(novtable) ScrapItemCallback :
		public ExamineConfirmMenu::ICallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::__ScrapItemCallback };
		static constexpr auto VTABLE{ VTABLE::__ScrapItemCallback };

		ScrapItemCallback(ExamineMenu* a_thisMenu, std::uint32_t a_itemIndex) :
			ExamineConfirmMenu::ICallback(a_thisMenu),
			itemIndex(a_itemIndex)
		{
			stl::emplace_vtable(this);
		}

		virtual ~ScrapItemCallback() = default;  // 00

		// override
		virtual void OnAccept() override;  // 01

		F4_HEAP_REDEFINE_NEW(ScrapItemCallback);

		// members
		std::uint32_t itemIndex;  // 10
	};
	static_assert(sizeof(ScrapItemCallback) == 0x18);

	// Builds the mod chosen in the menu.
	class __declspec(novtable) ModConfirmCallback :
		public ExamineConfirmMenu::ICallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::__ModConfirmCallback };
		static constexpr auto VTABLE{ VTABLE::__ModConfirmCallback };

		explicit ModConfirmCallback(ExamineMenu* a_thisMenu) :
			ExamineConfirmMenu::ICallback(a_thisMenu)
		{
			stl::emplace_vtable(this);
		}

		virtual ~ModConfirmCallback() = default;  // 00

		// override
		virtual void OnAccept() override;  // 01

		F4_HEAP_REDEFINE_NEW(ModConfirmCallback);
	};
	static_assert(sizeof(ModConfirmCallback) == 0x10);

	// Closes the message of a repair that can't be done.
	class __declspec(novtable) RepairFailureCallback :
		public ExamineConfirmMenu::ICallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::__RepairFailureCallback };
		static constexpr auto VTABLE{ VTABLE::__RepairFailureCallback };

		explicit RepairFailureCallback(ExamineMenu* a_thisMenu) :
			ExamineConfirmMenu::ICallback(a_thisMenu)
		{
			stl::emplace_vtable(this);
		}

		virtual ~RepairFailureCallback() = default;  // 00

		// override
		virtual void OnAccept() override;  // 01

		F4_HEAP_REDEFINE_NEW(RepairFailureCallback);
	};
	static_assert(sizeof(RepairFailureCallback) == 0x10);

	// Builds the robot chosen in the menu.
	class __declspec(novtable) BaseBotConfirmCallback :
		public ExamineConfirmMenu::ICallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::__BaseBotConfirmCallback };
		static constexpr auto VTABLE{ VTABLE::__BaseBotConfirmCallback };

		explicit BaseBotConfirmCallback(ExamineMenu* a_thisMenu) :
			ExamineConfirmMenu::ICallback(a_thisMenu)
		{
			stl::emplace_vtable(this);
		}

		virtual ~BaseBotConfirmCallback() = default;  // 00

		// override
		virtual void OnAccept() override;  // 01

		F4_HEAP_REDEFINE_NEW(BaseBotConfirmCallback);
	};
	static_assert(sizeof(BaseBotConfirmCallback) == 0x10);

	class __declspec(novtable) ExamineMenu :
		public WorkbenchMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExamineMenu };
		static constexpr auto VTABLE{ VTABLE::ExamineMenu };
		class FXExamineMenu;
		static constexpr auto MENU_NAME{ "ExamineMenu"sv };

		enum class INSPECT_MODE_STATE
		{
			kModSlotSelect = 0,
			kSelectNewMod = 1,
			kInvComponentSelect = 2,
			kItemSelect = 3,
			kConfirm = 4
		};

		struct ComponentBuilderFunctor
		{
		public:
			// members
			BSTArray<BSTTuple<BGSComponent*, std::uint8_t>> components;  // 00
			TESObjectMISC*                                  a_object;    // 18
			std::uint32_t                                   a_index;     // 20
		};
		static_assert(sizeof(ComponentBuilderFunctor) == 0x28);

		virtual ~ExamineMenu();  // 00

		// override (WorkbenchMenuBase)
		virtual void               Call(const Params&) override;                                    // 01
		virtual void               MapCodeObjectFunctions() override;                               // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                   // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04
		virtual void               OnHideMenu() override;                                           // 14
		virtual void               BuildConfirmed(bool a_ownerIsWorkbench) override;                // 17
		virtual bool               TryCreate() override;                                            // 1B

		// override (BSInputEventUser)
		virtual bool ShouldHandleEvent(const InputEvent*) override;       // 01
		virtual void OnThumbstickEvent(const ThumbstickEvent*) override;  // 04
		virtual void OnCursorMoveEvent(const CursorMoveEvent*) override;  // 05
		virtual void OnButtonEvent(const ButtonEvent*) override;          // 08

		// add
		virtual EQUIP_TYPE              GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& a_entry);                                                                 // 1C
		virtual void                    ShowCurrent3D();                                                                                                                           // 1D
		virtual TESBoundObject*         GetCurrentObj();                                                                                                                           // 1E
		virtual void                    FindWeaponMods(TESBoundObject* a_object, Scaleform::GFx::Value& a_modList);                                                                // 1F
		virtual void                    BuildPossibleModList(TESBoundObject* a_object);                                                                                            // 20
		virtual void                    SwitchMod(std::int32_t a_index, Scaleform::GFx::Value& a_entryList);                                                                       // 21
		virtual void                    NextItemPart();                                                                                                                            // 22
		virtual void                    PreviousItemPart();                                                                                                                        // 23
		virtual void                    AttachModToPreview(bool a_storeModelPosition);                                                                                             // 24
		virtual BGSObjectInstanceExtra* GetInitialObjectInstanceExtra();                                                                                                           // 25
		virtual BGSObjectInstanceExtra* GetObjectInstanceExtra();                                                                                                                  // 26
		virtual const ExtraDataList*    GetItemExtraDataList();                                                                                                                    // 27
		virtual void                    HighlightWeaponPart();                                                                                                                     // 28
		virtual void                    ResetHighlight();                                                                                                                          // 29
		virtual void                    CreateModdedInventoryItem();                                                                                                               // 2A
		virtual void                    RevertToInventoryItem();                                                                                                                   // 2B
		virtual const char*             GetCurrentName();                                                                                                                          // 2C
		virtual void                    RenameCurrent(const char* a_newName);                                                                                                      // 2D
		virtual void                    UpdateItemCard(bool a_compare);                                                                                                            // 2E
		virtual void                    UpdateItemList(std::int32_t a_indexToSelect);                                                                                              // 2F
		virtual const char*             GetBuildConfirmButtonLabel();                                                                                                              // 30
		virtual void                    GetBuildConfirmQuestion(char* a_buffer, std::uint32_t a_bufferLength);                                                                     // 31
		virtual bool                    GetCanRepairSelectedItem();                                                                                                                // 32
		virtual NiAVObject*             GetCurrent3D();                                                                                                                            // 33
		virtual bool                    GetCurrent3DLoaded();                                                                                                                      // 34
		virtual bool                    GetIsValidInventoryItem(const BGSInventoryItem& a_item, std::uint32_t a_stackID);                                                          // 35
		virtual const char*             GetMenuName();                                                                                                                             // 36
		virtual void                    OnSwitchBaseItem();                                                                                                                        // 37
		virtual void                    PopulateInventoryItemObj(const ObjectRefHandle& a_owner, const InventoryUserUIInterfaceEntry& a_entry, Scaleform::GFx::Value& a_itemObj);  // 38
		virtual void                    RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& a_params);                                                           // 39
		virtual void                    RepairSelectedItem();                                                                                                                      // 3A
		virtual void                    SetFilter();                                                                                                                               // 3B
		virtual void                    SetMouseRotation(bool a_rotation);                                                                                                         // 3C
		virtual void                    ToggleItemEquipped();                                                                                                                      // 3D
		virtual void                    UpdateModSlotList();                                                                                                                       // 3E
		virtual void                    UpdateModChoiceList();                                                                                                                     // 3F
		virtual const char*             GetRankSuffix(std::uint32_t a_rank);                                                                                                       // 40
		virtual bool                    QIgnoreRank();                                                                                                                             // 41
		virtual bool                    ShouldInitToFirstMod();                                                                                                                    // 42
		virtual void                    SetDataForConditionCheck();                                                                                                                // 43
		virtual bool                    AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* a_mod, std::uint8_t a_rank);                                                          // 44
		virtual bool                    ShouldShowModSlot(const BGSKeyword* a_keyword);                                                                                            // 45

		void BuildWeaponScrappingArray()
		{
			using func_t = decltype(&ExamineMenu::BuildWeaponScrappingArray);
			static REL::Relocation<func_t> func{ REL::VariantID(646841, 2223077, 0xB42270) };
			return func(this);
		}

		// Takes what the chosen mod costs out of the player's and the workbench's inventory.
		void ConsumeSelectedItems(bool a_autoBuild, const BGSSoundDescriptorForm* a_consumeSound)
		{
			using func_t = decltype(&ExamineMenu::ConsumeSelectedItems);
			static REL::Relocation<func_t> func{ REL::RelocationID(686586, 2223052) };  // VR: tested
			return func(this, a_autoBuild, a_consumeSound);
		}

		[[nodiscard]] std::uint32_t GetSelectedIndex()
		{
			using func_t = decltype(&ExamineMenu::GetSelectedIndex);
			static REL::Relocation<func_t> func{ REL::RelocationID(776503, 2223022) };
			return func(this);
		}

		void ShowConfirmMenu(ExamineConfirmMenu::InitData* a_data, ExamineConfirmMenu::ICallback* a_callback)
		{
			using func_t = decltype(&ExamineMenu::ShowConfirmMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(443081, 2223081) };
			return func(this, a_data, a_callback);
		}

		/**
		 * Opens the examine menu to look at a stack of a_owner's inventory. With the Pip-Boy open it closes that first, and the
		 * Pip-Boy opens it then. The game passes true for the three flags when an item is added.
		 */
		static void ShowInspectMenu(const ObjectRefHandle& a_owner, const InventoryInterface::Handle& a_item, std::uint32_t a_stackID, bool a_unk4, bool a_unk5, bool a_unk6)
		{
			using func_t = decltype(&ExamineMenu::ShowInspectMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(453340, 2223010) };  // VR: tested
			return func(a_owner, a_item, a_stackID, a_unk4, a_unk5, a_unk6);
		}

		/**
		 * Scraps one of the item a_index of the list, as the bench's scrap button does once confirmed: the components go to the
		 * player and the lists are filled anew.
		 */
		void ScrapItem(std::uint32_t a_index)
		{
			using func_t = decltype(&ExamineMenu::ScrapItem);
			static REL::Relocation<func_t> func{ REL::VariantID(1016080, 2223003, 0xB39680) };  // VR: checked
			return func(this, a_index);
		}

		/**
		 * Whether the player may build an object mod: checks the recipe's conditions and that the materials are there.
		 * The second argument callers pass isn't read.
		 */
		[[nodiscard]] bool CheckRequirements(const WorkbenchMenuBase::ModChoiceData& a_choice)
		{
			using func_t = decltype(&ExamineMenu::CheckRequirements);
			static REL::Relocation<func_t> func{ REL::RelocationID(1484640, 2223051) };  // VR: checked
			return func(this, a_choice);
		}

		// members
		ComponentBuilderFunctor                            componentFunctor;     // 340, VR 350
		REX::EnumSet<INSPECT_MODE_STATE, std::uint32_t>    inspectModeState;     // 368, VR 378
		ObjectRefHandle                                    inventorySource;      // 36C, VR 37C
		InventoryUserUIInterface                           invInterface;         // 370, VR 380
		InventoryInterface::Handle                         modItem;              // 3F0, VR 400
		std::uint32_t                                      modStack;             // 3F4, VR 404
		BSTHashMap<std::uint32_t, std::uint32_t>           scrappableItemsMap;   // 3F8, VR 408
		BSTArray<BSTTuple<TESBoundObject*, std::uint32_t>> scrappingArray;       // 428, VR 438
		BSTArray<BSTTuple<NiAVObject*, BGSKeyword const*>> slotObjects;          // 440, VR 450
		BSTSmartPointer<ExtraDataList>                     extraDataList;        // 458, VR 468
		std::uint32_t                                      slotObjectIndex;      // 460, VR 470
		Scaleform::GFx::Value                              buttonAnimBase;       // 468, VR 478
		Scaleform::GFx::Value                              itemList;             // 488, VR 498
		Scaleform::GFx::Value                              itemNameTextField;    // 4A8, VR 4B8
		Scaleform::GFx::Value                              itemInfoList;         // 4C8, VR 4D8
		Scaleform::GFx::Value                              modChoiceList;        // 4E8, VR 4F8
		Scaleform::GFx::Value                              modSlotList;          // 508, VR 518
		Scaleform::GFx::Value                              currentModsList;      // 528, VR 538
		BGSInventoryItem                                   moddedInventoryItem;  // 548, VR 558
		bool                                               queueItemHighlight;   // 558, VR 568
		float                                              zoomDistance;         // 55C, VR 56C
		float                                              lastFrameDelta;       // 560, VR 570
		float                                              menuCursorLeftPct;    // 564, VR 574
		float                                              menuCursorRightPct;   // 568, VR 578
		float                                              menuCursorTopPct;     // 56C, VR 57C
		float                                              menuCursorBottomPct;  // 570, VR 580
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		void* unk588[13];  // VR 588
		void* unk5F0;      // VR 5F0
		bool  unk5F8;      // VR 5F8
		bool  unk5F9;      // VR 5F9
#endif
		BSTArray<BGSComponent*>             queuedSoundArray;                    // 578, VR 600
		std::byte                           attachPointSource3D[0x598 - 0x590];  // 590, VR 618 - TODO
		const BGSMod::Attachment::Mod*      nullMod;                             // 598, VR 620
		Scaleform::GFx::Value               requirementsList;                    // 5A0, VR 628
		Scaleform::GFx::Value               itemSelectList;                      // 5C0, VR 648
		const BGSKeyword*                   keyword;                             // 5E0, VR 668 - set only while highlightStoredItem is
		bool                                queueChangeCameraPosition;           // 5E8, VR 670
		bool                                returnToInspect;                     // 5E9, VR 671
		bool                                highlightStoredItem;                 // 5EA, VR 672
		bool                                textEntry;                           // 5EB, VR 673
		bool                                virtualKeyboardPendingEvt;           // 5EC, VR 674
		bool                                inspectMode;                         // 5ED, VR 675
		bool                                inspectingSingleItem;                // 5EE, VR 676
		bool                                inspectingFeaturedItem;              // 5EF, VR 677
		bool                                showFeaturedItemMessage;             // 5F0, VR 678
		char                                renameItemTo[260];                   // 5F1, VR 679
		char                                renameItemCancelState[260];          // 6F5, VR 77D
		BSTSmartPointer<BSInputEnableLayer> inputLayer;                          // 800, VR 888
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(ExamineMenu, queuedSoundArray) == 0x600);
	static_assert(offsetof(ExamineMenu, inputLayer) == 0x888);
	static_assert(sizeof(ExamineMenu) == 0x890);
#else
	static_assert(sizeof(ExamineMenu) == 0x810);
#endif

	// What a load tells the LoadingMenu.
	class __declspec(novtable) LoadingMenuData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadingMenuData };
		static constexpr auto VTABLE{ VTABLE::LoadingMenuData };

		// members
		BSFixedString action;    // 18
		BGSLocation*  location;  // 20
		bool          interior;  // 28
	};
	static_assert(sizeof(LoadingMenuData) == 0x30);

	class __declspec(novtable) LoadingMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadingMenu };
		static constexpr auto VTABLE{ VTABLE::LoadingMenu };
		static constexpr auto MENU_NAME{ "LoadingMenu"sv };

		virtual ~LoadingMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                                     // 01
		virtual void               MapCodeObjectFunctions() override;                                // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                    // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;   // 04
		virtual bool               OnButtonEventRelease(const BSFixedString& a_eventName) override;  // 0F

		// override (BSInputEventUser)
		virtual bool ShouldHandleEvent(const InputEvent*) override;       // 01
		virtual void OnThumbstickEvent(const ThumbstickEvent*) override;  // 04
		virtual void OnButtonEvent(const ButtonEvent*) override;          // 08

		/**
		 * Sorts the loading screens whose conditions hold into two lists: all of them, and those with a model. 1.10.984
		 * and later have this inlined in CollectLoadScreens' loop over the forms, so only 1.10.163 and VR have the call.
		 */
		struct LoadScreenCandidates
		{
		public:
			// members
			LoadingMenu*                  menu;                        // 00
			std::uint32_t*                numNonDefaultScreens;        // 08
			BSScrapArray<TESLoadScreen*>* artCandidates;               // 10
			BSTArray<TESLoadScreen*>*     validScreens;                // 18
			std::uint32_t                 numNonDefaultArtCandidates;  // 20
		};
		static_assert(sizeof(LoadScreenCandidates) == 0x28);

		// Adds every loading screen whose conditions hold now to the candidates.
		static void CollectLoadScreens(LoadScreenCandidates& a_candidates);

		// Chooses validScreens and artScreen for the place being loaded.
		void PopulateLoadScreens()
		{
			using func_t = decltype(&LoadingMenu::PopulateLoadScreens);
			static REL::Relocation<func_t> func{ REL::VariantID(316170, 2249232, 0x1315C00) };  // VR: checked
			return func(this);
		}

		// The console's TestLoadingMenu: loads the player's place again and shows the screens one after the other.
		static void StartTestingLoadMenu()
		{
			using func_t = decltype(&LoadingMenu::StartTestingLoadMenu);
			static REL::Relocation<func_t> func{ REL::VariantID(933696, 2249224, 0x1314AE0) };  // VR: tested
			return func();
		}

		/**
		 * Draws one frame of the loading screen: the thread that loads calls it. The engine's own loop's draw step.
		 */
		static void Render()
		{
			using func_t = decltype(&LoadingMenu::Render);
			static REL::Relocation<func_t> func{ REL::VariantID(135719, 2249225, 0x1314B70) };  // VR: checked
			return func();
		}

		// members
		BGSLocation*             loadLocation;                      // 0E0
		TESLoadScreen*           artScreen;                         // 0E8
		std::byte                upgrader[0x10];                    // 0F0 - TODO
		BSTArray<TESLoadScreen*> validScreens;                      // 100
		ModelDBHandle            foregroundModel;                   // 118
		NiAVObject*              zoomTarget;                        // 120
		ImageSpaceLUTData        LUT;                               // 128
		std::uint32_t            numNonDefaultScreens;              // 198
		float                    modelAggregateRotation;            // 19C
		float                    modelMinAggregateRotation;         // 1A0
		float                    modelMaxAggregateRotation;         // 1A4
		float                    frameTimeDelta;                    // 1A8
		float                    currentZoom;                       // 1AC
		float                    minZoom;                           // 1B0
		float                    maxZoom;                           // 1B4
		float                    horizontalBound;                   // 1B8
		float                    verticalBound;                     // 1BC
		float                    verticalBoundOffset;               // 1BC
		alignas(0x10) NiMatrix3 initialRotation;                    // 1D0
		NiPoint2                    calcedPanMaxima;                // 200
		NiPoint2                    calcedPanMinima;                // 208
		std::uint64_t               lastAdvanceMovieTime;           // 210
		std::uint64_t               lastUserInteractTime;           // 218
		std::uint64_t               lastPanTime;                    // 220
		std::uint64_t               lastRotationTime;               // 228
		std::uint64_t               lastZoomTime;                   // 230
		BSSoundHandle               rotationSoundLoop;              // 238
		BSSoundHandle               zoomSoundLoop;                  // 240
		const BGSModelMaterialSwap* modelMaterialSwap;              // 248
		NiPoint3                    modelInitialRotation;           // 250
		NiPoint3                    modelTranslationOffset;         // 25C
		float                       modelScale;                     // 268
		std::uint32_t               numFrames;                      // 26C
		bool                        loadingIntoInterior;            // 270
		bool                        menuAdded;                      // 271
		bool                        leftButtonDown;                 // 272
		bool                        rightButtonDown;                // 273
		bool                        allowRotation;                  // 274
		bool                        autoRotate;                     // 275
		bool                        autoRotateInvert;               // 276
		bool                        holoMode;                       // 277
		bool                        loadScreenShown;                // 278
		bool                        leftStickReady;                 // 279
		bool                        rightStickReady;                // 27A
		bool                        leftStickWasPreviouslyActive;   // 27B
		bool                        rightStickWasPreviouslyActive;  // 27C
		bool                        modelRequested;                 // 27D
		bool                        PCKeysDebounced;                // 27E
	};
	static_assert(sizeof(LoadingMenu) == 0x280);

	class __declspec(novtable) LockpickingMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LockpickingMenu };
		static constexpr auto VTABLE{ VTABLE::LockpickingMenu };
		static constexpr auto MENU_NAME{ "LockpickingMenu"sv };

		virtual ~LockpickingMenu();  // 00

		// override (GameMenuBase)
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                    // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;   // 04
		virtual bool               OnButtonEventRelease(const BSFixedString& a_eventName) override;  // 0F

		// override (BSInputEventUser)
		virtual bool ShouldHandleEvent(const InputEvent*) override;       // 01
		virtual void OnThumbstickEvent(const ThumbstickEvent*) override;  // 04
		virtual void OnMouseMoveEvent(const MouseMoveEvent*) override;    // 06
		virtual void OnButtonEvent(const ButtonEvent*) override;          // 08

		static void OpenLockpickingMenu(TESObjectREFR* a_lockedRef)
		{
			using func_t = decltype(&LockpickingMenu::OpenLockpickingMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(129892, 2249263) };
			return func(a_lockedRef);
		}

		/**
		 * Shows the lock's level and the number of bobby pins. Only while a lock is picked: without one it crashes.
		 */
		void SendLockInfoToMenu()
		{
			using func_t = decltype(&LockpickingMenu::SendLockInfoToMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(1256681, 2249267) };  // VR: tested
			return func(this);
		}

		// Wears the bobby pin, and breaks it when it has no strength left.
		void DamageLockpick()
		{
			using func_t = decltype(&LockpickingMenu::DamageLockpick);
			static REL::Relocation<func_t> func{ REL::VariantID(1118991, 2249275, 0x131D110) };  // VR: tested
			return func(this);
		}

		/**
		 * Turns the pick by a_delta (subtracted from pickAngle, clamped to the lock's range) and plays its animation.
		 */
		void RotateLockpick(float a_delta)
		{
			using func_t = decltype(&LockpickingMenu::RotateLockpick);
			static REL::Relocation<func_t> func{ REL::RelocationID(811970, 2249276) };  // VR: tested
			return func(this, a_delta);
		}

		/**
		 * Whether someone sees the player at a lock that isn't his; raises the alarm then.
		 */
		bool CheckForLockpickingCrime()
		{
			using func_t = decltype(&LockpickingMenu::CheckForLockpickingCrime);
			static REL::Relocation<func_t> func{ REL::RelocationID(967686, 2249281) };  // VR: tested
			return func(this);
		}

		/**
		 * Picks the angle the lock opens at and how wide it is, by the lock's level, the player's perception and perks. Hook it to
		 * change either.
		 */
		void CreateSweetSpot()
		{
			using func_t = decltype(&LockpickingMenu::CreateSweetSpot);
			static REL::Relocation<func_t> func{ REL::RelocationID(99345, 2249268) };  // VR: tested
			return func(this);
		}

		/**
		 * When the lock gave way, in milliseconds since the system's start; 0 while it hasn't.
		 */
		[[nodiscard]] static std::uint64_t& GetUnlockTime()
		{
			static REL::Relocation<std::uint64_t*> data{ REL::VariantID(970683, 2701602, 0x5B3D298) };  // VR: checked
			return *data;
		}

		/**
		 * The reference whose lock is picked, or null.
		 */
		[[nodiscard]] static TESObjectREFR*& GetTarget()
		{
			static REL::Relocation<TESObjectREFR**> data{ REL::VariantID(1190207, 2701603, 0x5B3D290) };  // VR: checked
			return *data;
		}

		/**
		 * Turns the lock by the input of this frame, 0 when there is none: the pick wears, or the lock opens.
		 */
		void RotateLockInputHelper(float a_input)
		{
			using func_t = decltype(&LockpickingMenu::RotateLockInputHelper);
			static REL::Relocation<func_t> func{ REL::VariantID(888257, 2249280, 0x131DF10) };  // VR: checked
			return func(this, a_input);
		}

		// members
		NiMatrix3             origPickRotate;           // 0E0
		NiPoint3              origPickTranslate;        // 110
		NiControllerManager*  lockAnimManager;          // 120
		NiControllerSequence* lockIntroAnim;            // 128
		NiControllerSequence* lockRotateAnim;           // 130
		NiControllerManager*  pickAnimManager;          // 138
		NiControllerSequence* pickIntroAnim;            // 140
		NiControllerSequence* pickBendAnim;             // 148
		NiControllerSequence* pickBreakAnim;            // 150
		NiControllerSequence* currPickAnim;             // 158
		NiControllerSequence* currLockAnim;             // 160
		void*                 lockModel;                // 168
		void*                 pickModel;                // 170
		NiPointer<NiNode>     lockRoot;                 // 178
		float                 currPickAnimElapsedSecs;  // 180
		float                 currLockAnimElapsedSecs;  // 184
		float                 pickAngle;                // 188
		float                 lockAngle;                // 18C
		float                 lockDamagePickAngle;      // 190
		float                 pickBreakSecs;            // 194
		BSSoundHandle         pickTensionSound;         // 198
		float                 sweetSpotCenter;          // 1A0
		float                 sweetSpotLength;          // 1A4
		float                 partialPickLength;        // 1A8
		std::uint32_t         picksBroken;              // 1AC
		bool                  modelsInit;               // 1B0
		bool                  animating;                // 1B1
		bool                  turningLock;              // 1B2
		bool                  menuCleanedUp;            // 1B3
		bool                  tutorialMenuOpening;      // 1B4
		bool                  crimeDetected;            // 1B5
		bool                  VATSWasEnabled;           // 1B6
		bool                  VATSDepthTestMask;        // 1B7
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint32_t unk1B8;  // VR 1B8
#endif
	};
	static_assert(sizeof(LockpickingMenu) == 0x1C0);

	class __declspec(novtable) SitWaitMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SitWaitMenu };
		static constexpr auto VTABLE{ VTABLE::SitWaitMenu };
		static constexpr auto MENU_NAME{ "SitWaitMenu"sv };

		virtual ~SitWaitMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                                                               // 01
		virtual void               MapCodeObjectFunctions() override;                                                          // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                                              // 03
		virtual void               OnMenuStackChanged(const BSFixedString& a_topMenuName, bool a_passesTopMenuTest) override;  // 09

		/**
		 * Shows SitWaitMenu for a sittable furniture (no workbench, not a bed) and remembers it; nothing for another
		 * reference or the one it shows already.
		 */
		static void OnEnterFurniture(const ObjectRefHandle& a_handle)
		{
			using func_t = decltype(&SitWaitMenu::OnEnterFurniture);
			static REL::Relocation<func_t> func{ REL::RelocationID(562238, 2249503) };  // VR: checked
			return func(a_handle);
		}

		/**
		 * Hides SitWaitMenu and forgets the furniture OnEnterFurniture showed it for; nothing without one. VR first deals
		 * with an open SleepWaitMenu and its own seated state.
		 */
		static void OnExitFurniture()
		{
			using func_t = decltype(&SitWaitMenu::OnExitFurniture);
			static REL::Relocation<func_t> func{ REL::VariantID(454795, 2249504, 0x132CC10) };  // VR: checked
			return func();
		}

		// members
		BSTArray<BSFixedString> overridingMenus;  // E0
	};
	static_assert(sizeof(SitWaitMenu) == 0xF8);

	namespace REFREventCallbacks
	{
		class IEventCallback :
			public BSIntrusiveRefCounted  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::REFREventCallbacks__IEventCallback };
			static constexpr auto VTABLE{ VTABLE::REFREventCallbacks__IEventCallback };

			virtual ~IEventCallback();  // 00

			// add
			virtual void                 operator()() = 0;                  // 01
			virtual bool                 Save(BSStorage& a_storage);        // 02
			virtual const BSFixedString* GetType() = 0;                     // 03
			virtual bool                 Load(const BSStorage& a_storage);  // 04
		};
		static_assert(sizeof(IEventCallback) == 0x10);
	}

	class __declspec(novtable) TerminalMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TerminalMenu };
		static constexpr auto VTABLE{ VTABLE::TerminalMenu };
		static constexpr auto MENU_NAME{ "TerminalMenu"sv };

		enum class Mode
		{
			kInit = 0x0,
			kHack = 0x1,
			kLogin = 0x2,
			kList = 0x3,
			kText = 0x4,
			kImage = 0x5,
			kHolotape = 0x6,
			kWaitingForPapyrus = 0x7,
		};

		struct ListItem
		{
		public:
			// members
			const void*        menuItem;  // 00 - BGSTerminal::MenuItem*
			const BGSTerminal* terminal;  // 08
		};
		static_assert(sizeof(ListItem) == 0x10);

		virtual ~TerminalMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                                     // 01
		virtual void               MapCodeObjectFunctions() override;                                // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                    // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;   // 04
		virtual bool               CanHandleWhenDisabled(const ButtonEvent* a_event) override;       // 0E
		virtual bool               OnButtonEventRelease(const BSFixedString& a_eventName) override;  // 0F

		// override (BSInputEventUser)
		virtual bool ShouldHandleEvent(const InputEvent* a_event) override;  // 01
		virtual void OnButtonEvent(const ButtonEvent* a_event) override;     // 08

		// members
		Scaleform::GFx::Value                               menuElements[6];             // 0E0
		BSTArray<ListItem>                                  menuItemList;                // 1A0
		BSTArray<NiPointer<NiAVObject>>                     culledObjects;               // 1B8
		BSTArray<BGSTerminal*>                              history;                     // 1D0
		BSTHashMap<void*, std::uint32_t>                    lastSelectionMap;            // 1E8
		BSTSmartPointer<REFREventCallbacks::IEventCallback> terminalRunResultsCallback;  // 218
		BSScaleformExternalTexture                          displayImage;                // 220
		BSSoundHandle                                       charScrollLoop;              // 238
		REX::EnumSet<Mode, std::uint32_t>                   mode;                        // 240
		std::uint64_t                                       soundMark;                   // 248
		std::uint64_t                                       responseTextTimeout;         // 250
		std::uint64_t                                       loginTextTimeout;            // 258
		bool                                                autoEjectHolotapeOnExit;     // 260
		bool                                                cancelPressRegistered;       // 261
		bool                                                autoLoadHolotape;            // 262
	};
	static_assert(sizeof(TerminalMenu) == 0x268);

	class __declspec(novtable) TerminalMenuButtons :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TerminalMenuButtons };
		static constexpr auto VTABLE{ VTABLE::TerminalMenuButtons };
		static constexpr auto MENU_NAME{ "TerminalMenuButtons"sv };

		virtual ~TerminalMenuButtons();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                   // 01
		virtual void               MapCodeObjectFunctions() override;              // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03
	};
	static_assert(sizeof(TerminalMenuButtons) == 0xE0);

	class __declspec(novtable) HolotapeMenu :
		public GameMenuBase,                     // 00
		public BSTEventSink<MenuOpenCloseEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::HolotapeMenu };
		static constexpr auto VTABLE{ VTABLE::HolotapeMenu };
		static constexpr auto MENU_NAME{ "HolotapeMenu"sv };

		virtual ~HolotapeMenu();  // 00

		// override (GameMenuBase)
		virtual void Call(const Params&) override;                                     // 01
		virtual void MapCodeObjectFunctions() override;                                // 02
		virtual bool CanHandleWhenDisabled(const ButtonEvent* a_event) override;       // 0E
		virtual bool OnButtonEventRelease(const BSFixedString& a_eventName) override;  // 0F

		// add
		virtual void ProcessCancel() = 0;                // 14
		virtual void ProcessChatterImpl(const Params&);  // 15

		// override (BSInputEventUser)
		virtual bool ShouldHandleEvent(const InputEvent* a_event) override;       // 01
		virtual void OnThumbstickEvent(const ThumbstickEvent* a_event) override;  // 04

		// override (BSTEventSink)
		virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& a_event, BSTEventSource<MenuOpenCloseEvent>* a_source) override;  // 01

		static void ShowHolotapeInPipboy(const BSFixedString& a_holotapePath)
		{
			using func_t = decltype(&HolotapeMenu::ShowHolotapeInPipboy);
			static REL::Relocation<func_t> func{ REL::RelocationID(217953, 2224028) };
			return func(a_holotapePath);
		}

		/**
		 * Keeps the program's movie path and shows TerminalHolotapeMenu (not HolotapeMenu), which loads it.
		 */
		static void ShowHolotapeInTerminal(const BSFixedString& a_holotapePath)
		{
			using func_t = decltype(&HolotapeMenu::ShowHolotapeInTerminal);
			static REL::Relocation<func_t> func{ REL::VariantID(390509, 2224029, 0xB8E310) };  // VR: checked
			return func(a_holotapePath);
		}

		/**
		* Sets a_value to the form ID, less the file's index bits, of the form a text replacement tag names; leaves it as
		* it is when the tag names none. Daytripper4 patches it for light files.
		*/
		void GetTextReplaceFormID(const char* a_textReplacement, Scaleform::GFx::Value& a_value)
		{
			using func_t = decltype(&HolotapeMenu::GetTextReplaceFormID);
			static REL::Relocation<func_t> func{ REL::VariantID(1399409, 2224036, 0xB8F150) };  // VR: tested
			return func(this, a_textReplacement, a_value);
		}

		/**
		 * The form a tag in the holotape's text stands for, by the text data of the terminal the menu is open on. Null
		 * when it isn't known. The first argument isn't read.
		 */
		[[nodiscard]] static const TESForm* GetTextReplaceForm(void* a_unused, const char* a_tag)
		{
			using func_t = decltype(&HolotapeMenu::GetTextReplaceForm);
			static REL::Relocation<func_t> func{ REL::RelocationID(1054073, 2224035) };  // VR: tested
			return func(a_unused, a_tag);
		}

		// members
		BSTArray<BSSoundHandle> registeredSounds;  // 0E8
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint32_t unk100;  // VR 100
		std::uint32_t unk104;  // VR 104
		std::uint32_t unk108;  // VR 108
		std::uint32_t unk10C;  // VR 10C
		std::uint32_t unk110;  // VR 110
#endif
		bool useOwnCursor;  // 100, VR 114
		bool isMinigame;    // 101, VR 115
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(HolotapeMenu, useOwnCursor) == 0x114);
	static_assert(sizeof(HolotapeMenu) == 0x118);
#else
	static_assert(sizeof(HolotapeMenu) == 0x108);
#endif

	class __declspec(novtable) PipboyHolotapeMenu :
		public HolotapeMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyHolotapeMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyHolotapeMenu };
		static constexpr auto MENU_NAME{ "PipboyHolotapeMenu"sv };

		virtual ~PipboyHolotapeMenu();  // 00

		// override (HolotapeMenu)
		virtual void ProcessCancel() override;  // 14

		// members
		bool wasPipboyActive;  // 108, VR 118
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool unk119;  // VR 119
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(PipboyHolotapeMenu) == 0x120);
#else
	static_assert(sizeof(PipboyHolotapeMenu) == 0x110);
#endif

	class __declspec(novtable) TerminalHolotapeMenu :
		public HolotapeMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TerminalHolotapeMenu };
		static constexpr auto VTABLE{ VTABLE::TerminalHolotapeMenu };
		static constexpr auto MENU_NAME{ "TerminalHolotapeMenu"sv };

		virtual ~TerminalHolotapeMenu();  // 00

		// override (HolotapeMenu)
		virtual void ProcessCancel() override;                    // 14
		virtual void ProcessChatterImpl(const Params&) override;  // 15
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(TerminalHolotapeMenu) == 0x118);
#else
	static_assert(sizeof(TerminalHolotapeMenu) == 0x108);
#endif

	class __declspec(novtable) PowerArmorModMenu :
		public ExamineMenu
	{
	public:
		static constexpr auto RTTI{ RTTI::PowerArmorModMenu };
		static constexpr auto VTABLE{ VTABLE::PowerArmorModMenu };
		static constexpr auto MENU_NAME{ "PowerArmorModMenu"sv };

		virtual ~PowerArmorModMenu();  // 00

		// override (ExamineMenu)
		virtual void                 PreDisplay() override;
		virtual void                 BuildCanceled() override;                                                                                                                           // 16
		virtual void                 BuildConfirmed(bool a_ownerIsWorkbench) override;                                                                                                   // 17
		virtual bool                 GetWorkbenchHasInventory() override;                                                                                                                // 18
		virtual const ModChoiceData* QCurrentModChoiceData() override;                                                                                                                   // 19
		virtual void                 ShowBuildFailureMessage() override;                                                                                                                 // 1A
		virtual EQUIP_TYPE           GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& a_entry) override;                                                                 // 1C
		virtual void                 ShowCurrent3D() override;                                                                                                                           // 1D
		virtual void                 HighlightWeaponPart() override;                                                                                                                     // 28
		virtual void                 ResetHighlight() override;                                                                                                                          // 29
		virtual void                 CreateModdedInventoryItem() override;                                                                                                               // 2A
		virtual const char*          GetBuildConfirmButtonLabel() override;                                                                                                              // 30
		virtual void                 GetBuildConfirmQuestion(char* a_buffer, std::uint32_t a_bufferLength) override;                                                                     // 31
		virtual bool                 GetCanRepairSelectedItem() override;                                                                                                                // 32
		virtual NiAVObject*          GetCurrent3D() override;                                                                                                                            // 33
		virtual bool                 GetCurrent3DLoaded() override;                                                                                                                      // 34
		virtual bool                 GetIsValidInventoryItem(const BGSInventoryItem& a_item, std::uint32_t a_stackID) override;                                                          // 35
		virtual const char*          GetMenuName() override;                                                                                                                             // 36
		virtual void                 OnSwitchBaseItem() override;                                                                                                                        // 37
		virtual void                 PopulateInventoryItemObj(const ObjectRefHandle& a_owner, const InventoryUserUIInterfaceEntry& a_entry, Scaleform::GFx::Value& a_itemObj) override;  // 38
		virtual void                 RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& a_params) override;                                                           // 39
		virtual void                 RepairSelectedItem() override;                                                                                                                      // 3A
		virtual void                 SetFilter() override;                                                                                                                               // 3B
		virtual void                 ToggleItemEquipped() override;                                                                                                                      // 3D
		virtual void                 UpdateModChoiceList() override;                                                                                                                     // 3F

		// members
		WorkbenchMenuBase::ModChoiceData repairData;                  // 810, VR 890
		bool                             queuePreviewedPieceAttatch;  // 848, VR 8C8
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(PowerArmorModMenu) == 0x8D0);
#else
	static_assert(sizeof(PowerArmorModMenu) == 0x850);
#endif

	// What the main menu and the pause menu share: saves, settings, downloadable content and help.
	class ImageSpaceModifierInstanceForm;
	struct ActorCPMEvent;

	// The game's switches for Automatron's robot workbench.
	namespace BuildABot
	{
		// The game's BuildABot switch, a global bool.
		[[nodiscard]] inline bool QEnabled()
		{
			using func_t = decltype(&BuildABot::QEnabled);
			static REL::Relocation<func_t> func{ REL::RelocationID(1045095, 2219607) };  // VR: tested
			return func();
		}

		// The robot the robot workbench works on, or an empty handle.
		[[nodiscard]] inline ObjectRefHandle QBuildRobot()
		{
			using func_t = decltype(&BuildABot::QBuildRobot);
			static REL::Relocation<func_t> func{ REL::RelocationID(641861, 2219610) };  // VR: tested
			return func();
		}

		// BuildABot's update of the robot it works on; RobotModMenu's constructor calls it.
		inline void Update()
		{
			using func_t = decltype(&BuildABot::Update);
			static REL::Relocation<func_t> func{ REL::VariantID(1519352, 2219611, 0x9E6CE0) };  // VR: tested
			return func();
		}
	}

	class __declspec(novtable) ScopeMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ScopeMenu };
		static constexpr auto VTABLE{ VTABLE::ScopeMenu };
		static constexpr auto MENU_NAME{ "ScopeMenu"sv };

		virtual ~ScopeMenu();  // 00

		// override (GameMenuBase)
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                   // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04

		// override (BSInputEventUser)
		virtual void OnButtonEvent(const ButtonEvent* a_event) override;  // 08

		// Ends the scope view once the fade out is done: stops the scope's imagespace modifier and hides the menu
		// (SetMenuCanBeVisible(false)); it stays open. When the menu's byte at +0xF8 is set, the player is alive and VATS
		// isn't open, it also forces the camera to third person and clears a flag of the player.
		void OnExitingFade()
		{
			using func_t = decltype(&ScopeMenu::OnExitingFade);
			static REL::Relocation<func_t> func{ REL::RelocationID(1112032, 2224475) };  // VR: verified
			return func(this);
		}

		/**
		 * The steps of the scope menu's fade: a_state 2 shows the scope, 4 takes the sights down, 5 closes the menu.
		 * a_callback is the menu's own fade object. The name is ours.
		 */
		static void SetFadeState(void* a_callback, std::uint32_t a_state)
		{
			using func_t = decltype(&ScopeMenu::SetFadeState);
			static REL::Relocation<func_t> func{ REL::VariantID(1347295, 2224485, 0xBC8F50) };  // VR: checked
			return func(a_callback, a_state);
		}

		// members
		void*                                     fadeCallback;        // E0 - ref-counted ScopeMenuUtil::FadeCallback, made when the menu fades out
		BSTSmartPointer<BSInputEnableLayer>       inputLayer;          // E8 - "Scope Menu Input Layer"
		NiPointer<ImageSpaceModifierInstanceForm> imageSpaceModifier;  // F0 - triggered from the weapon's zoom data
		bool                                      wasInThirdPerson;    // F8 - set when the menu opens
	};
	static_assert(sizeof(ScopeMenu) == 0x100);

	class __declspec(novtable) LevelUpMenu :
		public GameMenuBase,                   // 000
		public BSTEventSink<PerkAdded::Event>  // 0E0
	{
	public:
		static constexpr auto RTTI{ RTTI::LevelUpMenu };
		static constexpr auto VTABLE{ VTABLE::LevelUpMenu };
		static constexpr auto MENU_NAME{ "LevelUpMenu"sv };

		virtual ~LevelUpMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                                    // 01
		virtual void               MapCodeObjectFunctions() override;                               // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                   // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04

		// members
		Scaleform::GFx::Value gridObject;  // E8
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		msvc::unique_ptr<BSGFxShaderFXTarget> gridView;  // VR 108 - root1.Menu_mc.GridView_mc
#endif
		msvc::unique_ptr<BSGFxShaderFXTarget> perkInfo;       // 108, VR 110 - root1.Menu_mc.PerkInfo_mc
		msvc::unique_ptr<BSGFxShaderFXTarget> selectionRect;  // 110, VR 118 - root1.Menu_mc.GridView_mc.SelectionRect_mc
		msvc::unique_ptr<BSGFxShaderFXTarget> xpMeter;        // 118, VR 120 - root1.Menu_mc.XPMeterHolder_mc
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		msvc::unique_ptr<BSGFxShaderFXTarget> topScroller;     // VR 128 - root1.Menu_mc.topScroller_mc
		msvc::unique_ptr<BSGFxShaderFXTarget> bottomScroller;  // VR 130 - root1.Menu_mc.bottomScroller_mc
#endif
		BSScaleformExternalTexture gridTopTexture;        // 120 - VR 138
		BSScaleformExternalTexture gridBottomTexture;     // 138 - VR 150
		BSScaleformExternalTexture overlayTopTexture;     // 150 - VR 168
		BSScaleformExternalTexture overlayBottomTexture;  // 168 - VR 180
		BSSoundHandle              sound;                 // 180, VR 198
		bool                       texturesRegistered;    // 188 - VR 1A0
		bool                       fromPipboy;            // 189 - VR 1A1
		bool                       perkAdded;             // 18A - VR 1A2
		float                      mousePrevX;            // 18C - VR 1A4
		float                      mousePrevY;            // 190 - VR 1A8
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint16_t unk1AC;  // VR 1AC
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(LevelUpMenu, gridTopTexture) == 0x138);
	static_assert(offsetof(LevelUpMenu, sound) == 0x198);
	static_assert(sizeof(LevelUpMenu) == 0x1B0);
#else
	static_assert(offsetof(LevelUpMenu, sound) == 0x180);
	static_assert(sizeof(LevelUpMenu) == 0x198);
#endif

	namespace InterfaceStrings
	{
		/**
		 * The interned "FavoritesMenu" (FavoritesMenu::MENU_NAME), made once on the first call.
		 */
		[[nodiscard]] inline const BSFixedString& QFavoritesMenu()
		{
			using func_t = decltype(&QFavoritesMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(1139013, 2284859) };  // VR: tested
			return func();
		}

		/**
		 * The interned "CursorMenu", made once on the first call.
		 */
		[[nodiscard]] inline const BSFixedString& QCursorMenu()
		{
			using func_t = decltype(&QCursorMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(143796, 2284845) };  // VR: tested
			return func();
		}

		/**
		 * The interned "HUDMenu", made once on the first call.
		 */
		[[nodiscard]] inline const BSFixedString& QHUDMenu()
		{
			using func_t = decltype(&QHUDMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(579695, 2284866) };  // VR: verified
			return func();
		}

		/**
		 * The interned "LoadingMenu", made once on the first call.
		 */
		[[nodiscard]] inline const BSFixedString& QLoadingMenu()
		{
			using func_t = decltype(&QLoadingMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(1084022, 2284871) };  // VR: tested
			return func();
		}

		/**
		 * The interned "MessageBoxMenu", made once on the first call.
		 */
		[[nodiscard]] inline const BSFixedString& QMessageBoxMenu()
		{
			using func_t = decltype(&QMessageBoxMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(510800, 2284881) };  // VR: tested
			return func();
		}

		/**
		 * The interned "PauseMenu", made once on the first call.
		 */
		[[nodiscard]] inline const BSFixedString& QPauseMenu()
		{
			using func_t = decltype(&QPauseMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(1547395, 2284885) };  // VR: tested
			return func();
		}

		/**
		 * The interned "PlayBinkMenu", made once on the first call.
		 */
		[[nodiscard]] inline const BSFixedString& QPlayBinkMenu()
		{
			using func_t = decltype(&QPlayBinkMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(469275, 2284890) };  // VR: tested
			return func();
		}

		/**
		 * The interned "PipboyMenu" (PipboyMenu::MENU_NAME), made once on the first call.
		 */
		[[nodiscard]] inline const BSFixedString& QPipboyMenu()
		{
			using func_t = decltype(&QPipboyMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(1533690, 2284888) };  // VR: tested
			return func();
		}
	}

	class __declspec(novtable) FavoritesMenu :
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		public GameMenuBase,           // 000
		public BSInputEventSingleUser  // 0E0
#else
		public GameMenuBase  // 000
#endif
	{
	public:
		static constexpr auto RTTI{ RTTI::FavoritesMenu };
		static constexpr auto VTABLE{ VTABLE::FavoritesMenu };
		static constexpr auto MENU_NAME{ "FavoritesMenu"sv };

		virtual ~FavoritesMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                   // 01
		virtual void               MapCodeObjectFunctions() override;              // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03

		// members
		msvc::unique_ptr<BSGFxShaderFXTarget> entryClips[12];                      // 0E0, VR 100 - Cross_mc.GetEntryClip(i), made when the menu is shown
		bool                                  previousMovementToDirectionalValue;  // 140 - VR 160
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint32_t unk164;  // VR 164 - 12 at first
		std::uint32_t unk168;  // VR 168 - 12 at first
		bool          unk16C;  // VR 16C
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(FavoritesMenu, entryClips) == 0x100);
	static_assert(sizeof(FavoritesMenu) == 0x170);
#else
	static_assert(sizeof(FavoritesMenu) == 0x148);
#endif

	class __declspec(novtable) FaderMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FaderMenu };
		static constexpr auto VTABLE{ VTABLE::FaderMenu };
		static constexpr auto MENU_NAME{ "FaderMenu"sv };

		virtual ~FaderMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                                    // 01
		virtual void               MapCodeObjectFunctions() override;                               // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                   // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04

		// members
		msvc::unique_ptr<BSGFxShaderFXTarget> fadeRect;                 // E0 - FadeRect_mc
		msvc::unique_ptr<BSGFxShaderFXTarget> spinnerIcon;              // E8 - SpinnerIcon_mc
		IFadeDoneCallback*                    fadeCallback;             // F0 - counted, called when the fade is done
		std::byte                             faderDisplayState[0x28];  // F8 - a BSTValueEventSource<FaderMenuDisplayState>
		bool                                  fadeIsVisible;            // 120
		bool                                  fadeIsBlack;              // 121
		bool                                  fadeIsActive;             // 122
		bool                                  remainVisible;            // 123 - the screen stays covered when the fade is done
		bool                                  blockPlayerInput;         // 124
	};
	static_assert(offsetof(FaderMenu, blockPlayerInput) == 0x124);
	static_assert(sizeof(FaderMenu) == 0x128);

	class __declspec(novtable) PowerArmorHUDMenu :
		public GameMenuBase,               // 00
		public BSTEventSink<HUDModeEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::PowerArmorHUDMenu };
		static constexpr auto VTABLE{ VTABLE::PowerArmorHUDMenu };
		static constexpr auto MENU_NAME{ "PowerArmorHUDMenu"sv };

		virtual ~PowerArmorHUDMenu();  // 00

		// override (GameMenuBase)
		virtual void AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04

		// members
		msvc::unique_ptr<BSGFxShaderFXTarget> compass;  // E8 - a PowerArmorHUDCompass, from CompassWidget_mc
	};
	static_assert(sizeof(PowerArmorHUDMenu) == 0xF0);

	class __declspec(novtable) CookingMenu :
		public ExamineMenu  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::CookingMenu };
		static constexpr auto VTABLE{ VTABLE::CookingMenu };
		static constexpr auto MENU_NAME{ "CookingMenu"sv };

		virtual ~CookingMenu();  // 00

		// members
		BSTArray<BGSConstructibleObject*> availableRecipes;     // 810 - VR 890
		bool                              filledModSlots;       // 828 - VR 8A8
		bool                              selectedValidRecipe;  // 829 - VR 8A9
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(CookingMenu) == 0x8B0);
#else
	static_assert(sizeof(CookingMenu) == 0x830);
#endif

	class __declspec(novtable) RobotModMenu :
		public ExamineMenu,                 // 000
		public BSTEventSink<ActorCPMEvent>  // 810, VR 890
	{
	public:
		static constexpr auto RTTI{ RTTI::RobotModMenu };
		static constexpr auto VTABLE{ VTABLE::RobotModMenu };
		static constexpr auto MENU_NAME{ "RobotModMenu"sv };

		virtual ~RobotModMenu();  // 00

		// members
		std::byte                                slotIndexMap[0x30];  // 818 - VR 898; a BSTHashMap<NiAVObject*, BuildABot::ModTreeNode*>
		BSTArray<BSTTuple<std::uint32_t, float>> cachedResistInfo;    // 848 - VR 8C8
		NiPointer<TESObjectREFR>                 robotWorkbenchRef;   // 860 - VR 8E0
		bool                                     headTracking;        // 868 - VR 8E8
		bool                                     botInitialized;      // 869 - VR 8E9
		bool                                     baseBotBuilt;        // 86A - VR 8EA
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(RobotModMenu, cachedResistInfo) == 0x8C8);
	static_assert(sizeof(RobotModMenu) == 0x8F0);
#else
	static_assert(offsetof(RobotModMenu, cachedResistInfo) == 0x848);
	static_assert(sizeof(RobotModMenu) == 0x870);
#endif

	class __declspec(novtable) StartMenuBase :
		public GameMenuBase  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::StartMenuBase };
		static constexpr auto VTABLE{ VTABLE::StartMenuBase };

		class noConnectionLoadOrder;

		class BNetParentalControlCallback;

		virtual ~StartMenuBase();  // 00

		// add; 1.11.x has one more at 17, which moves the last two by one
		virtual void DoLoadGame(std::int32_t a_saveIndex) = 0;  // 14
		virtual void InitMainList() = 0;                        // 15
		virtual bool GetIsMenuReady();                          // 16
		virtual void SaveSettings_Derived() = 0;                // 17
		virtual void SetMenuColor();                            // 18

		/**
		 * A member on the running game, as GetMember(&StartMenuBase::modManager). 1.10.984 and 1.11.x have more members in
		 * between, so from there on a member read directly is 1.10.163's and VR's only.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T StartMenuBase::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T StartMenuBase::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		// The difficulty the menu shows: the player's, until the settings page changed it.
		[[nodiscard]] DIFFICULTY_LEVEL GetMenuDifficultyLevel()
		{
			using func_t = decltype(&StartMenuBase::GetMenuDifficultyLevel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1089336, 2224540) };  // VR: tested
			return func(this);
		}

		// members, at 1.10.163's and VR's offsets
		msvc::unique_ptr<BSGFxShaderFXTarget> mainPanel;             // 0E0
		msvc::unique_ptr<BSGFxShaderFXTarget> versionText;           // 0E8
		msvc::unique_ptr<BSGFxShaderFXTarget> mainPanelBackground;   // 0F0
		msvc::unique_ptr<BSGFxShaderFXTarget> loadPanelBackground;   // 0F8
		msvc::unique_ptr<BSGFxShaderFXTarget> loadPanelBrackets;     // 100
		msvc::unique_ptr<BSGFxShaderFXTarget> loadPanelList;         // 108
		msvc::unique_ptr<BSGFxShaderFXTarget> loadPanelPlayerInfo;   // 110
		msvc::unique_ptr<BSGFxShaderFXTarget> confirmText;           // 118
		msvc::unique_ptr<BSGFxShaderFXTarget> levelText;             // 120
		msvc::unique_ptr<BSGFxShaderFXTarget> playtimeText;          // 128
		msvc::unique_ptr<BSGFxShaderFXTarget> locationText;          // 130
		msvc::unique_ptr<BSGFxShaderFXTarget> levelMeter;            // 138
		msvc::unique_ptr<BSGFxShaderFXTarget> modsLoadedText;        // 140
		msvc::unique_ptr<BSGFxShaderFXTarget> settingsCategoryList;  // 148
		msvc::unique_ptr<BSGFxShaderFXTarget> settingsList;          // 150
		msvc::unique_ptr<BSGFxShaderFXTarget> DLCList;               // 158
		msvc::unique_ptr<BSGFxShaderFXTarget> loadingIcon;           // 160
		msvc::unique_ptr<BSGFxShaderFXTarget> colorReference;        // 168
		msvc::unique_ptr<BSGFxShaderFXTarget> splashScreenText;      // 170
		msvc::unique_ptr<BSGFxShaderFXTarget> controlsPanel;         // 178
		msvc::unique_ptr<BSGFxShaderFXTarget> helpPanelBackground;   // 180
		msvc::unique_ptr<BSGFxShaderFXTarget> helpListBackground;    // 188
		msvc::unique_ptr<BSGFxShaderFXTarget> gamerTagPanel;         // 190
		msvc::unique_ptr<BSGFxShaderFXTarget> gamerTagText;          // 198
		msvc::unique_ptr<BSGFxShaderFXTarget> gamerTagIcon;          // 1A0
		msvc::unique_ptr<BSGFxShaderFXTarget> bethesdaLogo;          // 1A8
		msvc::unique_ptr<BSGFxShaderFXTarget> characterSelectList;   // 1B0
		msvc::unique_ptr<BSGFxShaderFXTarget> remapPrompt;           // 1B8
		msvc::unique_ptr<BSGFxShaderFXTarget> settingGuideText;      // 1C0
		msvc::unique_ptr<BSGFxShaderFXTarget> blackBackground;       // 1C8
		msvc::unique_ptr<BSGFxShaderFXTarget> modManager;            // 1D0
		msvc::unique_ptr<BSGFxShaderFXTarget> DLCImageSizer;         // 1D8
		msvc::unique_ptr<BSGFxShaderFXTarget> DLCPanelBrackets;      // 1E0
#if !defined(ENABLE_FALLOUT_VR) || defined(FALLOUT_CROSS_VR)
		msvc::unique_ptr<BSGFxShaderFXTarget> loginObj;  // 1E8
		msvc::unique_ptr<BSGFxShaderFXTarget> motD;      // 1F0
#endif
		BSTOptional<DIFFICULTY_LEVEL> currentDisplayDifficultyLevel;  // 1F8, VR 1E8
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint32_t unk1F0;  // VR 1F0
#endif
		Scaleform::GFx::Value saveLoadPanelObj;  // 200, VR 1F8
		bool                  gameDataReady;     // 220, VR 218
		bool                  controlsChanged;   // 221, VR 219

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
#ifdef FALLOUT_CROSS_VR
			if (REL::Module::IsVR()) {  // the cross build lays the class out as 1.10.163's
				return offset < 0x1F8 ? offset : offset - (offset < 0x200 ? 0x10 : 0x8);
			}
#endif
			if (!REL::Module::IsNG()) {  // true on 1.11.x too
				return offset;
			}
			if (offset < 0x190) {
				return offset;
			}
			return offset + (REL::Module::IsAE() && offset >= 0x1F8 ? 0x20 : 0x10);
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(StartMenuBase, currentDisplayDifficultyLevel) == 0x1E8);
	static_assert(offsetof(StartMenuBase, saveLoadPanelObj) == 0x1F8);
	static_assert(sizeof(StartMenuBase) == 0x220);
#else
	static_assert(offsetof(StartMenuBase, gamerTagPanel) == 0x190);
	static_assert(offsetof(StartMenuBase, currentDisplayDifficultyLevel) == 0x1F8);
	static_assert(sizeof(StartMenuBase) == 0x228);
#endif

	/**
	 * The message box callback of the start menu's Bethesda.net parental control notice. Only 1.11.240 has it. It
	 * adds no fields.
	 */
	class __declspec(novtable) StartMenuBase::BNetParentalControlCallback :
		public IMessageBoxCallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StartMenuBase__BNetParentalControlCallback };
		static constexpr auto VTABLE{ VTABLE::StartMenuBase__BNetParentalControlCallback };

		~BNetParentalControlCallback() override;  // 00

		// override (IMessageBoxCallback)
		void operator()(std::uint8_t a_buttonIdx) override;  // 01
	};
	static_assert(sizeof(StartMenuBase::BNetParentalControlCallback) == 0x10);

	class __declspec(novtable) PauseMenu :
		public StartMenuBase  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::PauseMenu };
		static constexpr auto VTABLE{ VTABLE::PauseMenu };
		static constexpr auto MENU_NAME{ "PauseMenu"sv };

		virtual ~PauseMenu();  // 00

		// override (StartMenuBase)
		virtual void DoLoadGame(std::int32_t a_saveIndex) override;  // 14
		virtual void InitMainList() override;                        // 15
		virtual void SaveSettings_Derived() override;                // 17

		/**
		 * A member on the running game, as GetMember(&PauseMenu::quitToDesktopQueued). 1.10.984 and 1.11.x have more members in
		 * between, so from there on a member read directly is 1.10.163's and VR's only.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T PauseMenu::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T PauseMenu::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		using StartMenuBase::GetMember;

		/**
		 * Opens the pause menu, or closes it when it is open, as the pause button does: nothing while a control is being remapped, while a
		 * menu that forbids it is open or the player goes through a door. It hides FavoritesMenu first. From 1.10.984 on a_ignoreBlocks
		 * opens it all the same, unless MainMenu is open; 1.11.x takes the caller's name too, which 1.11.240 ignores.
		 */
		static void TogglePauseMenu(bool a_ignoreBlocks = false, const char* a_caller = "PlayerPause")
		{
			using func_t = decltype(&PauseMenu::TogglePauseMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(466621, 2223963) };  // VR: tested
			return func(a_ignoreBlocks, a_caller);
		}

		/**
		 * Greys out the menu's save and load entries while the game refuses to do so, saves in survival too.
		 */
		void CheckIfSaveLoadPossible()
		{
			using func_t = decltype(&PauseMenu::CheckIfSaveLoadPossible);
			static REL::Relocation<func_t> func{ REL::VariantID(425422, 2223965, 0xB8ACC0) };  // VR: tested
			return func(this);
		}

		// members, at 1.10.163's and VR's offsets
		msvc::unique_ptr<BSGFxShaderFXTarget> helpTopicList;            // 228, VR 220
		msvc::unique_ptr<BSGFxShaderFXTarget> helpPanelBrackets;        // 230, VR 228
		msvc::unique_ptr<BSGFxShaderFXTarget> helpListBrackets;         // 238, VR 230
		msvc::unique_ptr<BSGFxShaderFXTarget> helpText;                 // 240, VR 238
		msvc::unique_ptr<BSGFxShaderFXTarget> helpTitleText;            // 248, VR 240
		msvc::unique_ptr<BSGFxShaderFXTarget> helpScrollUp;             // 250, VR 248
		msvc::unique_ptr<BSGFxShaderFXTarget> helpScrollDown;           // 258, VR 250
		Rumble::AutoRumblePause               rumbleLock;               // 260, VR 258
		bool                                  hideScreen3D;             // 261, VR 259
		bool                                  modMenuShaderWasEnabled;  // 262, VR 25A
		bool                                  vatsWasEnabled;           // 263, VR 25B
		bool                                  vatsDepthTestMask;        // 264, VR 25C
		bool                                  quitToMainMenuQueued;     // 265, VR 25D
		bool                                  quitToDesktopQueued;      // 266, VR 25E
		bool                                  noProfileSelected;        // 267, VR 25F
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		BSTSmartPointer<BSInputEnableLayer> inputLayer;  // VR 260 - "PauseMenu Input Layer"
#endif

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
#ifdef FALLOUT_CROSS_VR
			if (REL::Module::IsVR()) {  // the cross build lays the class out as 1.10.163's
				return offset - 0x8;
			}
#endif
			if (!REL::Module::IsNG()) {  // true on 1.11.x too
				return offset;
			}
			if (offset >= 0x260) {
				return offset + (REL::Module::IsAE() ? 0x58 : 0x48);
			}
			return offset + (REL::Module::IsAE() ? 0x20 : 0x10);
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(PauseMenu, hideScreen3D) == 0x259);
	static_assert(offsetof(PauseMenu, inputLayer) == 0x260);
#else
	static_assert(offsetof(PauseMenu, hideScreen3D) == 0x261);
#endif
	static_assert(sizeof(PauseMenu) == 0x268);

	class __declspec(novtable) MainMenu :
		public StartMenuBase,                    // 000
		public BSTEventSink<MenuOpenCloseEvent>  // 228, VR 220
	{
	public:
		static constexpr auto RTTI{ RTTI::MainMenu };
		static constexpr auto VTABLE{ VTABLE::MainMenu };
		static constexpr auto MENU_NAME{ "MainMenu"sv };

		enum class MAIN_MENU_EXIT_CONDITION : std::int32_t
		{
			kNoExit = 0,
			kNewGame = 1,
			kContinue = 2,
			kLoadGame = 3
		};

		virtual ~MainMenu();  // 00

		// override (StartMenuBase)
		virtual void DoLoadGame(std::int32_t a_saveIndex) override;  // 14
		virtual void InitMainList() override;                        // 15
		virtual bool GetIsMenuReady() override;                      // 16
		virtual void SaveSettings_Derived() override;                // 17

		// override (BSTEventSink<MenuOpenCloseEvent>)
		virtual BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& a_event, BSTEventSource<MenuOpenCloseEvent>* a_source) override;  // 01

		/**
		 * A member on the running game, as GetMember(&MainMenu::creationTime). 1.10.984 and 1.11.x have more members in
		 * between, so from there on a member read directly is 1.10.163's and VR's only.
		 */
		template <class T>
		[[nodiscard]] T& GetMember(T MainMenu::*a_member) noexcept
		{
			return REL::RelocateMember<T>(this, MemberOffset(&(this->*a_member)));
		}

		template <class T>
		[[nodiscard]] const T& GetMember(T MainMenu::*a_member) const noexcept
		{
			return REL::RelocateMember<const T>(this, MemberOffset(&(this->*a_member)));
		}

		using StartMenuBase::GetMember;

		// members, at 1.10.163's and VR's offsets
		REX::EnumSet<MAIN_MENU_EXIT_CONDITION, std::int32_t> mainMenuExitCondition;        // 230, VR 228
		BSTSet<std::uint32_t>                                ownedDLC;                     // 238, VR 230
		std::uint64_t                                        creationTime;                 // 268, VR 260
		std::int32_t                                         queuedLoadIndex;              // 270, VR 268
		bool                                                 choseContinue;                // 274, VR 26C
		bool                                                 queueStartNewGame;            // 275, VR 26D
		bool                                                 queueContinueGame;            // 276, VR 26E
		bool                                                 creditScreen;                 // 277, VR 26F
		bool                                                 userEngaged;                  // 278, VR 270
		bool                                                 mainBinkShown;                // 279, VR 271
		bool                                                 allowSkip;                    // 27A, VR 272
		bool                                                 debounceMainListPress;        // 27B, VR 273
		bool                                                 nativeConsolePanelIsOpen;     // 27C, VR 274
		bool                                                 shouldDebounceMainListPress;  // 27D, VR 275
		BSScaleformExternalTexture                           gamerIconTexture;             // 280, VR 278
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		BSScaleformExternalTexture dlcImageTextures[12];  // VR 290
#else
		BSScaleformExternalTexture dlcImageTextures[14];  // 298 - 16 on 1.11.x
#endif

	private:
		[[nodiscard]] std::ptrdiff_t MemberOffset(const void* a_member) const noexcept
		{
			const auto offset = static_cast<const std::byte*>(a_member) - reinterpret_cast<const std::byte*>(this);
#ifdef FALLOUT_CROSS_VR
			if (REL::Module::IsVR()) {  // the cross build lays the class out as 1.10.163's
				return offset - 0x8;
			}
#endif
			if (!REL::Module::IsNG()) {  // true on 1.11.x too
				return offset;
			}
			const bool isAE = REL::Module::IsAE();
			if (isAE && offset >= 0x27A && offset < 0x280) {
				return offset + 0x21;  // 1.11.x has a flag more ahead of allowSkip
			}
			return offset + (isAE ? 0x20 : 0x10);
		}
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(MainMenu, creationTime) == 0x260);
	static_assert(offsetof(MainMenu, gamerIconTexture) == 0x278);
	static_assert(sizeof(MainMenu) == 0x3B0);
#else
	static_assert(offsetof(MainMenu, creationTime) == 0x268);
	static_assert(offsetof(MainMenu, gamerIconTexture) == 0x280);
	static_assert(sizeof(MainMenu) == 0x3E8);
#endif

	struct BGSAppPausedEvent;
	struct BinkMovieStoppedPlayingEvent;
	class ButtonBarMenuUpdateEvent;

	// A book's or a note's text, on the book's 3D.
	class __declspec(novtable) BookMenu :
		public GameMenuBase,                        // 00
		public SimpleAnimationGraphManagerHolder,   // E0
		public BSTEventSink<BSAnimationGraphEvent>  // F8
	{
	public:
		static constexpr auto RTTI{ RTTI::BookMenu };
		static constexpr auto VTABLE{ VTABLE::BookMenu };
		static constexpr auto MENU_NAME{ "BookMenu"sv };

		virtual ~BookMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                                     // 01
		virtual void               MapCodeObjectFunctions() override;                                // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                    // 03
		virtual bool               OnButtonEventRelease(const BSFixedString& a_eventName) override;  // 0F

		/**
		 * Opens the book menu on a_book with a_text: on a_ref in the world, or with a_extra from the inventory. The book's
		 * model starts at a_position with a_rotation and a_scale.
		 */
		static void OpenBookMenu(const BSStringT<char>& a_text, const ExtraDataList* a_extra, TESObjectREFR* a_ref, TESObjectBOOK* a_book, const NiPoint3& a_position, const NiMatrix3& a_rotation, float a_scale, bool a_inWorld)
		{
			using func_t = decltype(&BookMenu::OpenBookMenu);
			static REL::Relocation<func_t> func{ REL::RelocationID(43450, 2248510) };  // VR: tested
			return func(a_text, a_extra, a_ref, a_book, a_position, a_rotation, a_scale, a_inWorld);
		}

		/**
		 * Hands the open book's text to its movie.
		 */
		void SetBookText()
		{
			using func_t = decltype(&BookMenu::SetBookText);
			static REL::Relocation<func_t> func{ REL::RelocationID(347676, 2248512) };  // VR: tested
			return func(this);
		}

		/**
		 * Turns a page, forward or back, with its animation and sound; nothing while the menu's animation graph is busy.
		 */
		void AnimatePageFlip(bool a_forward)
		{
			using func_t = decltype(&BookMenu::AnimatePageFlip);
			static REL::Relocation<func_t> func{ REL::RelocationID(1370308, 2248513) };  // VR: tested
			return func(this, a_forward);
		}

		/**
		 * The book OpenBookMenu was last called with. It stays after the menu is closed.
		 */
		[[nodiscard]] static TESObjectBOOK*& GetBook()
		{
			static REL::Relocation<TESObjectBOOK**> data{ REL::VariantID(823300, 2701336, 0x5B3C940) };  // VR: checked
			return *data;
		}

		// members
		BSTArray<void*> bookTextures;  // 100 - PrepareBookText loads the pictures the text names; the elements aren't pointers
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		NiPointer<NiAVObject> bookModel;        // 118 - the book's 3D; the constructor clears it, the destructor releases it
		std::uint16_t         startAnimating;   // VR 120 - counts the first five frames
		bool                  closeMenu;        // VR 122
		bool                  note;             // VR 123 - a note, not a book with pages
		bool                  bookInitialized;  // VR 124
		std::uint32_t         offsetX;          // VR 128
		std::uint32_t         offsetY;          // VR 12C
#else
		NiPointer<NiAVObject> bookModel;        // 118 - the book's 3D; the constructor clears it, the destructor releases it
		NiPointer<BSGeometry> textGeometry;     // 120 - what the pages' text is drawn on
		std::uint16_t         startAnimating;   // 128 - counts the first five frames
		bool                  closeMenu;        // 12A
		bool                  note;             // 12B - a note, not a book with pages
		bool                  bookInitialized;  // 12C
		std::uint32_t         offsetX;          // 130
		std::uint32_t         offsetY;          // 134
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BookMenu) == 0x130);
#else
	static_assert(sizeof(BookMenu) == 0x138);
#endif

	// A Pip-Boy screen menu: its movie, shown on the Pip-Boy, comes from the message that opens it.
	class __declspec(novtable) GenericMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::GenericMenu };
		static constexpr auto VTABLE{ VTABLE::GenericMenu };
		static constexpr auto MENU_NAME{ "GenericMenu"sv };

		virtual ~GenericMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                   // 01
		virtual void               MapCodeObjectFunctions() override;              // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03
		virtual void               PreDisplay() override;                          // 05

		// add
		virtual void HideGenericMenu();  // 14

		/**
		 * Shows PipboyOpeningSequenceMenu, the Pip-Boy's boot screen (movie "pipboybootsequence"), with the given text.
		 */
		static void ShowPipboyBootSequence(const BSFixedString& a_text)
		{
			using func_t = decltype(&GenericMenu::ShowPipboyBootSequence);
			static REL::Relocation<func_t> func{ REL::RelocationID(722966, 2223225) };  // VR: tested
			return func(a_text);
		}

		// members
		void* compiler;      // E0 - owned: what runs the script the menu shows
		bool  initGeometry;  // E8
	};
	static_assert(sizeof(GenericMenu) == 0xF0);

	// The Pip-Boy's boot screen (GenericMenu::ShowPipboyBootSequence).
	class __declspec(novtable) PipboyOpeningSequenceMenu :
		public GenericMenu  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyOpeningSequenceMenu };
		static constexpr auto VTABLE{ VTABLE::PipboyOpeningSequenceMenu };
		static constexpr auto MENU_NAME{ "PipboyOpeningSequenceMenu"sv };

		virtual ~PipboyOpeningSequenceMenu();  // 00

		// override (GenericMenu)
		virtual void HideGenericMenu() override;  // 14
	};
	static_assert(sizeof(PipboyOpeningSequenceMenu) == 0xF0);

	class __declspec(novtable) MultiActivateMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MultiActivateMenu };
		static constexpr auto VTABLE{ VTABLE::MultiActivateMenu };
		static constexpr auto MENU_NAME{ "MultiActivateMenu"sv };

		virtual ~MultiActivateMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                   // 01
		virtual void               MapCodeObjectFunctions() override;              // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// members
		std::uint32_t unkE0;  // E0
		bool          unkE4;  // E4
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(MultiActivateMenu) == 0xE8);
#else
	static_assert(sizeof(MultiActivateMenu) == 0xE0);
#endif

	class __declspec(novtable) SleepWaitMenu :
		public GameMenuBase,                    // 00
		public BSTEventSink<BGSAppPausedEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::SleepWaitMenu };
		static constexpr auto VTABLE{ VTABLE::SleepWaitMenu };
		static constexpr auto MENU_NAME{ "SleepWaitMenu"sv };

		virtual ~SleepWaitMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                                     // 01
		virtual void               MapCodeObjectFunctions() override;                                // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                    // 03
		virtual bool               OnButtonEventRelease(const BSFixedString& a_eventName) override;  // 0F

		/**
		 * Opens the menu, to sleep in a_bed or to wait, when PlayerCharacter::CanPassTime lets it and no workshop menu is open;
		 * closes it when it is open. The name is FO4-CommonLib's.
		 */
		static void ToggleSleepWaitMenu(const ObjectRefHandle& a_bed, bool a_sleep)
		{
			using func_t = decltype(&SleepWaitMenu::ToggleSleepWaitMenu);
			static REL::Relocation<func_t> func{ REL::VariantID(846428, 2249519, 0x132E220) };  // VR: verified
			return func(a_bed, a_sleep);
		}

		// members
		ObjectRefHandle                       furnitureRef;           // E8 - what the player sleeps or sits on
		BSTSmartPointer<BSInputEnableLayer>   disableGetUpLayer;      // F0
		msvc::unique_ptr<BSGFxShaderFXTarget> background;             // F8 - BGRect_mc
		float                                 elapsedRestingSeconds;  // 100
		bool                                  sleeping;               // 104
		bool                                  resting;                // 105 - time passes
		bool                                  pauseUpdate;            // 106
	};
	static_assert(sizeof(SleepWaitMenu) == 0x108);

	class __declspec(novtable) VignetteMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::VignetteMenu };
		static constexpr auto VTABLE{ VTABLE::VignetteMenu };
		static constexpr auto MENU_NAME{ "VignetteMenu"sv };

		virtual ~VignetteMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                   // 01
		virtual void               MapCodeObjectFunctions() override;              // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03

		// members
		bool closing;  // E0 - the first hide message plays AnimateOut, the next one closes
	};
	static_assert(sizeof(VignetteMenu) == 0xE8);

	class __declspec(novtable) VATSMenu :
		public GameMenuBase,                     // 00
		public BSTEventSink<MenuOpenCloseEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::VATSMenu };
		static constexpr auto VTABLE{ VTABLE::VATSMenu };
		static constexpr auto MENU_NAME{ "VATSMenu"sv };

		virtual ~VATSMenu();  // 00

		// override (GameMenuBase)
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                   // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04
		virtual void               PreDisplay() override;                                           // 05

		/**
		 * What the VATS button does with an event of it: held longer than fVANSButtonHeldThreshold shows the way to the quest (V.A.N.S.), let go
		 * sooner opens VATS. Nothing while VATS is open or can't be entered.
		 */
		static void HandleMenuButton(const ButtonEvent& a_event)
		{
			using func_t = decltype(&VATSMenu::HandleMenuButton);
			static REL::Relocation<func_t> func{ REL::VariantID(1313739, 2224716, 0xBEB280) };  // VR: tested
			return func(a_event);
		}

		/**
		 * Fills the movie's list of the body parts of a_target the player can aim at, and the menu's own of them. On flat the
		 * game asks the menu for the target it shows, whatever a_target is.
		 */
		void UpdatePartInfos(NiPointer<TESObjectREFR> a_target)
		{
			// the game's function belongs to the menu's VatsMenuObj, and only FO4VR's takes the target
			using func_t = void (*)(BSGFxShaderFXTarget*, NiPointer<TESObjectREFR>);
			static REL::Relocation<func_t> func{ REL::VariantID(1496467, 2224765, 0xBF01B0) };  // VR: checked
			if (REL::Module::IsVR()) {
				return func(vatsMenuObject.get(), a_target);
			}
			using flat_t = void (*)(BSGFxShaderFXTarget*);
			return reinterpret_cast<flat_t>(func.address())(vatsMenuObject.get());
		}

		// members
		msvc::unique_ptr<BSGFxShaderFXTarget> vatsMenuObject;  // E8 - a VATSMenuPrivate::VatsMenuObj
	};
	static_assert(sizeof(VATSMenu) == 0xF0);

	class __declspec(novtable) VertibirdMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::VertibirdMenu };
		static constexpr auto VTABLE{ VTABLE::VertibirdMenu };
		static constexpr auto MENU_NAME{ "VertibirdMenu"sv };

		virtual ~VertibirdMenu();  // 00

		// override (GameMenuBase)
		virtual void Call(const Params&) override;       // 01
		virtual void MapCodeObjectFunctions() override;  // 02
	};
	static_assert(sizeof(VertibirdMenu) == 0xE0);

	class __declspec(novtable) ButtonBarMenu :
		public GameMenuBase,                           // 00
		public BSTEventSink<ButtonBarMenuUpdateEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::ButtonBarMenu };
		static constexpr auto VTABLE{ VTABLE::ButtonBarMenu };
		static constexpr auto MENU_NAME{ "ButtonBarMenu"sv };

		virtual ~ButtonBarMenu();  // 00

		// override (GameMenuBase)
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                   // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04

		// members
		BSGFxObject*                          buttonHintDataVector;  // E8 - owned: a ButtonHintDataVector
		msvc::unique_ptr<BSGFxShaderFXTarget> messageHolder;         // F0 - PromptMenuPanel_mc.MessageHolder_mc
		msvc::unique_ptr<BSGFxDisplayObject>  messageText;           // F8 - its textField
		std::uint64_t                         saveLoadMessage[6];    // 100 - a BSTValueEventSink<SaveLoadMessageStringEvent>
		bool                                  queueCollectGarbage;   // 130 - the next AdvanceMovie frees what the movie no longer uses
	};
	static_assert(sizeof(ButtonBarMenu) == 0x138);

	class __declspec(novtable) ConsoleNativeUIMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ConsoleNativeUIMenu };
		static constexpr auto VTABLE{ VTABLE::ConsoleNativeUIMenu };
		static constexpr auto MENU_NAME{ "ConsoleNativeUIMenu"sv };

		virtual ~ConsoleNativeUIMenu();  // 00

		// override (GameMenuBase)
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03

		// members
		bool unkE0;  // E0
	};
	static_assert(sizeof(ConsoleNativeUIMenu) == 0xE8);

	class __declspec(novtable) CreditsMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CreditsMenu };
		static constexpr auto VTABLE{ VTABLE::CreditsMenu };
		static constexpr auto MENU_NAME{ "CreditsMenu"sv };

		virtual ~CreditsMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                   // 01
		virtual void               MapCodeObjectFunctions() override;              // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03

		// members
		msvc::unique_ptr<BSGFxShaderFXTarget> creditsContainer;  // E0 - CreditsContainer
		msvc::unique_ptr<BSGFxShaderFXTarget> background;        // E8 - Background_mc
	};
	static_assert(sizeof(CreditsMenu) == 0xF0);

	class __declspec(novtable) PlayBinkMenu :
		public GameMenuBase,                               // 00
		public BSTEventSink<BinkMovieStoppedPlayingEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::PlayBinkMenu };
		static constexpr auto VTABLE{ VTABLE::PlayBinkMenu };
		static constexpr auto MENU_NAME{ "PlayBinkMenu"sv };

		virtual ~PlayBinkMenu();  // 00

		// override (GameMenuBase)
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                   // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04

		// members
		std::int64_t  currentTime;  // E8
		std::int64_t  armedTime;    // F0
		BSFixedString movieName;    // F8
		std::uint32_t flags;        // 100
	};
	static_assert(sizeof(PlayBinkMenu) == 0x108);

	class __declspec(novtable) PromptMenu :
		public GameMenuBase,                     // 00
		public BSTEventSink<MenuOpenCloseEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::PromptMenu };
		static constexpr auto VTABLE{ VTABLE::PromptMenu };
		static constexpr auto MENU_NAME{ "PromptMenu"sv };

		virtual ~PromptMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                                    // 01
		virtual void               MapCodeObjectFunctions() override;                               // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                   // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04

		// members
		BSTArray<BSFixedString> overridingMenus;     // E8 - no prompt shows while one of these is open; the constructor names them
		IPromptMenuRequest*     request;             // 100 - counted: the prompt that shows now
		float                   timeLeft;            // 108 - of the prompt that shows, in seconds
		float                   duration;            // 10C - of the prompt that shows, in seconds
		bool                    timerRunning;        // 110
		std::uint64_t           saveLoadMessage[6];  // 118 - a BSTValueEventSink<SaveLoadMessageStringEvent>
	};
	static_assert(sizeof(PromptMenu) == 0x148);

	class __declspec(novtable) SPECIALMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SPECIALMenu };
		static constexpr auto VTABLE{ VTABLE::SPECIALMenu };
		static constexpr auto MENU_NAME{ "SPECIALMenu"sv };

		virtual ~SPECIALMenu();  // 00

		// override (GameMenuBase)
		virtual void Call(const Params&) override;                                     // 01
		virtual void MapCodeObjectFunctions() override;                                // 02
		virtual void AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;   // 04
		virtual bool OnButtonEventRelease(const BSFixedString& a_eventName) override;  // 0F

		/**
		 * Keeps the name that was typed on the system's keyboard; the menu takes it in its next frame. The name is
		 * ours.
		 */
		static void OnVirtualKeyboardDone(SPECIALMenu* a_menu, const char* a_text)
		{
			using func_t = decltype(&SPECIALMenu::OnVirtualKeyboardDone);
			static REL::Relocation<func_t> func{ REL::VariantID(108173, 2223008, 0xB3A010) };  // VR: checked
			return func(a_menu, a_text);
		}

		/**
		 * Ends the typing of a name on the system's keyboard, with the old name kept.
		 */
		void OnVirtualKeyboardCancel()
		{
			using func_t = decltype(&SPECIALMenu::OnVirtualKeyboardCancel);
			static REL::Relocation<func_t> func{ REL::VariantID(1514457, 2223009, 0xBCA080) };  // VR: checked
			return func(this);
		}

		// members
		bool          virtualKeyboardPending;  // E0 - the name was typed: the next AdvanceMovie tells the movie
		std::uint64_t unkE8;                   // E8
		std::uint32_t unkF0;                   // F0
		std::uint32_t unkF4;                   // F4
		std::uint64_t unkF8;                   // F8
		std::uint64_t unk100;                  // 100
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		std::uint64_t vrUnk108[0xE];  // VR 108 - VR only: objects made at 108 and 170
		std::uint8_t  vrUnk178;       // VR 178
		bool          vrUnk179;       // VR 179
#endif
		BSSoundHandle                         perkSound;           // 108, VR 17C
		msvc::unique_ptr<BSGFxShaderFXTarget> backgroundBrackets;  // 110 - VR 188; Background_mc
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(SPECIALMenu) == 0x190);
#else
	static_assert(sizeof(SPECIALMenu) == 0x118);
#endif

	class __declspec(novtable) SafeZoneMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SafeZoneMenu };
		static constexpr auto VTABLE{ VTABLE::SafeZoneMenu };
		static constexpr auto MENU_NAME{ "SafeZoneMenu"sv };

		virtual ~SafeZoneMenu();  // 00
	};
	static_assert(sizeof(SafeZoneMenu) == 0xE0);

	class __declspec(novtable) StreamingInstallMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StreamingInstallMenu };
		static constexpr auto VTABLE{ VTABLE::StreamingInstallMenu };
		static constexpr auto MENU_NAME{ "StreamingInstallMenu"sv };

		virtual ~StreamingInstallMenu();  // 00

		// override (GameMenuBase)
		virtual void               Call(const Params&) override;                                    // 01
		virtual void               MapCodeObjectFunctions() override;                               // 02
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;                   // 03
		virtual void               AdvanceMovie(float a_timeDelta, std::uint64_t a_time) override;  // 04

		// members
		bool                                  loopingBinkShown;             // E0
		msvc::unique_ptr<BSGFxShaderFXTarget> progressText;                 // E8 - ProgressText_tf
		msvc::unique_ptr<BSGFxShaderFXTarget> progressNumber;               // F0 - ProgressNumber_tf
		msvc::unique_ptr<BSGFxShaderFXTarget> progressPercentChar;          // F8 - ProgressPercentChar_tf
		msvc::unique_ptr<BSGFxShaderFXTarget> menuFilterHolder;             // 100 - FilterHolder_mc.Menu_mc
		msvc::unique_ptr<BSGFxShaderFXTarget> loadingIcon;                  // 108 - VaultTecLoading_mc
		msvc::unique_ptr<BSGFxShaderFXTarget> backgroundScreen;             // 110 - Background_mc
		std::uint16_t                         moviePlayIndex;               // 118
		float                                 movieDelayTimer;              // 11C
		bool                                  postInstallationInitialized;  // 120
		bool                                  readyToStartGame;             // 121
		float                                 movieDelayTimerConfig;        // 124 - what movieDelayTimer starts from
		BSTArray<BSStringT<char>>             randomMoviePlaylist;          // 128
	};
	static_assert(sizeof(StreamingInstallMenu) == 0x140);

	class __declspec(novtable) TitleSequenceMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TitleSequenceMenu };
		static constexpr auto VTABLE{ VTABLE::TitleSequenceMenu };
		static constexpr auto MENU_NAME{ "TitleSequenceMenu"sv };

		virtual ~TitleSequenceMenu();  // 00

		// override (GameMenuBase)
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03
	};
	static_assert(sizeof(TitleSequenceMenu) == 0xE0);

	class __declspec(novtable) TutorialMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TutorialMenu };
		static constexpr auto VTABLE{ VTABLE::TutorialMenu };
		static constexpr auto MENU_NAME{ "TutorialMenu"sv };

		virtual ~TutorialMenu();  // 00

		// override (GameMenuBase)
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03
	};
	static_assert(sizeof(TutorialMenu) == 0xE0);

	// MessageBoxMenu's movie: its own shader target and the two background rectangles.
	class __declspec(novtable) MessageBoxMenu::FXMessageBoxMenu :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MessageBoxMenu__FXMessageBoxMenu };
		static constexpr auto VTABLE{ VTABLE::MessageBoxMenu__FXMessageBoxMenu };

		// members
		BSGFxShaderFXTarget bgRect;       // B0 - "BGRect_mc"
		BSGFxShaderFXTarget bgRectBlack;  // 160 - "BGRectBlack_mc"
	};
	static_assert(sizeof(MessageBoxMenu::FXMessageBoxMenu) == 0x210);

	// Bethesda.net's "download all" menu: 1.10.984 and later only (not in 1.10.163 or VR).
	class __declspec(novtable) DownloadAllMenu :
		public GameMenuBase  // 00
	{
	public:
		static constexpr auto VTABLE{ VTABLE::DownloadAllMenu };
		static constexpr auto MENU_NAME{ "DownloadAllMenu"sv };

		class FXDownloadAll;

		virtual ~DownloadAllMenu();  // 00

		// override (GameMenuBase)
		virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& a_message) override;  // 03
	};
	static_assert(sizeof(DownloadAllMenu) == 0xE0);

	// Bethesda.net's login menu: 1.11.x only.
	class __declspec(novtable) LoginMenu :
		public GameMenuBase,                     // 00
		public BSTEventSink<MenuOpenCloseEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::LoginMenu };
		static constexpr auto VTABLE{ VTABLE::LoginMenu };
		static constexpr auto MENU_NAME{ "LoginMenu"sv };

		virtual ~LoginMenu();  // 00

		// members
		std::uint64_t unkE8;  // E8
	};
	static_assert(sizeof(LoginMenu) == 0xF0);

	namespace Workshop
	{
		/**
		 * A ExamineConfirmMenu::ICallback of the engine's.
		 */
		class __declspec(novtable) RequestScrapCallback :
			public ExamineConfirmMenu::ICallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::Workshop__RequestScrapCallback };
			static constexpr auto VTABLE{ VTABLE::Workshop__RequestScrapCallback };

			// members
			ObjectRefHandle scrapRef;     // 10 - what is to be scrapped
			std::uint8_t    unk18[0x38];  // 18
		};
		static_assert(sizeof(RequestScrapCallback) == 0x50);
	}

	/**
	 * A ExamineConfirmMenu::InitData of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) ExamineConfirmMenu::InitDataBuild :
		public ExamineConfirmMenu::InitData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExamineConfirmMenu__InitDataBuild };
		static constexpr auto VTABLE{ VTABLE::ExamineConfirmMenu__InitDataBuild };

		// members
		std::uint8_t unk20[0x20];  // 20
	};
	static_assert(sizeof(ExamineConfirmMenu::InitDataBuild) == 0x40);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) ContainerMenuBase::IValidFunc
	{
	public:
		static constexpr auto RTTI{ RTTI::ContainerMenuBase__IValidFunc };
		static constexpr auto VTABLE{ VTABLE::ContainerMenuBase__IValidFunc };

		// add
		virtual bool operator()(BGSInventoryItem& a_item, std::uint32_t a_stackID);  // 00
	};
	static_assert(sizeof(ContainerMenuBase::IValidFunc) == 0x8);

	/**
	 * A REFREventCallbacks::IEventCallback of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) TerminalRunResultsCallback :
		public REFREventCallbacks::IEventCallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TerminalRunResultsCallback };
		static constexpr auto VTABLE{ VTABLE::TerminalRunResultsCallback };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(TerminalRunResultsCallback) == 0x20);

	/**
	 * The caravan (supply line) menu of the workshop. Its fields are not mapped; FXWorkshopCaravanMenu is the shader
	 * target of its movie.
	 */
	class __declspec(novtable) Workshop_CaravanMenu :
		public GameMenuBase  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::Workshop_CaravanMenu };
		static constexpr auto VTABLE{ VTABLE::Workshop_CaravanMenu };

		class FXWorkshopCaravanMenu;

		// members
		std::uint8_t    currentData[0x50];  // E0 - what nsWS_Caravan::MessageData brings
		BSStringT<char> confirmText;        // 130
		std::uint8_t    unk140[2];          // 140
		bool            skipHeader;         // 142
		std::uint8_t    unk143[5];          // 143
	};
	static_assert(sizeof(Workshop_CaravanMenu) == 0x148);

	/**
	 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) Workshop_CaravanMenu::FXWorkshopCaravanMenu :
		public BSGFxShaderFXTarget  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::Workshop_CaravanMenu__FXWorkshopCaravanMenu };
		static constexpr auto VTABLE{ VTABLE::Workshop_CaravanMenu__FXWorkshopCaravanMenu };

		// members
		std::uint8_t unkB0[0x2C0];  // 0B0
	};
	static_assert(sizeof(Workshop_CaravanMenu::FXWorkshopCaravanMenu) == 0x370);

	/**
	 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ExamineMenu::FXExamineMenu :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExamineMenu__FXExamineMenu };
		static constexpr auto VTABLE{ VTABLE::ExamineMenu__FXExamineMenu };

		class FXExamineSubMenu;

		// members
		std::uint8_t unkB0[0x880];  // B0
	};
	static_assert(sizeof(ExamineMenu::FXExamineMenu) == 0x930);

	namespace nsPipboyMenu
	{
		/**
		 * Whether survival lets the player fast travel to a marker of the Pip-Boy's map: always true in the other difficulties
		 * and for marker -1.
		 */
		[[nodiscard]] inline bool CheckHardcoreFastTravel(std::uint32_t a_markerID)
		{
			using func_t = decltype(&CheckHardcoreFastTravel);
			static REL::Relocation<func_t> func{ REL::RelocationID(1327120, 2224206) };  // VR: tested
			return func(a_markerID);
		}
	}

	namespace BuildABot
	{
		/**
		 * A BSInputEventSingleUser of the engine's.
		 */
		class __declspec(novtable) InputHandler :
			public BSInputEventSingleUser  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BuildABot__InputHandler };
			static constexpr auto VTABLE{ VTABLE::BuildABot__InputHandler };

			// members
			float timeDelta;      // 20
			bool  mouseRotation;  // 24 - moving the mouse turns the robot
		};
		static_assert(sizeof(InputHandler) == 0x28);
	}

	/**
	 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped. Only 1.10.984 and 1.11 have it.
	 */
	class __declspec(novtable) DownloadAllMenu::FXDownloadAll :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DownloadAllMenu__FXDownloadAll };
		static constexpr auto VTABLE{ VTABLE::DownloadAllMenu__FXDownloadAll };

		// members
		std::uint8_t unkB0[0x160];  // B0
	};
	static_assert(sizeof(DownloadAllMenu::FXDownloadAll) == 0x210);

	/**
	 * A BSGFxShaderFXTarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ExamineMenu::FXExamineMenu::FXExamineSubMenu :
		public BSGFxShaderFXTarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ExamineMenu__FXExamineMenu__FXExamineSubMenu };
		static constexpr auto VTABLE{ VTABLE::ExamineMenu__FXExamineMenu__FXExamineSubMenu };

		// members
		std::uint8_t unkB0[0xB0];  // B0
	};
	static_assert(sizeof(ExamineMenu::FXExamineMenu::FXExamineSubMenu) == 0x160);

	/**
	 * An IMessageBoxCallback of the engine's. It adds no fields. Only 1.11 has it.
	 */
	class __declspec(novtable) StartMenuBase::noConnectionLoadOrder :
		public IMessageBoxCallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StartMenuBase__noConnectionLoadOrder };
		static constexpr auto VTABLE{ VTABLE::StartMenuBase__noConnectionLoadOrder };

		// override (IMessageBoxCallback)
		~noConnectionLoadOrder() override;                   // 00
		void operator()(std::uint8_t a_buttonIdx) override;  // 01
	};
	static_assert(sizeof(StartMenuBase::noConnectionLoadOrder) == 0x10);

	namespace nsBarterMenu
	{
		/**
		 * Which items of an inventory the barter menu lists.
		 */
		class __declspec(novtable) ValidFunc :
			public ContainerMenuBase::IValidFunc  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsBarterMenu__ValidFunc };
			static constexpr auto VTABLE{ VTABLE::nsBarterMenu__ValidFunc };

			// override (ContainerMenuBase::IValidFunc)
			bool operator()(BGSInventoryItem& a_item, std::uint32_t a_stackID) override;  // 00

			// members
			ObjectRefHandle    inventoryRef;  // 08 - whose inventory it is
			ContainerMenuBase& menu;          // 10
			Actor*             vendor;        // 18
		};
		static_assert(sizeof(ValidFunc) == 0x20);
	}

	namespace nsContainerMenu
	{
		/**
		 * Which items of an inventory the container menu lists.
		 */
		class __declspec(novtable) ValidFunc :
			public ContainerMenuBase::IValidFunc  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsContainerMenu__ValidFunc };
			static constexpr auto VTABLE{ VTABLE::nsContainerMenu__ValidFunc };

			// override (ContainerMenuBase::IValidFunc)
			bool operator()(BGSInventoryItem& a_item, std::uint32_t a_stackID) override;  // 00

			// members
			ObjectRefHandle    inventoryRef;    // 08 - whose inventory it is
			ContainerMenuBase& menu;            // 10
			std::uint32_t      mode;            // 18 - the container menu's mode
			std::int32_t       detectionLevel;  // 1C - how well the inventory's owner sees the player
		};
		static_assert(sizeof(ValidFunc) == 0x20);
	}

	namespace nsStartMenu_InputMapping
	{
		/**
		 * Waits for the key the player presses for an input in the pause menu's list, and maps it.
		 */
		class __declspec(novtable) RemapHandler :
			public BSInputEventReceiver  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsStartMenu_InputMapping__RemapHandler };
			static constexpr auto VTABLE{ VTABLE::nsStartMenu_InputMapping__RemapHandler };

			// override (BSInputEventReceiver)
			void PerformInputProcessing(const InputEvent* a_queueHead) override;  // 00

			// members
			Scaleform::Ptr<Scaleform::GFx::Movie> movie;      // 10
			const char*                           event;      // 18 - the input whose key is changed; null when none is
			Scaleform::GFx::Value                 entryList;  // 20 - the list of the inputs
			Scaleform::GFx::Value                 menuObj;    // 40
		};
		static_assert(sizeof(RemapHandler) == 0x60);
	}

	/**
	 * A message box of the engine's own code, with fixed texts for its buttons.
	 */
	class BGSMessageBox
	{
	public:
		/**
		 * Asks a question in a box. The low four bits of a_type are as for the system's MessageBox: 3 (yes, no, yes to
		 * all) and 4 (yes, no) show the game's own message box, and the call returns 1 at once; 0 and 2 show the
		 * system's, with a_caption as its title, and return its answer. What follows the caption isn't read. In the
		 * engine it is a constructor of BGSMessageBox; the name is ours.
		 */
		template <class... Args>
		[[nodiscard]] static std::int32_t Show(std::uint32_t a_type, const char* a_text, const char* a_caption, Args... a_args)
		{
			using func_t = std::int32_t (*)(std::uint32_t, const char*, const char*, ...);
			static REL::Relocation<func_t> func{ REL::RelocationID(1547437, 2227231) };  // VR: checked
			return func(a_type, a_text, a_caption, a_args...);
		}
	};
}
