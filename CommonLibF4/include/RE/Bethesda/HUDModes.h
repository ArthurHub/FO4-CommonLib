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

		/**
		 * Sets canBeVisible from the HUD's current modes: one of validHUDModes must be among them (no modes count as
		 * "All"), and powerArmorHUDVisibilityRule must hold for the power armor HUD.
		 */
		void OnHUDModesChanged(const BSTArray<HUDModeType>& a_currentModes)
		{
			using func_t = decltype(&HUDModes::OnHUDModesChanged);
			static REL::Relocation<func_t> func{ REL::RelocationID(1202424, 2220834) };  // VR: tested
			return func(this, a_currentModes);
		}
	};
	static_assert(sizeof(HUDModes) == 0x20);

	namespace nsUIDebug
	{
		/**
		 * The logger of a HUD model that logs nothing.
		 */
		struct UIDebugLogger_NoOp
		{};
		static_assert(std::is_empty_v<UIDebugLogger_NoOp>);
	}
}
