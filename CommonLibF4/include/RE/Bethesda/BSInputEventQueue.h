#pragma once

#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/InputDevice.h"
#include "RE/Bethesda/InputEvent.h"

namespace RE
{
	class BSInputEventReceiver;

	/**
	 * The game's input event queue. Input devices add their events to it as they poll, and each BSInputEventReceiver is
	 * handed the events newer than its own time code (currInputTimeCount), so an event added from the main thread
	 * reaches every receiver on its next pass. Events are pooled per type, and a full pool reuses its oldest event.
	 * The layout differs between 1.10.x, 1.11.x and VR, so the queue is used only through its functions; those that give a
	 * member know its place on the running game.
	 */
	class BSInputEventQueue
	{
	public:
		[[nodiscard]] static BSInputEventQueue* GetSingleton()
		{
			static REL::Relocation<BSInputEventQueue**> singleton{ REL::RelocationID(664562, 2694386, 664562, 4801677) };  // VR: checked
			return *singleton;
		}

		/**
		 * Queues a button event of a_device, a_idCode as that device reports it. a_value is 1 while held and 0 on the
		 * release; a_heldDownSecs is 0 on the first press, then how long the button has been held.
		 */
		void AddButtonEvent(INPUT_DEVICE a_device, std::int32_t a_deviceID, std::int32_t a_idCode, float a_value, float a_heldDownSecs)
		{
			using func_t = decltype(&BSInputEventQueue::AddButtonEvent);
			static REL::Relocation<func_t> func{ REL::RelocationID(535126, 2268423) };  // VR: tested
			return func(this, a_device, a_deviceID, a_idCode, a_value, a_heldDownSecs);
		}

		/**
		 * Queues a typed character from the keyboard.
		 */
		void AddCharEvent(std::uint32_t a_charCode)
		{
			using func_t = decltype(&BSInputEventQueue::AddCharEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(175935, 2268424, 0x1BBA390) };  // VR: checked
			return func(this, a_charCode);
		}

		/**
		 * Queues a relative mouse movement, a_x and a_y in the mouse's own units.
		 */
		void AddMouseMoveEvent(std::int32_t a_deviceID, std::int32_t a_x, std::int32_t a_y)
		{
			using func_t = decltype(&BSInputEventQueue::AddMouseMoveEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(787450, 2268425, 0x1BBA3E0) };  // VR: checked
			return func(this, a_deviceID, a_x, a_y);
		}

		/**
		 * Queues an absolute cursor position from the mouse. VR's function takes the event's device as a fifth argument;
		 * flat's sets the mouse itself and never reads one, so the mouse is passed on every runtime.
		 */
		void AddCursorMoveEvent(std::int32_t a_deviceID, std::int32_t a_x, std::int32_t a_y)
		{
			using func_t = void (*)(BSInputEventQueue*, std::int32_t, std::int32_t, std::int32_t, INPUT_DEVICE);
			static REL::Relocation<func_t> func{ REL::VariantID(1132643, 2268426, 0x1BBA460) };  // VR: checked
			return func(this, a_deviceID, a_x, a_y, INPUT_DEVICE::kMouse);
		}

		/**
		 * Queues a gamepad thumbstick state: a_idCode is ThumbstickEvent::kLeft or kRight, a_x and a_y its deflection,
		 * and the stick's previous and current direction.
		 */
		void AddThumbstickEvent(std::int32_t a_deviceID, std::int32_t a_idCode, float a_x, float a_y, DIRECTION_VAL a_prevDir, DIRECTION_VAL a_currDir)
		{
			using func_t = decltype(&BSInputEventQueue::AddThumbstickEvent);
			static REL::Relocation<func_t> func{ REL::VariantID(1478538, 2268427, 0x1BBA4F0) };  // VR: checked
			return func(this, a_deviceID, a_idCode, a_x, a_y, a_prevDir, a_currDir);
		}

		/**
		 * Links an event at the queue's end by its next pointer. The caller keeps owning it.
		 */
		void PushOntoInputQueue(InputEvent* a_event)
		{
			using func_t = decltype(&BSInputEventQueue::PushOntoInputQueue);
			static REL::Relocation<func_t> func{ REL::RelocationID(1011775, 2268431) };  // VR: tested
			return func(this, a_event);
		}

		/**
		 * Hands a_receiver the queue's events, as the game does once a frame for each of its own receivers.
		 */
		void StartInputProcessing(BSInputEventReceiver& a_receiver)
		{
			using func_t = decltype(&BSInputEventQueue::StartInputProcessing);
			static REL::Relocation<func_t> func{ REL::RelocationID(282649, 2268421) };  // VR: tested
			return func(this, a_receiver);
		}

		/**
		 * The lock on the list of events. Hold it for writing to change the list, for reading to walk it.
		 */
		[[nodiscard]] BSReadWriteLock& GetLock() noexcept { return REL::RelocateMember<BSReadWriteLock>(this, TailOffset()); }

		/**
		 * The oldest event in the queue, linked to the next ones by InputEvent::next; null when the queue is empty.
		 */
		[[nodiscard]] InputEvent*& GetQueueHead() noexcept { return REL::RelocateMember<InputEvent*>(this, TailOffset() + 0x08); }

		/**
		 * The newest event in the queue; null when the queue is empty.
		 */
		[[nodiscard]] InputEvent*& GetQueueTail() noexcept { return REL::RelocateMember<InputEvent*>(this, TailOffset() + 0x10); }

		/**
		 * The time code the next event gets. It goes up by one with each event.
		 */
		[[nodiscard]] std::uint32_t GetNextTimeCode() const noexcept { return REL::RelocateMember<const std::uint32_t>(this, TailOffset() + 0x18); }

	private:
		/**
		 * Where the lock is, behind the pools of events: ED8 on 1.10.x, 1478 on 1.11.x, 1178 on VR.
		 */
		[[nodiscard]] static std::ptrdiff_t TailOffset() noexcept
		{
			return REL::Module::IsVR() ? 0x1178 : REL::Module::IsAE() ? 0x1478 :
			                                                            0xED8;
		}
	};
}
