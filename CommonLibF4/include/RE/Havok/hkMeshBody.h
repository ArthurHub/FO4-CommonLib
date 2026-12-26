#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkMatrix4.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkIndexedTransformSet;
	class hkMeshShape;
	class hkMeshVertexBuffer;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkMeshBody :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMeshBody };
		static constexpr auto VTABLE{ VTABLE::hkMeshBody };

		enum class PickDataIdentifier : std::int32_t
		{
			kRigidBodyWithBreakableBody = 1,
			kUser = 4096
		};

		// add
		virtual const hkMeshShape*            GetMeshShape() const;                                                                                        // 04
		virtual void                          GetTransform(hkMatrix4f& a_transform) const;                                                                 // 05
		virtual void                          SetTransform(const hkMatrix4f& a_matrix);                                                                    // 06
		virtual hkMeshVertexBuffer*           GetVertexBuffer(std::int32_t a_sectionIndex);                                                                // 07
		virtual std::int32_t                  GetNumIndexedTransforms();                                                                                   // 08
		virtual void                          SetIndexedTransforms(std::int32_t a_startIndex, const hkMatrix4f* a_matrices, std::int32_t a_numMatrices);   // 09
		virtual void                          GetIndexedTransforms(std::int32_t a_startIndex, hkMatrix4f* a_matrices, std::int32_t a_numMatrices);         // 0A
		virtual void                          GetIndexedInverseTransforms(std::int32_t a_startIndex, hkMatrix4f* a_matrices, std::int32_t a_numMatrices);  // 0B
		virtual const std::int16_t*           GetIndexTransformsOrder() const;                                                                             // 0C
		virtual const hkStringPtr*            GetIndexTransformNames() const;                                                                              // 0D
		virtual const hkMeshBoneIndexMapping* GetIndexMappings() const;                                                                                    // 0E
		virtual std::int32_t                  GetNumIndexMappings() const;                                                                                 // 0F
		virtual hkResult                      SetPickingData(std::int32_t a_id, void* a_data);                                                             // 10
		virtual void                          Unk_11();                                                                                                    // 11
		virtual void                          CompleteUpdate();                                                                                            // 12 - the exe's versions read no arguments
		virtual const char*                   GetName() const;                                                                                             // 13
		virtual void                          SetName(const char* a_name);                                                                                 // 14
	};
	static_assert(sizeof(hkMeshBody) == 0x10);

	/**
	 * A hkMeshBody of the engine's.
	 */
	class __declspec(novtable) hkMemoryMeshBody :
		public hkMeshBody  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryMeshBody };
		static constexpr auto VTABLE{ VTABLE::hkMemoryMeshBody };

		// members
		hkMatrix4f                      transform;      // 10
		hkRefPtr<hkIndexedTransformSet> transformSet;   // 50
		hkRefPtr<hkMeshShape>           shape;          // 58
		hkArray<hkMeshVertexBuffer*>    vertexBuffers;  // 60
		hkStringPtr                     name;           // 70
	};
	static_assert(sizeof(hkMemoryMeshBody) == 0x80);
}
