#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hclAction :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclAction };
		static constexpr auto VTABLE{ VTABLE::hclAction };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
	};
	static_assert(sizeof(hclAction) == 0x10);

	/**
	 * A hclAction of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclSimpleWindAction :
		public hclAction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclSimpleWindAction };
		static constexpr auto VTABLE{ VTABLE::hclSimpleWindAction };

		// add
		virtual void Unk_07();  // 07

		// members
		std::uint8_t unk10[0x40];  // 10
	};
	static_assert(sizeof(hclSimpleWindAction) == 0x50);

	/**
	 * A hclSimpleWindAction of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBSClothParameterizedWindAction :
		public hclSimpleWindAction  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBSClothParameterizedWindAction };
		static constexpr auto VTABLE{ VTABLE::hclBSClothParameterizedWindAction };

		// members
		std::uint8_t unk50[0x10];  // 50
	};
	static_assert(sizeof(hclBSClothParameterizedWindAction) == 0x60);
}
