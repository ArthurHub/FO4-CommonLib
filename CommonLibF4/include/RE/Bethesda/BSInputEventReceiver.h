#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/Events.h"

namespace RE
{
	class InputEvent;

	class __declspec(novtable) BSInputEventReceiver
	{
	public:
		static constexpr auto RTTI{ RTTI::BSInputEventReceiver };
		static constexpr auto VTABLE{ VTABLE::BSInputEventReceiver };

		// add
		virtual void PerformInputProcessing(const InputEvent* a_queueHead) = 0;  // 00

		// members
		std::uint32_t currInputTimeCount;  // 08
	};
	static_assert(sizeof(BSInputEventReceiver) == 0x10);

	/**
	 * Shows the help messages, by their priority.
	 */
	class __declspec(novtable) HelpMessageManager :
		public BSInputEventReceiver,                 // 00
		public BSTEventSink<ControlsRemappedEvent>,  // 10
		public BSTSingletonSDM<HelpMessageManager>   // 18
	{
	public:
		static constexpr auto RTTI{ RTTI::HelpMessageManager };
		static constexpr auto VTABLE{ VTABLE::HelpMessageManager };

		// override (BSInputEventReceiver)
		void PerformInputProcessing(const InputEvent* a_queueHead) override;  // 00

		// members
		BSTArray<void*> messages;             // 20 - the messages shown now
		std::uint32_t   currentMessage;       // 38 - its index
		std::int32_t    currentGroup;         // 3C
		BSSpinLock      lock;                 // 40 - for the messages
		bool            refreshDescriptions;  // 48
	};
	static_assert(sizeof(HelpMessageManager) == 0x50);
}
