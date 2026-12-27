#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/Events.h"

namespace RE
{
	class BGSMessage;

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

		/**
		 * The manager, or null before the UI is made.
		 */
		[[nodiscard]] static HelpMessageManager* GetSingleton()
		{
			static REL::Relocation<HelpMessageManager**> singleton{ REL::VariantID(1435712, 2691984, 0x5A3B798, 4799277) };  // VR: checked
			return *singleton;
		}

		// override (BSInputEventReceiver)
		void PerformInputProcessing(const InputEvent* a_queueHead) override;  // 00

		/**
		 * Queues a tutorial message until its event has come: shown for a_duration seconds, again after a_interval, at
		 * most a_maxTimes. Nothing when the event has a message already.
		 */
		void AddHelpMessage(const BGSMessage* a_message, const BSFixedString& a_event, float a_duration, float a_interval, std::int32_t a_maxTimes, const BSFixedString& a_context, std::int32_t a_priority)
		{
			using func_t = decltype(&HelpMessageManager::AddHelpMessage);
			static REL::Relocation<func_t> func{ REL::RelocationID(485511, 2248805) };  // VR: checked
			return func(this, a_message, a_event, a_duration, a_interval, a_maxTimes, a_context, a_priority);
		}

		// members
		BSTArray<void*> messages;             // 20 - the messages shown now
		std::uint32_t   currentMessage;       // 38 - its index
		std::int32_t    currentGroup;         // 3C
		BSSpinLock      lock;                 // 40 - for the messages
		bool            refreshDescriptions;  // 48
	};
	static_assert(sizeof(HelpMessageManager) == 0x50);
}
