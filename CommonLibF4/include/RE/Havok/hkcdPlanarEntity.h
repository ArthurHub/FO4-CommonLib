#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkContainerHeapAllocator.h"
#include "RE/Havok/hkHandle.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkcdPlanarGeometryPlanesCollection;
	class hkcdPlanarGeometryPolygonCollection;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkcdPlanarEntity :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarEntity };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarEntity };

		// add
		virtual void ExtractGeometry(hkGeometry& a_geometry);  // 04

		// members
		void* debugger;  // 10
	};
	static_assert(sizeof(hkcdPlanarEntity) == 0x18);

	/**
	 * A hkcdPlanarEntity of the engine's.
	 */
	class __declspec(novtable) hkcdPlanarGeometry :
		public hkcdPlanarEntity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarGeometry };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarGeometry };

		struct VertexStorage;

		// members
		hkRefPtr<hkcdPlanarGeometryPlanesCollection>  planes;    // 18
		hkRefPtr<hkcdPlanarGeometryPolygonCollection> polys;     // 20
		void*                                         vertices;  // 28
	};
	static_assert(sizeof(hkcdPlanarGeometry) == 0x30);

	/**
	 * A hkcdPlanarEntity of the engine's.
	 */
	class __declspec(novtable) hkcdPlanarSolid :
		public hkcdPlanarEntity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarSolid };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarSolid };

		enum class NodeTypes : std::int32_t
		{
			kInternal = 0,
			kIn = 1,
			kOut = 2,
			kUnknown = 3,
			kInvalid = 4,
			kFree = 15
		};

		struct Node
		{
		public:
			// members
			std::uint32_t parent;          // 00
			std::uint32_t left;            // 04
			std::uint32_t right;           // 08
			std::uint32_t nextFreeNodeId;  // 0C
			std::uint32_t planeId;         // 10
			std::uint32_t data;            // 14
			std::uint32_t typeAndFlags;    // 18
		};
		static_assert(sizeof(Node) == 0x1C);

		struct ArrayMgr;

		struct NodeStorage;

		// members
		hkRefPtr<NodeStorage>                        nodes;       // 18
		hkRefPtr<hkcdPlanarGeometryPlanesCollection> planes;      // 20
		std::uint32_t                                rootNodeId;  // 28
	};
	static_assert(sizeof(hkcdPlanarSolid) == 0x30);

	/**
	 * A hkcdPlanarEntity of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkcdVertexGeometry :
		public hkcdPlanarEntity  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdVertexGeometry };
		static constexpr auto VTABLE{ VTABLE::hkcdVertexGeometry };
		struct VPolygonCollection;
		class VPolygonCollectionBase;

		// members
		std::uint8_t unk18[0xDC8];  // 18
	};
	static_assert(sizeof(hkcdVertexGeometry) == 0xDE0);

	/**
	 * A hkReferencedObject of the engine's.
	 */
	struct __declspec(novtable) hkcdPlanarSolid::NodeStorage :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarSolid__NodeStorage };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarSolid__NodeStorage };

		// members
		hkArray<Node> storage;          // 10
		std::uint32_t firstFreeNodeId;  // 20
	};
	static_assert(sizeof(hkcdPlanarSolid::NodeStorage) == 0x28);

	class hkVector4d;

	namespace hkcdPlanarGeometryPrimitives
	{
		struct alignas(0x10) Plane
		{
		public:
			// members
			std::int64_t iEqn[4];  // 00
			std::int64_t dEqn[4];  // 20
		};
		static_assert(sizeof(Plane) == 0x40);

		/**
		 * The planar geometry's collection of polygons or cells. Only Collection<28> is in the game: 0xD90 by its own
		 * Havok sized delete. It adds no virtual function.
		 */
		template <std::int32_t N>
		class __declspec(novtable) Collection :
			public hkReferencedObject  // 00
		{
		public:
			// members
			hkArray<std::int32_t> storage;                   // 010
			std::uint32_t         primaryBitmap;             // 020
			std::uint32_t         secondaryBitmaps[N - 2];   // 024
			std::uint32_t         freeBlocks[(N - 2) * 32];  // 08C
		};
		static_assert(sizeof(Collection<28>) == 0xD90);
	}

	/**
	 * The polygons of a planar geometry. It adds no fields to Collection<28> (0xD90 by its own Havok sized delete).
	 */
	class __declspec(novtable) hkcdPlanarGeometryPolygonCollection :
		public hkcdPlanarGeometryPrimitives::Collection<28>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarGeometryPolygonCollection };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarGeometryPolygonCollection };

		struct Polygon;
		struct PolygonIdDiscriminant;
	};
	static_assert(sizeof(hkcdPlanarGeometryPolygonCollection) == 0xD90);

	/**
	 * The cells of a planar solid. It adds no fields to Collection<28> (0xD90 by its own Havok sized delete).
	 */
	class __declspec(novtable) hkcdConvexCellsCollection :
		public hkcdPlanarGeometryPrimitives::Collection<28>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdConvexCellsCollection };
		static constexpr auto VTABLE{ VTABLE::hkcdConvexCellsCollection };

		struct Cell;
		struct CellIdDiscriminant;
	};
	static_assert(sizeof(hkcdConvexCellsCollection) == 0xD90);

	/**
	 * A tree of convex cells over Element (a polygon or a cell, named by ElementId) of Geometry. It adds no virtual
	 * function; 0x28 for both instantiations the game has by its own Havok sized delete.
	 */
	template <class Element, class ElementId, class Geometry>
	class __declspec(novtable) hkcdConvexCellsTree :
		public hkcdPlanarEntity  // 00
	{
	public:
		// members
		Geometry*           cells;  // 18 - a counted reference
		hkcdPlanarGeometry* mesh;   // 20 - a counted reference
	};
	static_assert(sizeof(hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, hkHandle<std::uint32_t, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkcdPlanarGeometry>) == 0x28);
	static_assert(sizeof(hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<std::uint32_t, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>) == 0x28);

	/**
	 * A planar geometry's vertices, in double precision: a referenced object that is an hkArray (0x20 by its own Havok
	 * sized delete).
	 */
	struct __declspec(novtable) hkcdPlanarGeometry::VertexStorage :
		public hkReferencedObject,                            // 00
		public hkArray<hkVector4d, hkContainerHeapAllocator>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarGeometry__VertexStorage };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarGeometry__VertexStorage };
	};
	static_assert(sizeof(hkcdPlanarGeometry::VertexStorage) == 0x20);

	/**
	 * A hkcdConvexCellsTree of the engine's.
	 */
	class __declspec(novtable) hkcdConvexCellsTree2D :
		public hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, hkHandle<std::uint32_t, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkcdPlanarGeometry>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdConvexCellsTree2D };
		static constexpr auto VTABLE{ VTABLE::hkcdConvexCellsTree2D };

		// members
		std::uint32_t supportPlaneId;  // 28
		std::uint32_t pad2C;           // 2C
	};
	static_assert(sizeof(hkcdConvexCellsTree2D) == 0x30);

	/**
	 * A hkcdConvexCellsTree of the engine's.
	 */
	class __declspec(novtable) hkcdConvexCellsTree3D :
		public hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<std::uint32_t, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdConvexCellsTree3D };
		static constexpr auto VTABLE{ VTABLE::hkcdConvexCellsTree3D };

		// members
		std::uint32_t boundingPolygonIds[6];  // 28
		bool          buildCellConnectivity;  // 40
		std::uint8_t  pad41[7];               // 41
	};
	static_assert(sizeof(hkcdConvexCellsTree3D) == 0x48);

	/**
	 * A hkcdPlanarGeometryPrimitives::Collection of the engine's.
	 */
	struct __declspec(novtable) hkcdPlanarSolid::ArrayMgr :
		public hkcdPlanarGeometryPrimitives::Collection<28>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdPlanarSolid__ArrayMgr };
		static constexpr auto VTABLE{ VTABLE::hkcdPlanarSolid__ArrayMgr };

		// members
		hkArray<std::uint64_t> arrays;          // D90 - a hkFreeListArray of the arrays' slots
		std::int32_t           firstFreeArray;  // DA0
		std::uint32_t          padDA4;          // DA4
	};
	static_assert(sizeof(hkcdPlanarSolid::ArrayMgr) == 0xDA8);

	/**
	 * A hkcdPlanarGeometryPrimitives::Collection of the engine's. It adds no fields to hkcdPlanarGeometryPrimitives::Collection<28>.
	 */
	class __declspec(novtable) hkcdVertexGeometry::VPolygonCollectionBase :
		public hkcdPlanarGeometryPrimitives::Collection<28>  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdVertexGeometry__VPolygonCollectionBase };
		static constexpr auto VTABLE{ VTABLE::hkcdVertexGeometry__VPolygonCollectionBase };
	};
	static_assert(sizeof(hkcdVertexGeometry::VPolygonCollectionBase) == 0xD90);

	/**
	 * A hkcdVertexGeometry::VPolygonCollectionBase of the engine's. It adds no fields to hkcdVertexGeometry::VPolygonCollectionBase.
	 */
	struct __declspec(novtable) hkcdVertexGeometry::VPolygonCollection :
		public hkcdVertexGeometry::VPolygonCollectionBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkcdVertexGeometry__VPolygonCollection };
		static constexpr auto VTABLE{ VTABLE::hkcdVertexGeometry__VPolygonCollection };
	};
	static_assert(sizeof(hkcdVertexGeometry::VPolygonCollection) == 0xD90);
}
