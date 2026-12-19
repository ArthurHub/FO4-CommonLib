#pragma once

namespace RE
{
	enum class INPUT_DEVICE : std::int32_t
	{
		kNone = static_cast<std::underlying_type_t<INPUT_DEVICE>>(-1),

		kKeyboard = 0,
		kMouse,
		kGamepad,
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		// FO4VR has the wands as devices of their own, by the headset's OpenVR tracking system
		kVive,       // lighthouse
		kOculus,     // oculus
		kWindowsMR,  // holographic
#endif

		kSupported,  // 3, VR 6

		kKinect = kSupported,
		kVirtualKeyboard,  // 4, VR 7

		kTotal  // 5, VR 8
	};
}
