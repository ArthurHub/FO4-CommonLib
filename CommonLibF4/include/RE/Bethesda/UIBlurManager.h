#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class TESImageSpaceModifier;

	struct BlurEvent;

	namespace DefaultObjectsReadyEvent
	{
		struct Event;
	}

	/**
	 * Blurs the world behind menus. A BlurEvent whose first dword is 0 asks for the blur and 1 lets it go; the
	 * modifier is triggered at the first request and stopped when the last is let go.
	 */
	class __declspec(novtable) UIBlurManager :
		public BSTEventSink<DefaultObjectsReadyEvent::Event>,  // 00
		public BSTEventSink<BlurEvent>,                        // 08
		public BSTSingletonSDM<UIBlurManager>                  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::UIBlurManager };
		static constexpr auto VTABLE{ VTABLE::UIBlurManager };

		[[nodiscard]] static UIBlurManager* GetSingleton()
		{
			static REL::Relocation<UIBlurManager**> singleton{ REL::RelocationID(9797, 2697812) };  // VR: tested
			return *singleton;
		}

		// members
		TESImageSpaceModifier* blurModifier;  // 18 - a default object's, set when the default objects are ready
		std::uint32_t          blurCount;     // 20 - the requests not let go yet
	};
	static_assert(sizeof(UIBlurManager) == 0x28);

	/**
	 * A menu that blurs the game behind it (UI_MENU_FLAGS's 0x400000) opened or closed: UI::ProcessMessages sends it.
	 */
	struct BlurEvent
	{
	public:
		// members
		std::uint32_t type;  // 0 - 0 it opened, 1 it closed
	};
	static_assert(sizeof(BlurEvent) == 0x4);
}
