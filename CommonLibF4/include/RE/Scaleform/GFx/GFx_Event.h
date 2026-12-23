#pragma once

namespace RE::Scaleform::GFx
{
	/**
	 * An input event a movie handles (BSUIScaleformData carries one to a menu). The engine's events come from
	 * BSGFxEventBuffer's pool of 0x20 slots, 0x18 bytes each (GetKeyEvent, OG 462335 / NG 2287621), not the heap.
	 */
	class Event
	{
	public:
		/**
		 * The event's kind. The engine's key events pass 5 (down) and 6 (up) to GetKeyEvent with Scaleform key codes
		 * (0x26 Up, 0x0D Return); the other kinds are not mapped.
		 */
		enum class EventType : std::uint32_t
		{
			kNone = 0,
			kKeyDown = 5,
			kKeyUp = 6
		};

		// members
		REX::EnumSet<EventType, std::uint32_t> type;   // 00
		std::uint32_t                          unk04;  // 04
	};
	static_assert(sizeof(Event) == 0x8);

	/**
	 * A key press or release. Laid out as BSGFxEventBuffer::GetKeyEvent (OG 462335 / NG 2287621, alike on all four
	 * runtimes) fills a slot: type, key code, ASCII code, wide character, then the maker's last byte argument.
	 */
	class KeyEvent :
		public Event  // 00
	{
	public:
		// members
		std::uint32_t keyCode;    // 08
		std::uint8_t  asciiCode;  // 0C
		std::uint32_t wcharCode;  // 10
		std::uint8_t  unk14;      // 14
	};
	static_assert(sizeof(KeyEvent) == 0x18);
}
