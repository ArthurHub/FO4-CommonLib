#pragma once

#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/InputDevice.h"
#include "RE/Bethesda/InputEvent.h"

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

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	/**
	 * VR only: a wand as an input device, abstract (Initialize, Poll, Shutdown and ClearInputState are pure). Its
	 * constructor (VR 0x1BBFC10) sets deviceType from the headset's tracking system. Where it ends isn't proven. No IDs.
	 */
	class __declspec(novtable) BSVIVEControllerDevice :
		public BSInputDevice  // 00
	{
	public:
		// members
		std::uint32_t unk70;  // 70
		std::int32_t  unk74;  // 74 - -1 from the constructor
	};

	/**
	 * VR only: the wand device the game makes (VR 0x1BBCC70 allocates 0x1B0; constructor 0x1BBCFD0). No IDs.
	 */
	class __declspec(novtable) BSPCVIVEControllerDevice :
		public BSVIVEControllerDevice  // 00
	{
	public:
		// members
		std::byte unk078[0x88];  // 078
		std::byte unk100[0x50];  // 100 - built by VR 0x1BAB1B0
		std::byte unk150[0x1C];  // 150 - built by VR 0x1BBFD90
		std::byte unk16C[0x1C];  // 16C - built by VR 0x1BBFD90
		std::byte unk188[0x28];  // 188
	};
	static_assert(sizeof(BSPCVIVEControllerDevice) == 0x1B0);
