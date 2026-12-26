#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkMeshShape;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkSkinnedMeshShape :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSkinnedMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkSkinnedMeshShape };

		struct BoneSet
		{
		public:
			// members
			std::uint16_t boneBufferOffset;  // 00
			std::uint16_t numBones;          // 02
		};
		static_assert(sizeof(BoneSet) == 0x4);

		struct BoneSection
		{
		public:
			// members
			hkMeshShape*  meshBuffer;      // 00
			std::uint16_t startBoneSetId;  // 08
			std::int16_t  numBoneSets;     // 0A
		};
		static_assert(sizeof(BoneSection) == 0x10);

		struct Part
		{
		public:
			// members
			std::int32_t  startVertex;       // 00
			std::int32_t  numVertices;       // 04
			std::int32_t  startIndex;        // 08
			std::int32_t  numIndices;        // 0C
			std::uint16_t boneSetId;         // 10
			std::uint16_t meshSectionIndex;  // 12
			hkVector4f    boundingSphere;    // 20
		};
		static_assert(sizeof(Part) == 0x30);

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
	 * A hkSkinnedMeshShape of the engine's.
	 */
	class __declspec(novtable) hkStorageSkinnedMeshShape :
		public hkSkinnedMeshShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStorageSkinnedMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkStorageSkinnedMeshShape };

		// members
		hkArray<std::int16_t>                    bonesBuffer;   // 10
		hkArray<hkSkinnedMeshShape::BoneSet>     boneSets;      // 20
		hkArray<hkSkinnedMeshShape::BoneSection> boneSections;  // 30
		hkArray<hkSkinnedMeshShape::Part>        parts;         // 40
		hkStringPtr                              name;          // 50
	};
	static_assert(sizeof(hkStorageSkinnedMeshShape) == 0x58);
}
