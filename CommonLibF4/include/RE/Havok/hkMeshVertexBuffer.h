#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshVertexBuffer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkMeshVertexBuffer };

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
	static_assert(sizeof(hkMeshVertexBuffer) == 0x10);

	/**
	 * A hkMeshVertexBuffer of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMemoryMeshVertexBuffer :
		public hkMeshVertexBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshVertexBuffer };

		// members
		std::uint8_t unk10[0x1A8];  // 10
	};
	static_assert(sizeof(hkMemoryMeshVertexBuffer) == 0x1B8);

	/**
	 * A hkMeshVertexBuffer of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMultipleVertexBuffer :
		public hkMeshVertexBuffer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMultipleVertexBuffer };
		static constexpr auto VTABLE{ VTABLE::hkMultipleVertexBuffer };

		// members
		std::uint8_t unk10[0x150];  // 10
	};
	static_assert(sizeof(hkMultipleVertexBuffer) == 0x160);
}
