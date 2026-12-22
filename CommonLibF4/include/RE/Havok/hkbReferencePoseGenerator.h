#pragma once

#include "RE/Havok/hkbNode.h"

namespace RE
{
	/**
	 * A hkbGenerator of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbReferencePoseGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbReferencePoseGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbReferencePoseGenerator };

		// members
		std::uint8_t unk88[0x8];  // 88
	};
	static_assert(sizeof(hkbReferencePoseGenerator) == 0x90);

	/**
	 * A hkbReferencePoseGenerator of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorHiddenTypes :
		public hkbReferencePoseGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorHiddenTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorHiddenTypes };

		// members
		std::uint8_t unk90[0x8];  // 90
	};
	static_assert(sizeof(hkbCustomTestGeneratorHiddenTypes) == 0x98);

	/**
	 * A hkbCustomTestGeneratorHiddenTypes of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorSimpleTypes :
		public hkbCustomTestGeneratorHiddenTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorSimpleTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorSimpleTypes };

		// members
		std::uint8_t unk98[0x68];  // 98
	};
	static_assert(sizeof(hkbCustomTestGeneratorSimpleTypes) == 0x100);

	/**
	 * A hkbCustomTestGeneratorSimpleTypes of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorComplexTypes :
		public hkbCustomTestGeneratorSimpleTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorComplexTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorComplexTypes };

		// members
		std::uint8_t unk100[0x80];  // 100
	};
	static_assert(sizeof(hkbCustomTestGeneratorComplexTypes) == 0x180);

	/**
	 * A hkbCustomTestGeneratorComplexTypes of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorNestedTypesBase :
		public hkbCustomTestGeneratorComplexTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorNestedTypesBase };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorNestedTypesBase };

		// members
		std::uint8_t unk180[0x140];  // 180
	};
	static_assert(sizeof(hkbCustomTestGeneratorNestedTypesBase) == 0x2C0);

	/**
	 * A hkbCustomTestGeneratorNestedTypesBase of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorNestedTypes :
		public hkbCustomTestGeneratorNestedTypesBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorNestedTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorNestedTypes };

		// members
		std::uint8_t unk2C0[0x2D0];  // 2C0
	};
	static_assert(sizeof(hkbCustomTestGeneratorNestedTypes) == 0x590);

	/**
	 * A hkbCustomTestGeneratorNestedTypes of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorBoneTypes :
		public hkbCustomTestGeneratorNestedTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorBoneTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorBoneTypes };

		// members
		std::uint8_t unk590[0x30];  // 590
	};
	static_assert(sizeof(hkbCustomTestGeneratorBoneTypes) == 0x5C0);

	/**
	 * A hkbCustomTestGeneratorBoneTypes of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorAnnotatedTypes :
		public hkbCustomTestGeneratorBoneTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorAnnotatedTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorAnnotatedTypes };

		// members
		std::uint8_t unk5C0[0xC0];  // 5C0
	};
	static_assert(sizeof(hkbCustomTestGeneratorAnnotatedTypes) == 0x680);

	/**
	 * A hkbCustomTestGeneratorAnnotatedTypes of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCustomTestGenerator :
		public hkbCustomTestGeneratorAnnotatedTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGenerator };

		// members
		std::uint8_t unk680[0x10];  // 680
	};
	static_assert(sizeof(hkbCustomTestGenerator) == 0x690);
}
