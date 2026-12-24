#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBufferDefinition :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBufferDefinition };
		static constexpr auto VTABLE{ VTABLE::hclBufferDefinition };

		// add
		virtual void     Unk_04();                                  // 04
		virtual hkResult CheckBufferValidity(hclBuffer* a_buffer);  // 05

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(hclBufferDefinition) == 0x48);

	/**
	 * A hclBufferDefinition of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclScratchBufferDefinition :
		public hclBufferDefinition  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclScratchBufferDefinition };
		static constexpr auto VTABLE{ VTABLE::hclScratchBufferDefinition };

		// members
		std::uint8_t unk48[0x18];  // 48
	};
	static_assert(sizeof(hclScratchBufferDefinition) == 0x60);

	/**
	 * A hclBufferDefinition of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclShadowBufferDefinition :
		public hclBufferDefinition  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclShadowBufferDefinition };
		static constexpr auto VTABLE{ VTABLE::hclShadowBufferDefinition };

		// members
		std::uint8_t unk48[0x18];  // 48
	};
	static_assert(sizeof(hclShadowBufferDefinition) == 0x60);

	/**
	 * A hclBufferDefinition of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclStaticShadowBufferDefinition :
		public hclBufferDefinition  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStaticShadowBufferDefinition };
		static constexpr auto VTABLE{ VTABLE::hclStaticShadowBufferDefinition };

		// members
		std::uint8_t unk48[0x50];  // 48
	};
	static_assert(sizeof(hclStaticShadowBufferDefinition) == 0x98);
}
