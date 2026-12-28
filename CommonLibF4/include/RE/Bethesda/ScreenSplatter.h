#pragma once

namespace RE
{
	enum class ScreenSplatterType : std::uint32_t
	{
		kBlood = 0x0,
		kBlood2 = 0x1,
		kBlood3 = 0x2
	};
}

// The blood on the screen.
namespace RE::ScreenSplatter
{
	enum class SCREENSPLATTER_TEXTURES : std::uint32_t
	{
		kColor = 0x0,
		kAlpha = 0x1,
		kFlare = 0x2
	};

	inline void Clear()
	{
		using func_t = decltype(&Clear);
		static REL::Relocation<func_t> func{ REL::VariantID(1478405, 2194783, 0x1F2950) };  // VR: checked
		return func();
	}

	// Fades the splatters, as the game does every frame.
	inline void Update()
	{
		using func_t = decltype(&Update);
		static REL::Relocation<func_t> func{ REL::VariantID(907893, 2194781, 0x1F25C0) };  // VR: checked
		return func();
	}

	/**
	 * Whether there are splatters at all: bScreenSplatterEnabled as it was when the game started. Update, Activate and
	 * Clear do nothing without it.
	 */
	[[nodiscard]] inline bool& GetEnabled()
	{
		static REL::Relocation<bool*> data{ REL::VariantID(1551380, 2689668, 0x5940E40, 4796957) };  // VR: checked
		return *data;
	}

	/**
	 * Makes the splatters' camera and scene, when bScreenSplatterEnabled is on. The game calls it once, at the
	 * start.
	 */
	inline void Init()
	{
		using func_t = decltype(&Init);
		static REL::Relocation<func_t> func{ REL::VariantID(1212328, 2194784, 0x1F2980) };  // VR: checked
		return func();
	}
}