#endif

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

		/**
		 * Whether a gamepad is connected; on VR false while unk46 has it switched off, as in the game's own.
		 */
		[[nodiscard]] bool IsGamepadConnected() const
		{
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			if (unk46) {
				return false;
			}
#endif
			const auto gamepad = GetGamepad();
			return gamepad && gamepad->IsConnected();
		}

		/**
		 * Whether the game plays with the gamepad: it is connected, and on VR unk46 is clear (IsGamepadConnected).
		 */
		[[nodiscard]] bool QUsingGamepad() const
		{
			using func_t = decltype(&BSInputDeviceManager::QUsingGamepad);
			static REL::Relocation<func_t> func{ REL::RelocationID(875683, 2268386) };  // VR: tested
			return func(this);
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

	/**
	 * Tells a menu the way a thumbstick points, again and again while it is held.
	 */
	struct ThumbstickDirectionHandler
	{
	public:
		// members
		float                                     repeatTimer;      // 00 - until the way is told again, in seconds
		float                                     longRepeatRate;   // 04 - the first times
		float                                     shortRepeatRate;  // 08 - after some repeats
		REX::EnumSet<DIRECTION_VAL, std::int32_t> pressedDir;       // 0C
		std::uint32_t                             numRepeats;       // 10
		float                                     heldTime;         // 14
		bool                                      repeat;           // 18
		bool                                      debounce;         // 19 - nothing until the stick was let go
	};
	static_assert(sizeof(ThumbstickDirectionHandler) == 0x1C);

	/**
	 * A BSInputDevice of the engine's.
	 */
	class __declspec(novtable) BSGamepadDevice :
		public BSInputDevice  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGamepadDevice };
		static constexpr auto VTABLE{ VTABLE::BSGamepadDevice };

		// a gamepad at one moment: as XInput has it, and as the engine works it out (sticks from -1 to 1 without their dead zone)
		struct GamepadState
		{
		public:
			// members
			std::uint32_t packetNumber;       // 00
			std::uint16_t buttons;            // 04 - REX::W32::XINPUT_GAMEPAD_BUTTON
			std::uint8_t  leftTrigger;        // 06
			std::uint8_t  rightTrigger;       // 07
			std::int16_t  thumbLX;            // 08
			std::int16_t  thumbLY;            // 0A
			std::int16_t  thumbRX;            // 0C
			std::int16_t  thumbRY;            // 0E
			float         leftTriggerValue;   // 10
			float         rightTriggerValue;  // 14
			float         leftStickX;         // 18
			float         leftStickY;         // 1C
			float         rightStickX;        // 20
			float         rightStickY;        // 24
		};
		static_assert(sizeof(GamepadState) == 0x28);

		// add
		virtual void SetVibration(float a_left, float a_right);                                                   // 06 - XInput's motor speeds, 0 to 65535
		virtual void SetDirectionRepeatRates(float a_shortRate, float a_longRate, bool a_left);                   // 07 - of the left stick's direction handler or the right one's
		virtual void ResetDirectionRepeatRates(bool a_left);                                                      // 08 - back to the INI's
		virtual void Unk_09();                                                                                    // 09 - does nothing on PC
		virtual void Unk_0A();                                                                                    // 0A - does nothing on PC
		virtual bool Unk_0B();                                                                                    // 0B - false on PC
		virtual void NormalizeThumbstickValue(std::int32_t a_x, std::int32_t a_y, float& a_outX, float& a_outY);  // 0C - to -1 to 1
		virtual void Unk_0D();                                                                                    // 0D - does nothing on PC

		// members
		ThumbstickDirectionHandler leftDirectionHandler;   // 70
		ThumbstickDirectionHandler rightDirectionHandler;  // 8C
		std::int32_t               forceGamepadID;         // A8 - -1 for the first one connected
		bool                       connected;              // AC
		bool                       listeningForInput;      // AD
	};
	static_assert(sizeof(BSGamepadDevice) == 0xB0);

	/**
	 * A connected gamepad. BSPCGamepadDeviceHandler::device is the one the game reads.
	 */
	class __declspec(novtable) BSPCGamepadDeviceDelegate :
		public BSGamepadDevice  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPCGamepadDeviceDelegate };
		static constexpr auto VTABLE{ VTABLE::BSPCGamepadDeviceDelegate };

		// members
		std::uint64_t unkB0;          // B0
		GamepadState  previousState;  // B8
		GamepadState  currentState;   // E0 - Poll reads it
	};
	static_assert(sizeof(BSPCGamepadDeviceDelegate) == 0x108);

	/**
	 * A BSPCGamepadDeviceDelegate of the engine's. It adds no fields to BSPCGamepadDeviceDelegate.
	 */
	class __declspec(novtable) BSPCGamepadDevice :
		public BSPCGamepadDeviceDelegate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPCGamepadDevice };
		static constexpr auto VTABLE{ VTABLE::BSPCGamepadDevice };
	};
	static_assert(sizeof(BSPCGamepadDevice) == 0x108);

	/**
	 * A BSInputDevice of the engine's. It adds no fields to BSInputDevice.
	 */
	class __declspec(novtable) BSKeyboardDevice :
		public BSInputDevice  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSKeyboardDevice };
		static constexpr auto VTABLE{ VTABLE::BSKeyboardDevice };
	};
	static_assert(sizeof(BSKeyboardDevice) == 0x70);

	/**
	 * A BSKeyboardDevice of the engine's.
	 */
	class __declspec(novtable) BSPCKeyboardDevice :
		public BSKeyboardDevice  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPCKeyboardDevice };
		static constexpr auto VTABLE{ VTABLE::BSPCKeyboardDevice };

		/**
		 * Takes one raw input message (RAWINPUT) of the keyboard into the device's state.
		 */
		void ProcessWinPCRawInput(void* a_input)
		{
			using func_t = decltype(&BSPCKeyboardDevice::ProcessWinPCRawInput);
			static REL::Relocation<func_t> func{ REL::RelocationID(789103, 2268457) };  // VR: checked
			return func(this, a_input);
		}

		// members
		bool prevKeyStates[0x100];  // 070 - by virtual key code
		bool currKeyStates[0x100];  // 170
	};
	static_assert(sizeof(BSPCKeyboardDevice) == 0x270);

	/**
	 * A BSKeyboardDevice of the engine's. It adds no fields to BSKeyboardDevice.
	 */
	class __declspec(novtable) BSVirtualKeyboardDevice :
		public BSKeyboardDevice  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSVirtualKeyboardDevice };
		static constexpr auto VTABLE{ VTABLE::BSVirtualKeyboardDevice };

		// add
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
	};
	static_assert(sizeof(BSVirtualKeyboardDevice) == 0x70);

	/**
	 * A BSVirtualKeyboardDevice of the engine's. It adds no fields to BSVirtualKeyboardDevice.
	 */
	class __declspec(novtable) BSPCVirtualKeyboardDevice :
		public BSVirtualKeyboardDevice  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPCVirtualKeyboardDevice };
		static constexpr auto VTABLE{ VTABLE::BSPCVirtualKeyboardDevice };
	};
	static_assert(sizeof(BSPCVirtualKeyboardDevice) == 0x70);

	/**
	 * A BSInputDevice of the engine's.
	 */
	class __declspec(novtable) BSMouseDevice :
		public BSInputDevice  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSMouseDevice };
		static constexpr auto VTABLE{ VTABLE::BSMouseDevice };

		// members
		std::uint8_t currButtonFlags;  // 70 - one bit a button
		std::uint8_t prevButtonFlags;  // 71
		std::int16_t wheelDelta;       // 72
		std::int32_t accumMouseMoveX;  // 74
		std::int32_t accumMouseMoveY;  // 78
		std::int32_t currCursorPosX;   // 7C
		std::int32_t currCursorPosY;   // 80
	};
	static_assert(sizeof(BSMouseDevice) == 0x88);

	/**
	 * A BSMouseDevice of the engine's. It adds no fields to BSMouseDevice.
	 */
	class __declspec(novtable) BSPCMouseDevice :
		public BSMouseDevice  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPCMouseDevice };
		static constexpr auto VTABLE{ VTABLE::BSPCMouseDevice };
	};
	static_assert(sizeof(BSPCMouseDevice) == 0x88);

	/**
	 * A BSGamepadDevice of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPCGamepadDeviceHandler :
		public BSGamepadDevice  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPCGamepadDeviceHandler };
		static constexpr auto VTABLE{ VTABLE::BSPCGamepadDeviceHandler };

		// add
		virtual void FindConnectedGamepadID();  // 0E - PDB: BSPCGamepadDeviceHandler::FindConnectedGamepadID(void)

		// members
		BSPCGamepadDevice* device;  // B0 - the connected pad's device: FindConnectedGamepadID makes it, Poll forwards to it
	};
	static_assert(sizeof(BSPCGamepadDeviceHandler) == 0xB8);

	/**
	 * A BSPCGamepadDeviceDelegate of the engine's. Its fields are not mapped. Only 1.10.163 has it.
	 */
	class __declspec(novtable) BSPCOrbisGamepadDevice :
		public BSPCGamepadDeviceDelegate  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPCOrbisGamepadDevice };
		static constexpr auto VTABLE{ VTABLE::BSPCOrbisGamepadDevice };

		// override (BSPCGamepadDeviceDelegate)
		void Initialize() override;                                                                                // 00
		void Poll(float a_pollDelta) override;                                                                     // 01
		void Shutdown() override;                                                                                  // 02
		void ClearInputState() override;                                                                           // 05
		void SetVibration(float a_left, float a_right) override;                                                   // 06
		void Unk_09() override;                                                                                    // 09
		void Unk_0A() override;                                                                                    // 0A
		void NormalizeThumbstickValue(std::int32_t a_x, std::int32_t a_y, float& a_outX, float& a_outY) override;  // 0C

		// members
		std::uint8_t unk108[0xD0];  // 108
	};
	static_assert(sizeof(BSPCOrbisGamepadDevice) == 0x1D8);
}
