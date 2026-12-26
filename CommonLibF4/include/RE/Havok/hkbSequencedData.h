#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbSequencedData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSequencedData };
		static constexpr auto VTABLE{ VTABLE::hkbSequencedData };

		// add
		virtual void Update();  // 04 - PDB: hkbEventSequencedData::update(hkbSequence*,hkbContext&,float,hkbEventQueue&,hkbSymbolIdMap*,hkbSymbolIdMap*,int&)
	};
	static_assert(sizeof(hkbSequencedData) == 0x10);

	/**
	 * A hkbSequencedData of the engine's.
	 */
	class __declspec(novtable) hkbBoolVariableSequencedData :
		public hkbSequencedData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBoolVariableSequencedData };
		static constexpr auto VTABLE{ VTABLE::hkbBoolVariableSequencedData };

		struct Sample
		{
		public:
			// members
			float  time;   // 00
			hkBool value;  // 04
		};
		static_assert(sizeof(Sample) == 0x8);

		// members
		hkArray<Sample> samples;        // 10
		std::int32_t    variableIndex;  // 20 - default -1
	};
	static_assert(sizeof(hkbBoolVariableSequencedData) == 0x28);

	/**
	 * A hkbSequencedData of the engine's.
	 */
	class __declspec(novtable) hkbEventSequencedData :
		public hkbSequencedData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventSequencedData };
		static constexpr auto VTABLE{ VTABLE::hkbEventSequencedData };

		struct SequencedEvent
		{
		public:
			// members
			hkbEvent event;  // 00
			float    time;   // 18
		};
		static_assert(sizeof(SequencedEvent) == 0x20);

		// members
		hkArray<SequencedEvent> events;  // 10
	};
	static_assert(sizeof(hkbEventSequencedData) == 0x20);

	/**
	 * A hkbSequencedData of the engine's.
	 */
	class __declspec(novtable) hkbIntVariableSequencedData :
		public hkbSequencedData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbIntVariableSequencedData };
		static constexpr auto VTABLE{ VTABLE::hkbIntVariableSequencedData };

		struct Sample
		{
		public:
			// members
			float        time;   // 00
			std::int32_t value;  // 04
		};
		static_assert(sizeof(Sample) == 0x8);

		// members
		hkArray<Sample> samples;        // 10
		std::int32_t    variableIndex;  // 20 - default -1
	};
	static_assert(sizeof(hkbIntVariableSequencedData) == 0x28);

	/**
	 * A hkbSequencedData of the engine's.
	 */
	class __declspec(novtable) hkbRealVariableSequencedData :
		public hkbSequencedData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRealVariableSequencedData };
		static constexpr auto VTABLE{ VTABLE::hkbRealVariableSequencedData };

		struct Sample
		{
		public:
			// members
			float time;   // 00
			float value;  // 04
		};
		static_assert(sizeof(Sample) == 0x8);

		// members
		hkArray<Sample> samples;        // 10
		std::int32_t    variableIndex;  // 20 - default -1
	};
	static_assert(sizeof(hkbRealVariableSequencedData) == 0x28);
}
