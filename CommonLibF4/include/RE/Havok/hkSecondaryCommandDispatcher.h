#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBlockStream.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hknpEvents.h"

namespace RE
{
	class hknpSimulationThreadContext;
	class hknpSolverData;
	class hknpWorld;
	class hkOstream;
	struct hkCommand;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkSecondaryCommandDispatcher :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSecondaryCommandDispatcher };
		static constexpr auto VTABLE{ VTABLE::hkSecondaryCommandDispatcher };

		// add
		virtual void Exec(const hkCommand& a_command);                              // 04
		virtual void Print(const hkCommand& a_command, hkOstream& a_stream) const;  // 05
	};
	static_assert(sizeof(hkSecondaryCommandDispatcher) == 0x10);

	/**
	 * Hands a world's events to the functions that hknpWorld::GetEventSignal and GetEventSignalForBody subscribed:
	 * hknpWorld::eventDispatcher.
	 */
	class __declspec(novtable) hknpEventDispatcher :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		struct SignalEntry
		{
		public:
			// members
			std::uint16_t   next;       // 00 - the next entry of the same body, 0xFFFF for the last
			std::uint16_t   eventType;  // 02 - a hknpEventType::Enum
			std::uint32_t   pad04;      // 04
			hknpEventSignal signal;     // 08
		};
		static_assert(sizeof(SignalEntry) == 0x10);

		static constexpr auto RTTI{ RTTI::hknpEventDispatcher };
		static constexpr auto VTABLE{ VTABLE::hknpEventDispatcher };

		// add
		virtual void FlushRemainingEvents();  // 06 - PDB: hknpEventMergeAndDispatcher::flushRemainingEvents(void)

		// members
		hknpWorld*                   world;           // 10
		hknpSolverData*              solverData;      // 18 - for the handlers, while the events before the solve are handed out
		hkBlockStreamBase::Writer*   writer;          // 20
		hknpSimulationThreadContext* threadContext;   // 28
		std::uint16_t                firstFreeEntry;  // 30
		hkArray<SignalEntry>         entries;         // 38
		hkArray<std::uint16_t>       firstEntries;    // 48 - by body index, 0xFFFF for none; the first is the world's
	};
	static_assert(sizeof(hknpEventDispatcher) == 0x58);

	/**
	 * The dispatcher of a world with mergeEventsBeforeDispatch: it adds up the contact impulse events of a pair.
	 */
	class __declspec(novtable) hknpEventMergeAndDispatcher :
		public hknpEventDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpEventMergeAndDispatcher };
		static constexpr auto VTABLE{ VTABLE::hknpEventMergeAndDispatcher };

		// members
		hkArray<std::byte> mergedEvents;  // 58 - 0x20 bytes each, until FlushRemainingEvents
	};
	static_assert(sizeof(hknpEventMergeAndDispatcher) == 0x68);

	/**
	 * A hkSecondaryCommandDispatcher of the engine's.
	 */
	class __declspec(novtable) hkBlockStreamCommandWriter :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBlockStreamCommandWriter };
		static constexpr auto VTABLE{ VTABLE::hkBlockStreamCommandWriter };

		// members
		hkBlockStreamBase::Writer writer;  // 10
	};
	static_assert(sizeof(hkBlockStreamCommandWriter) == 0x38);

	/**
	 * A hkSecondaryCommandDispatcher of the engine's. It adds no fields to hkSecondaryCommandDispatcher.
	 */
	class __declspec(novtable) hkDebugCommandProcessor :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDebugCommandProcessor };
		static constexpr auto VTABLE{ VTABLE::hkDebugCommandProcessor };
	};
	static_assert(sizeof(hkDebugCommandProcessor) == 0x10);

	/**
	 * A hkSecondaryCommandDispatcher of the engine's.
	 */
	class __declspec(novtable) hknpApiCommandProcessor :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpApiCommandProcessor };
		static constexpr auto VTABLE{ VTABLE::hknpApiCommandProcessor };

		// members
		hknpWorld* world;  // 10
	};
	static_assert(sizeof(hknpApiCommandProcessor) == 0x18);

	/**
	 * A hkSecondaryCommandDispatcher of the engine's.
	 */
	class __declspec(novtable) hknpInternalCommandProcessor :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpInternalCommandProcessor };
		static constexpr auto VTABLE{ VTABLE::hknpInternalCommandProcessor };

		// members
		hknpWorld*                   world;          // 10
		hknpSolverData*              solverData;     // 18 - only while a step hands out its commands
		hknpSimulationThreadContext* threadContext;  // 20 - the same
	};
	static_assert(sizeof(hknpInternalCommandProcessor) == 0x28);

	/**
	 * A hkSecondaryCommandDispatcher of the engine's. It adds no fields to hkSecondaryCommandDispatcher.
	 */
	class __declspec(novtable) ErrorCommandDispatcher :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ErrorCommandDispatcher };
		static constexpr auto VTABLE{ VTABLE::ErrorCommandDispatcher };
	};
	static_assert(sizeof(ErrorCommandDispatcher) == 0x10);
}
