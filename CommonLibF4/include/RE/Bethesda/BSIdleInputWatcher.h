#pragma once

#include "RE/Bethesda/BSInputEventReceiver.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	class MenuOpenCloseEvent;

	struct IdleInputEvent
	{
	public:
		// members
		bool starting;  // 00 - false when an input ends the idle time
	};
	static_assert(sizeof(IdleInputEvent) == 0x1);

	// Knows since when no input came, and sends IdleInputEvent when the player gets idle and when no longer.
	class __declspec(novtable) BSIdleInputWatcher :
		public BSInputEventReceiver,                 // 00
		public BSTEventSink<MenuOpenCloseEvent>,     // 10
		public BSTSingletonSDM<BSIdleInputWatcher>,  // 18
		public BSTEventSource<IdleInputEvent>        // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BSIdleInputWatcher };
		static constexpr auto VTABLE{ VTABLE::BSIdleInputWatcher };

		[[nodiscard]] static BSIdleInputWatcher* GetSingleton()
		{
			static REL::Relocation<BSIdleInputWatcher**> singleton{ REL::RelocationID(487306, 2693716, 487306, 4801008) };  // VR: checked
			return *singleton;
		}

		// members
		std::uint64_t lastInputTime;  // 78 - in ms; all bits set before the first
		std::uint8_t  disableCount;   // 80 - the open menus that stop it: loading, console, main
		bool          isInputIdle;    // 81
	};
	static_assert(sizeof(BSIdleInputWatcher) == 0x88);
}
