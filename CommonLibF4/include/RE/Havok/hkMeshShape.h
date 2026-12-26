#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix4.h"
#include "RE/Havok/hkMeshSection.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hkMeshMaterial;
	class hkMeshShape;
	class hkMeshVertexBuffer;
	class hkSkinnedMeshShape;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshShape :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkMeshShape };

		enum class AccessFlags : std::uint32_t
		{
			kIndices = 1u << 0,
			kVertexBuffer = 1u << 1
		};

		// add
		virtual std::int32_t GetNumSections() const;                                                                                   // 04
		virtual void         LockSection(std::int32_t a_sectionIndex, std::uint8_t a_accessFlags, hkMeshSection& a_sectionOut) const;  // 05
		virtual void         UnlockSection(const hkMeshSection& a_section) const;                                                      // 06
		virtual const char*  GetName() const;                                                                                          // 07
		virtual void         SetName(const char* a_name);                                                                              // 08
	};
	static_assert(sizeof(hkMeshShape) == 0x10);

	/**
	 * A hkMeshShape of the engine's.
	 */
	class __declspec(novtable) hkMemoryMeshShape :
		public hkMeshShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshShape };

		struct Section
		{
		public:
			// members
			hkMeshVertexBuffer*                                       vertexBuffer;       // 00
			hkMeshMaterial*                                           material;           // 08
			hkMeshBoneIndexMapping                                    boneMatrixMap;      // 10
			hkEnum<hkMeshSection::PrimitiveType, std::uint8_t>        primitiveType;      // 20
			std::int32_t                                              numPrimitives;      // 24
			hkEnum<hkMeshSection::MeshSectionIndexType, std::uint8_t> indexType;          // 28
			std::int32_t                                              vertexStartIndex;   // 2C
			std::int32_t                                              transformIndex;     // 30
			std::int32_t                                              indexBufferOffset;  // 34
		};
		static_assert(sizeof(Section) == 0x38);

		// members
		hkArray<Section>       sections;   // 10
		hkArray<std::uint16_t> indices16;  // 20
		hkArray<std::uint32_t> indices32;  // 30
		hkStringPtr            name;       // 40
	};
	static_assert(sizeof(hkMemoryMeshShape) == 0x48);

	/**
	 * A hkMeshShape of the engine's.
	 */
	class __declspec(novtable) hkSkinBinding :
		public hkMeshShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSkinBinding };
		static constexpr auto VTABLE{ VTABLE::hkSkinBinding };

		// members
		hkRefPtr<hkMeshShape> skin;                     // 10
		hkArray<hkMatrix4f>   worldFromBoneTransforms;  // 18
		hkArray<hkStringPtr>  boneNames;                // 28
	};
	static_assert(sizeof(hkSkinBinding) == 0x38);

	/**
	 * A hkMeshShape of the engine's.
	 */
	class __declspec(novtable) hkSkinnedRefMeshShape :
		public hkMeshShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSkinnedRefMeshShape };
		static constexpr auto VTABLE{ VTABLE::hkSkinnedRefMeshShape };

		// members
		hkRefPtr<hkSkinnedMeshShape> skinnedMeshShape;         // 10
		hkArray<std::int16_t>        bones;                    // 18
		hkArray<hkVector4f>          localFromRootTransforms;  // 28
		hkStringPtr                  name;                     // 38
	};
	static_assert(sizeof(hkSkinnedRefMeshShape) == 0x40);
}
