#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkpParametricCurve :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpParametricCurve };
		static constexpr auto VTABLE{ VTABLE::hkpParametricCurve };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D
		virtual void Unk_0E();  // 0E
	};
	static_assert(sizeof(hkpParametricCurve) == 0x10);

	/**
	 * A hkpParametricCurve of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkpLinearParametricCurve :
		public hkpParametricCurve  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkpLinearParametricCurve };
		static constexpr auto VTABLE{ VTABLE::hkpLinearParametricCurve };

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hkpLinearParametricCurve) == 0x50);
}
