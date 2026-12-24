#pragma once

#include "RE/Havok/hkReferencedObject.h"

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
	 * A hkbSequencedData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbBoolVariableSequencedData :
		public hkbSequencedData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbBoolVariableSequencedData };
		static constexpr auto VTABLE{ VTABLE::hkbBoolVariableSequencedData };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkbBoolVariableSequencedData) == 0x28);

	/**
	 * A hkbSequencedData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbEventSequencedData :
		public hkbSequencedData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbEventSequencedData };
		static constexpr auto VTABLE{ VTABLE::hkbEventSequencedData };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbEventSequencedData) == 0x20);

	/**
	 * A hkbSequencedData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbIntVariableSequencedData :
		public hkbSequencedData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbIntVariableSequencedData };
		static constexpr auto VTABLE{ VTABLE::hkbIntVariableSequencedData };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkbIntVariableSequencedData) == 0x28);

	/**
	 * A hkbSequencedData of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbRealVariableSequencedData :
		public hkbSequencedData  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRealVariableSequencedData };
		static constexpr auto VTABLE{ VTABLE::hkbRealVariableSequencedData };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(hkbRealVariableSequencedData) == 0x28);
}
