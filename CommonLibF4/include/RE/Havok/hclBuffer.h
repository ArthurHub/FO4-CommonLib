#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclBuffer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBuffer };
		static constexpr auto VTABLE{ VTABLE::hclBuffer };

		// add
		virtual void Unk_04();             // 04
		virtual void Unk_05();             // 05
		virtual void NotifyBeginAccess();  // 06 - PDB: BSClothUtils::BSTriShapeBuffer::notifyBeginAccess(hclBufferUsage&)
		virtual void Unk_07();             // 07
		virtual void Unk_08();             // 08
		virtual void Unk_09();             // 09

		// members
		std::uint8_t unk10[0x100];  // 10
	};
	static_assert(sizeof(hclBuffer) == 0x110);

	/**
	 * A hclBuffer of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclScratchBuffer :
		public hclBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclScratchBuffer };
		static constexpr auto VTABLE{ VTABLE::hclScratchBuffer };

		// members
		std::uint8_t unk110[0x10];  // 110
	};
	static_assert(sizeof(hclScratchBuffer) == 0x120);

	/**
	 * A hclBuffer of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclShadowBuffer :
		public hclBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclShadowBuffer };
		static constexpr auto VTABLE{ VTABLE::hclShadowBuffer };

		// members
		std::uint8_t unk110[0x10];  // 110
	};
	static_assert(sizeof(hclShadowBuffer) == 0x120);

	/**
	 * A hclBuffer of the engine's. It adds no fields to hclBuffer.
	 */
	class __declspec(novtable) hclStaticShadowBuffer :
		public hclBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStaticShadowBuffer };
		static constexpr auto VTABLE{ VTABLE::hclStaticShadowBuffer };
	};
	static_assert(sizeof(hclStaticShadowBuffer) == 0x110);

	namespace BSClothUtils
	{
		/**
		 * A hclBuffer of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) BSTriShapeBuffer :
			public hclBuffer  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BSClothUtils__BSTriShapeBuffer };
			static constexpr auto VTABLE{ VTABLE::BSClothUtils__BSTriShapeBuffer };

			// members
			std::uint8_t unk110[0x30];  // 110
		};
		static_assert(sizeof(BSTriShapeBuffer) == 0x140);
	}
}
