#pragma once

namespace RE
{
	enum class POWER_ARMOR_HUD_VISIBILITY_RULE
	{
		kIgnoresPAHUDVisibility = 0,
		kOnlyWithPAHUDVisible = 1,
		kOnlyWithPAHUDNotVisible = 2
	};

	class HUDModeType;

	// What a HUD widget's HUDModes are made from.
	struct HUDModeInitParams
	{
	public:
		// members
		const HUDModeType*              validHUDModes;                // 00
		std::uint32_t                   numHUDModes;                  // 08
		POWER_ARMOR_HUD_VISIBILITY_RULE powerArmorHUDVisibilityRule;  // 0C
	};
	static_assert(sizeof(HUDModeInitParams) == 0x10);

	class HUDModes
	{
	public:
		// members
		BSTArray<HUDModeType>                                        validHUDModes;                // 00
		REX::EnumSet<POWER_ARMOR_HUD_VISIBILITY_RULE, std::uint32_t> powerArmorHUDVisibilityRule;  // 18
		bool                                                         canBeVisible;                 // 1C
	};
	static_assert(sizeof(HUDModes) == 0x20);
}
