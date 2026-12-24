#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshShape :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkMeshShape };

		// add
		virtual void Unk_04();         // 04
		virtual void LockSection();    // 05 - PDB: hkMemoryMeshShape::lockSection(int,uchar,hkMeshSection&)
		virtual void UnlockSection();  // 06 - PDB: hkMemoryMeshShape::unlockSection(hkMeshSection&)
		virtual void Unk_07();         // 07
		virtual void Unk_08();         // 08
	};
	static_assert(sizeof(hkMeshShape) == 0x10);

	/**
	 * A hkMeshShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMemoryMeshShape :
		public hkMeshShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshShape };

		// members
		std::uint8_t unk10[0x38];  // 10
	};
	static_assert(sizeof(hkMemoryMeshShape) == 0x48);

	/**
	 * A hkMeshShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkSkinBinding :
		public hkMeshShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSkinBinding };
		static constexpr auto VTABLE{ VTABLE::hkSkinBinding };

		// members
		std::uint8_t unk10[0x28];  // 10
	};
	static_assert(sizeof(hkSkinBinding) == 0x38);

	/**
	 * A hkMeshShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkSkinnedRefMeshShape :
		public hkMeshShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSkinnedRefMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkSkinnedRefMeshShape };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkSkinnedRefMeshShape) == 0x40);
}
