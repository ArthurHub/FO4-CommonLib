#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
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
		virtual void Exec();   // 04 - PDB: hknpInternalCommandProcessor::exec(hkCommand&)
		virtual void Print();  // 05 - PDB: hkDebugCommandProcessor::print(hkCommand&,hkOstream&)
	};
	static_assert(sizeof(hkSecondaryCommandDispatcher) == 0x10);

	/**
	 * A hkSecondaryCommandDispatcher of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpEventDispatcher :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpEventDispatcher };
		static constexpr auto VTABLE{ VTABLE::hknpEventDispatcher };

		// add
		virtual void FlushRemainingEvents();  // 06 - PDB: hknpEventMergeAndDispatcher::flushRemainingEvents(void)

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(hknpEventDispatcher) == 0x58);

	/**
	 * A hknpEventDispatcher of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpEventMergeAndDispatcher :
		public hknpEventDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpEventMergeAndDispatcher };
		static constexpr auto VTABLE{ VTABLE::hknpEventMergeAndDispatcher };

		// members
		std::uint8_t unk58[0x10];  // 58
	};
	static_assert(sizeof(hknpEventMergeAndDispatcher) == 0x68);

	/**
	 * A hkSecondaryCommandDispatcher of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkBlockStreamCommandWriter :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBlockStreamCommandWriter };
		static constexpr auto VTABLE{ VTABLE::hkBlockStreamCommandWriter };

		// members
		std::uint8_t unk10[0x28];  // 10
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
	 * A hkSecondaryCommandDispatcher of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpApiCommandProcessor :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpApiCommandProcessor };
		static constexpr auto VTABLE{ VTABLE::hknpApiCommandProcessor };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hknpApiCommandProcessor) == 0x18);

	/**
	 * A hkSecondaryCommandDispatcher of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpInternalCommandProcessor :
		public hkSecondaryCommandDispatcher  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpInternalCommandProcessor };
		static constexpr auto VTABLE{ VTABLE::hknpInternalCommandProcessor };

		// members
		std::uint8_t unk10[0x18];  // 10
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
