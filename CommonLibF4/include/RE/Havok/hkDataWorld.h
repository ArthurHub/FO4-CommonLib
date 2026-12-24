#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkDataWorld :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataWorld };
		static constexpr auto VTABLE{ VTABLE::hkDataWorld };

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
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10
		virtual void Unk_11();  // 11
		virtual void Unk_12();  // 12
		virtual void Unk_13();  // 13
		virtual void Unk_14();  // 14
		virtual void Unk_15();  // 15
		virtual void Unk_16();  // 16
		virtual void Unk_17();  // 17
		virtual void Unk_18();  // 18
	};
	static_assert(sizeof(hkDataWorld) == 0x10);

	/**
	 * A hkDataWorld of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataWorldDict :
		public hkDataWorld  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataWorldDict };
		static constexpr auto VTABLE{ VTABLE::hkDataWorldDict };

		// members
		std::uint8_t unk10[0x110];  // 10
	};
	static_assert(sizeof(hkDataWorldDict) == 0x120);

	/**
	 * A hkDataWorld of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkDataWorldNative :
		public hkDataWorld  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDataWorldNative };
		static constexpr auto VTABLE{ VTABLE::hkDataWorldNative };

		// add
		virtual void Unk_19();  // 19

		// members
		std::uint8_t unk10[0x158];  // 10
	};
	static_assert(sizeof(hkDataWorldNative) == 0x168);
}
