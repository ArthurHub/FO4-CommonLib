#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class NiCamera;

	class ActorValueInfo;

	// The HUD's colors, as GameUIModel::SetGameColors hands them to the shaders.
	struct GameColorData
	{
	public:
		// members
		NiColor gameplayHUDColor;            // 00
		NiColor playerSetColor;              // 0C
		NiColor powerArmorHUDColor;          // 18
		NiColor hudWarningColor;             // 24
		NiColor hudAltWarningColor;          // 30
		NiColor playerSetBackgroundColor;    // 3C
		NiColor powerArmorBackgroundColor;   // 48
		NiColor gameplayHUDBackgroundColor;  // 54
	};
	static_assert(sizeof(GameColorData) == 0x60);

	namespace HUDMenuUtils
	{
		// The HUD's color now: the power armor's while the player is in it, else the one set in the game's settings.
		[[nodiscard]] inline NiColor GetGameplayHUDColor()
		{
			using func_t = decltype(&HUDMenuUtils::GetGameplayHUDColor);
			static REL::Relocation<func_t> func{ REL::RelocationID(34363, 2248840) };  // VR: tested
			return func();
		}

		// GetGameplayHUDColor() darkened for the shaded backgrounds.
		[[nodiscard]] inline NiColor GetGameplayHUDBackgroundColor()
		{
			using func_t = decltype(&HUDMenuUtils::GetGameplayHUDBackgroundColor);
			static REL::Relocation<func_t> func{ REL::RelocationID(698605, 2248845) };  // VR: tested
			return func();
		}

		/**
		 * A place of the world on the screen, x and y from 0 to 1 and z the depth, through the camera of the last frame.
		 * a_screen is left as it is while there is no camera.
		 */
		inline void WorldPtToScreenPt3(const NiPoint3& a_world, NiPoint3& a_screen)
		{
			using func_t = void (*)(const NiPoint3&, NiPoint3&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1132313, 2222464) };  // VR: tested
			return func(a_world, a_screen);
		}

		[[nodiscard]] inline NiPoint3 WorldPtToScreenPt3(const NiPoint3& a_world)
		{
			NiPoint3 screen;
			WorldPtToScreenPt3(a_world, screen);
			return screen;
		}

		/**
		 * How much of the maximum the player has left of an actor value, 0 to 100, the maximum taken with what lowers it (radiation).
		 */
		[[nodiscard]] inline float CalculatePercentRelativeToAdjustedMaximumValue(const ActorValueInfo& a_info)
		{
			using func_t = decltype(&CalculatePercentRelativeToAdjustedMaximumValue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1550356, 2220013) };  // VR: tested
			return func(a_info);
		}

		/**
		 * Keeps the matrix, the view and the place of a camera for WorldPtToScreenPt3. Main::Swap does it once a
		 * frame. 1.10.163 has it inlined.
		 */
		inline void CacheWorldToScreenMatrix(const NiCamera* a_camera)
		{
			using func_t = decltype(&CacheWorldToScreenMatrix);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 2222463, 0) };  // VR: broken (VR has none)
			return func(a_camera);
		}
	}

	// What kind of message a HUDNotificationEvent::messageType is.
	namespace nsHUDNotifications
	{
		[[nodiscard]] inline bool IsQuestNotification(const BSFixedString& a_type)
		{
			using func_t = decltype(&nsHUDNotifications::IsQuestNotification);
			static REL::Relocation<func_t> func{ REL::RelocationID(1291377, 2222465) };  // VR: tested
			return func(a_type);
		}

		[[nodiscard]] inline bool IsObjectiveNotification(const BSFixedString& a_type)
		{
			using func_t = decltype(&nsHUDNotifications::IsObjectiveNotification);
			static REL::Relocation<func_t> func{ REL::RelocationID(1025216, 2222466) };  // VR: tested
			return func(a_type);
		}

		[[nodiscard]] inline bool IsLocationDiscoveredNotification(const BSFixedString& a_type)
		{
			using func_t = decltype(&nsHUDNotifications::IsLocationDiscoveredNotification);
			static REL::Relocation<func_t> func{ REL::RelocationID(759615, 2222467) };  // VR: tested
			return func(a_type);
		}
	}
}
