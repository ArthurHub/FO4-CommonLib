#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/InputDevice.h"
#include "RE/Bethesda/UserEvents.h"

namespace RE
{
	class InputEvent;

	enum class PC_GAMEPAD_TYPE
	{
		kDirectX,
		kOrbis,

		kTotal
	};

	class ControlMap :
		public BSTSingletonSDM<ControlMap>  // 000
	{
	public:
		using InputContextID = UserEvents::INPUT_CONTEXT_ID;

		enum : std::uint32_t
		{
			kInvalid = static_cast<std::uint8_t>(-1)
		};

		struct UserEventMapping
		{
		public:
			// members
			BSFixedString                                           eventID;             // 00
			std::int32_t                                            inputKey;            // 08
			std::int8_t                                             byIndexInContext;    // 0C
			bool                                                    remappable;          // 0D
			bool                                                    linked;              // 0E
			REX::EnumSet<UserEvents::USER_EVENT_FLAG, std::int32_t> userEventGroupFlag;  // 10
		};
		static_assert(sizeof(UserEventMapping) == 0x18);

		struct InputContext
		{
		public:
			// members
			BSTArray<UserEventMapping> deviceMappings[std::to_underlying(INPUT_DEVICE::kSupported)];  // 00
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(InputContext) == 0x90);
#else
		static_assert(sizeof(InputContext) == 0x48);
#endif

		struct LinkedMapping
		{
		public:
			// members
			BSFixedString                                            linkedMappingName;     // 00
			REX::EnumSet<UserEvents::INPUT_CONTEXT_ID, std::int32_t> linkedMappingContext;  // 08
			REX::EnumSet<INPUT_DEVICE, std::int32_t>                 device;                // 0C
			REX::EnumSet<UserEvents::INPUT_CONTEXT_ID, std::int32_t> linkFromContext;       // 10
			BSFixedString                                            linkFromName;          // 18
		};
		static_assert(sizeof(LinkedMapping) == 0x20);

		[[nodiscard]] static ControlMap* GetSingleton()
		{
			static REL::Relocation<ControlMap**> singleton{ REL::RelocationID(325206, 2692014, 325206, 4799307) };
			return *singleton;
		}

		/**
		* Reads control map text, as the constructor passes it the game's built-in map. F4SE hooks its start to read
		* Data\F4SE\CustomControlMap.txt after it.
		*/
		void DoLoadControlMapFile(const char* a_text)
		{
			using func_t = decltype(&ControlMap::DoLoadControlMapFile);
			static REL::Relocation<func_t> func{ REL::RelocationID(1499827, 2268353) };  // VR: tested
			return func(this, a_text);
		}

		std::uint32_t GetMappedKey(std::string_view a_eventID, INPUT_DEVICE a_device, InputContextID a_context = InputContextID::kMainGameplay) const
		{
			assert(a_device < INPUT_DEVICE::kTotal);
			assert(a_context < InputContextID::kTotal);

			if (controlMaps[std::to_underlying(a_context)]) {
				const auto&   mappings = controlMaps[std::to_underlying(a_context)]->deviceMappings[std::to_underlying(a_device)];
				BSFixedString eventID(a_eventID);
				for (auto& mapping : mappings) {
					if (mapping.eventID == eventID) {
						return mapping.inputKey;
					}
				}
			}

			return kInvalid;
		}

		bool PopInputContext(UserEvents::INPUT_CONTEXT_ID a_context)
		{
			using func_t = decltype(&ControlMap::PopInputContext);
			static REL::Relocation<func_t> func{ REL::RelocationID(74587, 2268336) };
			return func(this, a_context);
		}

		void PushInputContext(UserEvents::INPUT_CONTEXT_ID a_context)
		{
			using func_t = decltype(&ControlMap::PushInputContext);
			static REL::Relocation<func_t> func{ REL::RelocationID(1404410, 2268335) };
			return func(this, a_context);
		}

		bool RemapButton(BSFixedString const& a_id, INPUT_DEVICE a_device, std::int32_t a_buttonID)
		{
			using func_t = decltype(&ControlMap::RemapButton);
			static REL::Relocation<func_t> func{ REL::RelocationID(11351, 2268330) };
			return func(this, a_id, a_device, a_buttonID);
		}

		void SaveRemappings()
		{
			using func_t = decltype(&ControlMap::SaveRemappings);
			static REL::Relocation<func_t> func{ REL::RelocationID(1141541, 2268331) };  // VR: checked
			return func(this);
		}

		void SetTextEntryMode(bool a_enable)
		{
			using func_t = decltype(&ControlMap::SetTextEntryMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(1270079, 2268339, 1270079, 4491359) };
			return func(this, a_enable);
		}

		void SetIgnoreKeyboardMouse(bool a_value) noexcept { ignoreKeyboardMouse = a_value; }

		/**
		 * Gives an input event the user event its key is mapped to now. Only an event whose strUserEvent is "" gets one: an
		 * event's own default, a string without a pool entry, is left as it is. No twin was found on 1.10.984 and later.
		 */
		void MapToUserEvent(InputEvent* a_event)
		{
			using func_t = decltype(&ControlMap::MapToUserEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(647956, 0) };  // VR: checked
			return func(this, a_event);
		}

		// members
		// VR has one context less (see INPUT_CONTEXT_ID), so every member after controlMaps sits 8 lower:
		// linkedMappings at 108, contextPriorityStack at 120, byTextEntryCount at 138, as the constructor
		// 0x1BB38D0 builds them
		InputContext*                                                      controlMaps[std::to_underlying(UserEvents::INPUT_CONTEXT_ID::kTotal)];  // 008
		BSTArray<LinkedMapping>                                            linkedMappings;                                                         // 110
		BSTArray<REX::EnumSet<UserEvents::INPUT_CONTEXT_ID, std::int32_t>> contextPriorityStack;                                                   // 128
		std::int8_t                                                        byTextEntryCount;                                                       // 140
		bool                                                               ignoreKeyboardMouse;                                                    // 141
		bool                                                               ignoreActivateDisabledEvents;                                           // 142
		REX::EnumSet<PC_GAMEPAD_TYPE, std::int32_t>                        pcGamePadMapType;                                                       // 144
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(ENABLE_FALLOUT_NG) && !defined(ENABLE_FALLOUT_F4)
	static_assert(offsetof(ControlMap, contextPriorityStack) == 0x120);
	static_assert(offsetof(ControlMap, byTextEntryCount) == 0x138);
	static_assert(sizeof(ControlMap) == 0x140);
#else
	static_assert(sizeof(ControlMap) == 0x148);
#endif
}
