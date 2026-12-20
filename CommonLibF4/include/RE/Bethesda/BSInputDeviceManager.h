#pragma once

#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/InputDevice.h"

namespace RE
{
	class __declspec(novtable) BSInputDevice
	{
	public:
		static constexpr auto RTTI{ RTTI::BSInputDevice };
		static constexpr auto VTABLE{ VTABLE::BSInputDevice };

		struct InputButton
		{
		public:
			// members
			BSFixedStringCS name;          // 00
			float           heldDownSecs;  // 08
			std::uint32_t   keyCode;       // 0C
		};
		static_assert(sizeof(InputButton) == 0x10);

		// add
		virtual void Initialize() = 0;                     // 00
		virtual void Poll(float a_pollDelta) = 0;          // 01
		virtual void Shutdown() = 0;                       // 02
		virtual bool IsConnected() const { return true; }  // 03
		virtual ~BSInputDevice();                          // 04
		virtual void ClearInputState() = 0;                // 05

		// members
		REX::EnumSet<INPUT_DEVICE, std::int32_t>   deviceType;       // 08
		std::int32_t                               deviceID;         // 0C
		BSTHashMap<std::uint32_t, InputButton*>    deviceButtons;    // 10
		BSTHashMap<BSFixedStringCS, std::uint32_t> buttonNameIDMap;  // 40
	};
	static_assert(sizeof(BSInputDevice) == 0x70);

	// What lights the gamepad's light bar: the places of BSInputDeviceManager::deviceLightStates. The first that is on wins.
	enum class INPUT_DEVICE_LIGHT_STATE
	{
		kDeviceLightStatePowerArmorLight = 0,
		kDeviceLightStatePowerArmor = 1,
		kDeviceLightStatePipboyLight = 2
	};

	class BSInputDeviceManager :
		public BSTSingletonSDM<BSInputDeviceManager>  // 00
	{
	public:
		enum class BS_DEVICES
		{
			kKeyboard,
			kMouse,
			kGamepad,
			kDebugGamepad,  // null on 1.10.984 and 1.11.x, unless the game's own debug flag is on
			kVirtualKeyboard,
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			kLeftWand,
			kRightWand,
#endif

			kTotal  // 5, VR 7
		};

		[[nodiscard]] static BSInputDeviceManager* GetSingleton()
		{
			static REL::Relocation<BSInputDeviceManager**> singleton{ REL::RelocationID(1284221, 2694300, 1284221, 4807767) };
			return *singleton;
		}

		[[nodiscard]] BSInputDevice* GetGamepad() const noexcept
		{
			return devices[std::to_underlying(BS_DEVICES::kGamepad)];
		}

		[[nodiscard]] bool IsGamepadConnected() const
		{
			const auto gamepad = GetGamepad();
			return gamepad && gamepad->IsConnected();
		}

		// members
		BSInputDevice* devices[std::to_underlying(BS_DEVICES::kTotal)];  // 08
		bool           deviceLightStates[3];                             // 30, VR 40
		bool           queuedGamepadEnableValue;                         // 33, VR 43
		bool           valueQueued;                                      // 34, VR 44
		bool           pollingEnabled;                                   // 35, VR 45
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		bool unk46;  // VR 46 - keeps ControlMap::ignoreKeyboardMouse false with a gamepad connected
#endif
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(offsetof(BSInputDeviceManager, pollingEnabled) == 0x45);
	static_assert(sizeof(BSInputDeviceManager) == 0x48);
#else
	static_assert(sizeof(BSInputDeviceManager) == 0x38);
#endif
}
