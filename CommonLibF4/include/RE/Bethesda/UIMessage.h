#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSPointerHandle.h"
#include "RE/Bethesda/BSStringT.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/Scaleform/GFx/GFx_Event.h"

namespace RE
{
	class NiBinaryStream;

	namespace BSScript
	{
		class IVirtualMachine;
	}

	class BGSKeyword;
	class BGSListForm;
	class BGSLocation;
	class IFadeDoneCallback;
	class IPromptMenuRequest;
	class TESForm;

	enum class UI_MESSAGE_RESULTS
	{
		kHandled,
		kIgnore,
		kPassOn
	};

	enum class UI_MESSAGE_TYPE
	{
		kUpdate,
		kShow,
		kReshow,
		kHide,
		kForceHide,
		kScaleformEvent,
		kUserEvent,
		kInventoryUpdate,
		kUserProfileChange,
		kMUStatusChange,
		kResumeCaching,
		kUpdateController,
		kChatterEvent,
		kTotal
	};

	class IUIMessageData;

	class __declspec(novtable) UIMessage
	{
	public:
		static constexpr auto RTTI{ RTTI::UIMessage };
		static constexpr auto VTABLE{ VTABLE::UIMessage };

		virtual ~UIMessage() = default;  // 00

		virtual IUIMessageData*       QData() { return nullptr; }        // 02
		virtual const IUIMessageData* QData() const { return nullptr; }  // 01

		F4_HEAP_REDEFINE_NEW(UIMessage);

		// members
		BSFixedString                               menu;                             // 08
		REX::EnumSet<UI_MESSAGE_TYPE, std::int32_t> type{ UI_MESSAGE_TYPE::kTotal };  // 10
	};
	static_assert(sizeof(UIMessage) == 0x18);

