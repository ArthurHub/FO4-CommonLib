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

		// what AddBoneSet returns: the index of the set, and a class to the calling convention
		struct BoneSetId
		{
		public:
			// members
			std::uint16_t value;  // 00
		};
		static_assert(sizeof(BoneSetId) == 0x2);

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
		virtual std::int32_t GetNumBoneSections() const;                                                                            // 04
		virtual void         GetBoneSection(std::int32_t a_boneSectionIndex, BoneSection& a_boneSectionOut) const;                  // 05
		virtual void         GetBoneSet(std::uint16_t a_boneSetId, BoneSet& a_boneSetOut) const;                                    // 06
		virtual void         GetBoneSetBones(std::uint16_t a_boneSetId, hkArray<std::int16_t>& a_bonesOut) const;                   // 07
		virtual std::int32_t GetNumParts() const;                                                                                   // 08
		virtual void         GetPart(std::int32_t a_partIndex, Part& a_partOut) const;                                              // 09
		virtual void         DbgOut() const;                                                                                        // 0A
		virtual const char*  GetName() const;                                                                                       // 0B
		virtual void         SetName(const char* a_name);                                                                           // 0C
		virtual void         AddBoneSection(hkMeshShape* a_meshShape, std::uint16_t a_startBoneSetId, std::int16_t a_numBoneSets);  // 0D
		virtual void         AddPart(const Part& a_part);                                                                           // 0E
		virtual void         SortParts();                                                                                           // 0F
		virtual BoneSetId    AddBoneSet(const std::int16_t* a_boneIndices, std::int32_t a_numBones);                                // 10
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
