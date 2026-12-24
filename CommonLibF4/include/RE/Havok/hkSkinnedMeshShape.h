#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkSkinnedMeshShape :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSkinnedMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkSkinnedMeshShape };

		// add
		virtual void Unk_04();           // 04
		virtual void Unk_05();           // 05
		virtual void Unk_06();           // 06
		virtual void GetBoneSetBones();  // 07 - PDB: hkStorageSkinnedMeshShape::getBoneSetBones(hkHandle<ushort,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>,hkArray<short,hkContainerHeapAllocator>&)
		virtual void Unk_08();           // 08
		virtual void Unk_09();           // 09
		virtual void Unk_0A();           // 0A
		virtual void Unk_0B();           // 0B
		virtual void Unk_0C();           // 0C
		virtual void AddBoneSection();   // 0D - PDB: hkStorageSkinnedMeshShape::addBoneSection(hkMeshShape*,hkHandle<ushort,65535,hkSkinnedMeshShape::BoneSetIdDiscriminant>,short)
		virtual void AddPart();          // 0E - PDB: hkStorageSkinnedMeshShape::addPart(hkSkinnedMeshShape::Part&)
		virtual void Unk_0F();           // 0F
		virtual void AddBoneSet();       // 10 - PDB: hkStorageSkinnedMeshShape::addBoneSet(short*,int)
	};
	static_assert(sizeof(hkSkinnedMeshShape) == 0x10);

	/**
	 * A hkSkinnedMeshShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkStorageSkinnedMeshShape :
		public hkSkinnedMeshShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStorageSkinnedMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkStorageSkinnedMeshShape };

		// members
		std::uint8_t unk10[0x48];  // 10
	};
	static_assert(sizeof(hkStorageSkinnedMeshShape) == 0x58);
}
