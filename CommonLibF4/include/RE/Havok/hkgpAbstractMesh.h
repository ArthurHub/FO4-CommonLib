#pragma once

#include "RE/Havok/hkContainerHeapAllocator.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkcdGsk.h"
#include "RE/Havok/hkcdGskBase.h"

namespace RE
{
	class hkVector4f;

	namespace hkgpMeshBase
	{
		struct Edge;
		struct Triangle;
		struct Vertex;
	}

	namespace hkgpIndexedMeshDefinitions
	{
		struct Edge;
		struct Triangle;
		struct Vertex;
	}

	/**
	 * Havok's half-edge mesh of the given edge, vertex and triangle types. It adds one virtual function; 0x40 for both
	 * instantiations the game has (hkgpMesh's and hkgpIndexedMesh's) by its own Havok sized delete.
	 */
	template <class Edge, class Vertex, class Triangle, class Allocator>
	class __declspec(novtable) hkgpAbstractMesh :
		public hkReferencedObject  // 00
	{
	public:
		// add
		virtual void Unk_04();  // 04

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>) == 0x40);
	static_assert(sizeof(hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>) == 0x40);

	/**
	 * A hkgpAbstractMesh of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkgpMesh :
		public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpMesh };
		static constexpr auto VTABLE{ VTABLE::hkgpMesh };
		struct ExternShape;
		struct TriangleShape;

		class IConvexOverlap;

		// members
		std::uint8_t unk40[0x58];  // 40
	};
	static_assert(sizeof(hkgpMesh) == 0x98);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkgpMesh::IConvexOverlap
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpMesh__IConvexOverlap };
		static constexpr auto VTABLE{ VTABLE::hkgpMesh__IConvexOverlap };

		class IConvexShape;

		// add
		virtual void Unk_00();                                                                                                                                     // 00
		virtual void Distance();                                                                                                                                   // 01 - PDB: IConvexOverlapImpl::distance(hkgpMesh::IConvexOverlap::IConvexShape*,hkgpMesh::IConvexOverlap::IConvexShape*,bool)
		virtual bool CheckOverlap(hkgpMesh::IConvexOverlap::IConvexShape* a_convexShape1, hkgpMesh::IConvexOverlap::IConvexShape* a_convexShape2, float a_value);  // 02
	};
	static_assert(sizeof(hkgpMesh::IConvexOverlap) == 0x8);

	/**
	 * A hkgpMesh::IConvexOverlap of the engine's. It adds no fields to hkgpMesh::IConvexOverlap.
	 */
	struct __declspec(novtable) IConvexOverlapImpl :
		public hkgpMesh::IConvexOverlap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IConvexOverlapImpl };
		static constexpr auto VTABLE{ VTABLE::IConvexOverlapImpl };

		class ShapeInterface;
	};
	static_assert(sizeof(IConvexOverlapImpl) == 0x8);

	/**
	 * A hkgpAbstractMesh of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkgpIndexedMesh :
		public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpIndexedMesh };
		static constexpr auto VTABLE{ VTABLE::hkgpIndexedMesh };
		struct IVertexRemoval;
		struct ITriangleRemoval;
		struct IEdgeCollapse;
		struct EdgeBarrier;

		// members
		std::uint8_t unk40[0x50];  // 40
	};
	static_assert(sizeof(hkgpIndexedMesh) == 0x90);

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkgpMesh::IConvexOverlap::IConvexShape
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpMesh__IConvexOverlap__IConvexShape };
		static constexpr auto VTABLE{ VTABLE::hkgpMesh__IConvexOverlap__IConvexShape };

		// add
		virtual ~IConvexShape();                                                                   // 00
		virtual void Unk_01();                                                                     // 01
		virtual void getSupportingVertex(const hkVector4f& a_direction, hkVector4f& a_out) const;  // 02
		virtual void GetBoundingBox();                                                             // 03 - PDB: hkgpMesh::TriangleShape::getBoundingBox(void)
	};
	static_assert(sizeof(hkgpMesh::IConvexOverlap::IConvexShape) == 0x8);

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) hkgpIndexedMesh::IVertexRemoval
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpIndexedMesh__IVertexRemoval };
		static constexpr auto VTABLE{ VTABLE::hkgpIndexedMesh__IVertexRemoval };

		// add
		virtual void Unk_00();        // 00
		virtual void removeVertex();  // 01 - PDB: hkgpCgoInternal::ICollapse::removeVertex(hkgpIndexedMeshDefinitions::Vertex *)
	};
	static_assert(sizeof(hkgpIndexedMesh::IVertexRemoval) == 0x8);

	/**
	 * A hkgpIndexedMesh::IVertexRemoval of the engine's. It adds no fields to hkgpIndexedMesh::IVertexRemoval.
	 */
	struct __declspec(novtable) hkgpIndexedMesh::ITriangleRemoval :
		public hkgpIndexedMesh::IVertexRemoval  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpIndexedMesh__ITriangleRemoval };
		static constexpr auto VTABLE{ VTABLE::hkgpIndexedMesh__ITriangleRemoval };

		// add
		virtual void RemoveTriangle();  // 02 - PDB: hkgpCgoInternal::ICollapse::removeTriangle(hkgpIndexedMeshDefinitions::Triangle*)
	};
	static_assert(sizeof(hkgpIndexedMesh::ITriangleRemoval) == 0x8);

	/**
	 * A hkgpIndexedMesh::ITriangleRemoval of the engine's. It adds no fields to hkgpIndexedMesh::ITriangleRemoval.
	 */
	struct __declspec(novtable) hkgpIndexedMesh::IEdgeCollapse :
		public hkgpIndexedMesh::ITriangleRemoval  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpIndexedMesh__IEdgeCollapse };
		static constexpr auto VTABLE{ VTABLE::hkgpIndexedMesh__IEdgeCollapse };

		// add
		virtual bool ValidTriangleSet(hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& a_arrayBase, hkgpIndexedMeshDefinitions::Vertex* a_vertex1, hkgpIndexedMeshDefinitions::Vertex* a_vertex2);  // 03
		virtual void Bind();                                                                                                                                                                           // 04 - PDB: hkgpCgoInternal::ICollapse::bind(hkgpIndexedMeshDefinitions::Edge,hkgpIndexedMeshDefinitions::Edge)
	};
	static_assert(sizeof(hkgpIndexedMesh::IEdgeCollapse) == 0x8);

	namespace hkgpCgoInternal
	{
		/**
		 * A hkgpIndexedMesh::IEdgeCollapse of the engine's. Its fields are not mapped.
		 */
		struct __declspec(novtable) ICollapse :
			public hkgpIndexedMesh::IEdgeCollapse  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkgpCgoInternal__ICollapse };
			static constexpr auto VTABLE{ VTABLE::hkgpCgoInternal__ICollapse };

			// members
			std::uint8_t unk08[0x10];  // 08
		};
		static_assert(sizeof(ICollapse) == 0x18);
	}

	/**
	 * A class of the engine's.
	 */
	struct __declspec(novtable) hkgpIndexedMesh::EdgeBarrier
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpIndexedMesh__EdgeBarrier };
		static constexpr auto VTABLE{ VTABLE::hkgpIndexedMesh__EdgeBarrier };

		// add
		virtual ~EdgeBarrier();          // 00
		virtual bool isBlocked() const;  // 01 - PDB: hkgpIndexedMesh::EdgeBarrier::isBlocked(hkgpIndexedMeshDefinitions::Edge)const
	};
	static_assert(sizeof(hkgpIndexedMesh::EdgeBarrier) == 0x8);

	/**
	 * A hkgpMesh::IConvexOverlap::IConvexShape of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkgpMesh::ExternShape :
		public hkgpMesh::IConvexOverlap::IConvexShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpMesh__ExternShape };
		static constexpr auto VTABLE{ VTABLE::hkgpMesh__ExternShape };

		// members
		std::uint8_t unk08[0x10];  // 08
	};
	static_assert(sizeof(hkgpMesh::ExternShape) == 0x18);

	/**
	 * A hkgpMesh::IConvexOverlap::IConvexShape of the engine's. Its fields are not mapped.
	 */
	struct __declspec(novtable) hkgpMesh::TriangleShape :
		public hkgpMesh::IConvexOverlap::IConvexShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkgpMesh__TriangleShape };
		static constexpr auto VTABLE{ VTABLE::hkgpMesh__TriangleShape };

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(hkgpMesh::TriangleShape) == 0x10);

	/**
	 * A pair of convex shapes for IConvexOverlapImpl's distance.
	 */
	class __declspec(novtable) IConvexOverlapImpl::ShapeInterface :
		public hkcdGskBase::ShapeInterface,  // 00
		public hkcdGsk::Cache                // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IConvexOverlapImpl__ShapeInterface };
		static constexpr auto VTABLE{ VTABLE::IConvexOverlapImpl__ShapeInterface };

		// override (hkcdGskBase::ShapeInterface)
		void Unk_00() override;                       // 00
		void getSupportingVertices() const override;  // 01 - PDB: hkcdGsk_Vector4ShapeInterface::getSupportingVertices(void const *,hkVector4f const &,void const *,hkTransformf const &,hkcdVertex *,hkcdVertex *,hkVector4f *)const
	};
	static_assert(sizeof(IConvexOverlapImpl::ShapeInterface) == 0x10);

	namespace hkgpIndexedMeshInternals
	{
		/**
		 * An IEdgeCollapse of the engine's. It adds no fields.
		 */
		class __declspec(novtable) DefaultEdgeCollapseInterface :
			public hkgpIndexedMesh::IEdgeCollapse  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::hkgpIndexedMeshInternals__DefaultEdgeCollapseInterface };
			static constexpr auto VTABLE{ VTABLE::hkgpIndexedMeshInternals__DefaultEdgeCollapseInterface };

			// override (hkgpIndexedMesh::IEdgeCollapse)
			void Unk_00() override;                                                                                                                                                                         // 00
			void removeVertex() override;                                                                                                                                                                   // 01 - PDB: hkgpCgoInternal::ICollapse::removeVertex(hkgpIndexedMeshDefinitions::Vertex *)
			void RemoveTriangle() override;                                                                                                                                                                 // 02
			bool ValidTriangleSet(hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& a_arrayBase, hkgpIndexedMeshDefinitions::Vertex* a_vertex1, hkgpIndexedMeshDefinitions::Vertex* a_vertex2) override;  // 03
			void Bind() override;                                                                                                                                                                           // 04
		};
		static_assert(sizeof(DefaultEdgeCollapseInterface) == 0x8);
	}
}
