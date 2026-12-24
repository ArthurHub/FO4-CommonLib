#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbCondition :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCondition };
		static constexpr auto VTABLE{ VTABLE::hkbCondition };

		// add
		virtual bool IsTrue(hkbContext& a_context);  // 04
		virtual void Unk_05();                       // 05
	};
	static_assert(sizeof(hkbCondition) == 0x10);

	/**
	 * A hkbCondition of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbExpressionCondition :
		public hkbCondition  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbExpressionCondition };
		static constexpr auto VTABLE{ VTABLE::hkbExpressionCondition };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbExpressionCondition) == 0x20);

	/**
	 * A hkbCondition of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbScriptCondition :
		public hkbCondition  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbScriptCondition };
		static constexpr auto VTABLE{ VTABLE::hkbScriptCondition };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbScriptCondition) == 0x18);

	/**
	 * A hkbCondition of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbStringCondition :
		public hkbCondition  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStringCondition };
		static constexpr auto VTABLE{ VTABLE::hkbStringCondition };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbStringCondition) == 0x18);
}