	class __declspec(novtable) IUIMessageData :
		public UIMessage  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IUIMessageData };
		static constexpr auto VTABLE{ VTABLE::IUIMessageData };

		// override (UIMessage)
		IUIMessageData*       QData() override { return this; }        // 02
		const IUIMessageData* QData() const override { return this; }  // 01
	};
	static_assert(sizeof(IUIMessageData) == 0x18);

	class __declspec(novtable) BSUIMessageData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSUIMessageData };
		static constexpr auto VTABLE{ VTABLE::BSUIMessageData };

		static void SendUIBoolMessage(const BSFixedString& a_menuName, UI_MESSAGE_TYPE a_type, bool a_value)
		{
			using func_t = decltype(&BSUIMessageData::SendUIBoolMessage);
			static REL::Relocation<func_t> func{ REL::VariantID(1388308, 2284981, 0x20D99C0) };  // VR: checked
			return func(a_menuName, a_type, a_value);
		}

		static void SendUIStringMessage(const BSFixedString& a_menuName, UI_MESSAGE_TYPE a_type, const BSFixedString& a_string)
		{
			using func_t = decltype(&BSUIMessageData::SendUIStringMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1270833, 2284977) };
			return func(a_menuName, a_type, a_string);
		}

		static void SendUIPtrMessage(const BSFixedString& a_menuName, UI_MESSAGE_TYPE a_type, void* a_data)
		{
			using func_t = decltype(&BSUIMessageData::SendUIPtrMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(1374542, 2284982) };
			return func(a_menuName, a_type, a_data);
		}

		static void SendUIStringUIntMessage(const BSFixedString& a_menuName, UI_MESSAGE_TYPE a_type, const BSFixedString& a_fixedString, std::uint32_t a_data)
		{
			using func_t = decltype(&BSUIMessageData::SendUIStringUIntMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(99795, 2284979) };
			return func(a_menuName, a_type, a_fixedString, a_data);
		}

		// Queues a message to a menu that carries a number (data.u).
		static void SendUIUIntMessage(const BSFixedString& a_menuName, UI_MESSAGE_TYPE a_type, std::uint32_t a_data)
		{
			using func_t = decltype(&BSUIMessageData::SendUIUIntMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(141019, 2284976) };  // VR: tested
			return func(a_menuName, a_type, a_data);
		}

		// members
		BSStringT<char>* string{ nullptr };  // 18
		BSFixedString    fixedString;        // 20
		union
		{
			std::uint32_t u;
			void*         p{ nullptr };
			float         f;
			bool          b;
		} data;  // 28
	};
	static_assert(sizeof(BSUIMessageData) == 0x30);

	class __declspec(novtable) BSUIScaleformData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSUIScaleformData };
		static constexpr auto VTABLE{ VTABLE::BSUIScaleformData };

		// Sends an input event to a menu's movie. The message owns the event from here on.
		static void SendUIScaleformEvent(const BSFixedString& a_menuName, Scaleform::GFx::Event* a_event)
		{
			using func_t = decltype(&BSUIScaleformData::SendUIScaleformEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(922159, 2284983) };  // VR: checked
			return func(a_menuName, a_event);
		}

		// members
		Scaleform::GFx::Event* scaleformEvent{ nullptr };  // 18
	};
	static_assert(sizeof(BSUIScaleformData) == 0x20);

	/**
	 * What Console::ProcessMessage is asked to do: select a reference, run a batch file, clear the history.
	 */
	class __declspec(novtable) ConsoleData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ConsoleData };
		static constexpr auto VTABLE{ VTABLE::ConsoleData };

		// members
		std::uint32_t   request;  // 18 - what the console is to do; 5 when made
		std::uint64_t   unk20;    // 20
		ObjectRefHandle ref;      // 28 - the one to select, or the one a batch file runs on
		NiBinaryStream* file;     // 30 - the batch file to run
	};
	static_assert(sizeof(ConsoleData) == 0x38);

	/**
	 * A IUIMessageData of the engine's.
	 */
	struct __declspec(novtable) FaderData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FaderData };
		static constexpr auto VTABLE{ VTABLE::FaderData };

		// members
		IFadeDoneCallback* callback;          // 18 - counted
		std::uint32_t      flags;             // 20 - bit 1: white at once, without a fade
		float              minSeconds;        // 24 - the least time the screen stays covered
		float              fadeDuration;      // 28 - in seconds
		std::uint8_t       faderDepth;        // 2C
		bool               fadeOut;           // 2D
		bool               blackFade;         // 2E - false: white
		bool               remainVisible;     // 2F
		bool               freezeFrame;       // 30
		bool               blockPlayerInput;  // 31
	};
	static_assert(sizeof(FaderData) == 0x38);

	/**
	 * A IUIMessageData of the engine's.
	 */
	class __declspec(novtable) HUDDataBase :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDDataBase };
		static constexpr auto VTABLE{ VTABLE::HUDDataBase };

		// members
		BSFixedString messageType;  // 18
		std::uint32_t dataType;     // 20 - which class of data it is: 1 HUDData, 2 HUDActionPointData
	};
	static_assert(sizeof(HUDDataBase) == 0x28);

	/**
	 * A HUDDataBase of the engine's.
	 */
	class __declspec(novtable) HUDActionPointData :
		public HUDDataBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDActionPointData };
		static constexpr auto VTABLE{ VTABLE::HUDActionPointData };

		// members
		BSTSmallArray<float, 16> segmentWidths;  // 28 - AddSegment takes no more than 16
	};
	static_assert(sizeof(HUDActionPointData) == 0x78);

	/**
	 * A HUDDataBase of the engine's.
	 */
	class __declspec(novtable) HUDData :
		public HUDDataBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::HUDData };
		static constexpr auto VTABLE{ VTABLE::HUDData };

		// members
		BSFixedStringCS text;   // 28
		BSFixedString   unk30;  // 30
		std::uint32_t   unk38;  // 38
		bool            flag;   // 3C
		std::uint32_t   unk40;  // 40 - to a HUDMeter, the HUDMeterType the message is for
		std::uint32_t   unk44;  // 44
		float           value;  // 48
	};
	static_assert(sizeof(HUDData) == 0x50);

	/**
	 * A IUIMessageData of the engine's.
	 */
	class __declspec(novtable) OpenBarterMenuMessage :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::OpenBarterMenuMessage };
		static constexpr auto VTABLE{ VTABLE::OpenBarterMenuMessage };

		// members
		ActorHandle vendor;  // 18
	};
	static_assert(sizeof(OpenBarterMenuMessage) == 0x20);

	/**
	 * A IUIMessageData of the engine's.
	 */
	class __declspec(novtable) OpenContainerMenuMessage :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::OpenContainerMenuMessage };
		static constexpr auto VTABLE{ VTABLE::OpenContainerMenuMessage };

		// members
		ObjectRefHandle container;  // 18 - from here on: a copy of an OpenContainerMenuEventData
		std::uint32_t   mode;       // 1C
		bool            unk20;      // 20
	};
	static_assert(sizeof(OpenContainerMenuMessage) == 0x28);

	/**
	 * A IUIMessageData of the engine's.
	 */
	class __declspec(novtable) PromptMenuData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::PromptMenuData };
		static constexpr auto VTABLE{ VTABLE::PromptMenuData };

		// members
		IPromptMenuRequest* request;  // 18 - counted
	};
	static_assert(sizeof(PromptMenuData) == 0x20);

	/**
	 * A IUIMessageData of the engine's.
	 */
	class __declspec(novtable) RefHandleUIData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::RefHandleUIData };
		static constexpr auto VTABLE{ VTABLE::RefHandleUIData };

		// members
		ObjectRefHandle handle;  // 18
	};
	static_assert(sizeof(RefHandleUIData) == 0x20);

	/**
	 * A IUIMessageData of the engine's.
	 */
	class __declspec(novtable) TESFormUIData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TESFormUIData };
		static constexpr auto VTABLE{ VTABLE::TESFormUIData };

		// members
		TESForm* form;  // 18
	};
	static_assert(sizeof(TESFormUIData) == 0x20);

	namespace nsPlayBinkMenu
	{
		/**
		 * A IUIMessageData of the engine's. Its fields are not mapped.
		 */
		struct __declspec(novtable) InitDataMessage :
			public IUIMessageData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsPlayBinkMenu__InitDataMessage };
			static constexpr auto VTABLE{ VTABLE::nsPlayBinkMenu__InitDataMessage };

			// members
			std::uint8_t unk18[0x10];  // 18
		};
		static_assert(sizeof(InitDataMessage) == 0x28);
	}

	namespace nsWS_Caravan
	{
		/**
		 * A IUIMessageData of the engine's.
		 */
		class __declspec(novtable) MessageData :
			public IUIMessageData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::nsWS_Caravan__MessageData };
			static constexpr auto VTABLE{ VTABLE::nsWS_Caravan__MessageData };

			// members
			ObjectRefHandle            ref;                // 18
			const BGSKeyword*          resultKeyword;      // 20 - given to the location that is chosen
			const BGSListForm*         includeList;        // 28 - keywords of the locations to show
			const BGSListForm*         excludeList;        // 30
			const BGSLocation*         highlightLocation;  // 38
			BSScript::IVirtualMachine* vm;                 // 40 - counted
			std::uint32_t              scriptStackID;      // 48 - what waits for the choice
			std::uint8_t               unk4C[0x1C];        // 4C
		};
		static_assert(sizeof(MessageData) == 0x68);
	}

	namespace DialogueMenuUtils
	{
		/**
		 * A IUIMessageData of the engine's.
		 */
		class __declspec(novtable) DialogueMessageData :
			public IUIMessageData  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::DialogueMenuUtils__DialogueMessageData };
			static constexpr auto VTABLE{ VTABLE::DialogueMenuUtils__DialogueMessageData };

			// members
			std::uint8_t    buttonID;             // 18
			BSStringT<char> infoText;             // 20
			BSFixedString   action;               // 30
			std::uint8_t    challengeDifficulty;  // 38
			bool            flag;                 // 39
		};
		static_assert(sizeof(DialogueMessageData) == 0x40);
	}

	/**
	 * A IUIMessageData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) InventoryUpdateData :
		public IUIMessageData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::InventoryUpdateData };
		static constexpr auto VTABLE{ VTABLE::InventoryUpdateData };

		// members
		ObjectRefHandle ref;     // 18 - whose inventory changed
		TESBoundObject* object;  // 20 - in what: null for all of it
	};
	static_assert(sizeof(InventoryUpdateData) == 0x28);
}
