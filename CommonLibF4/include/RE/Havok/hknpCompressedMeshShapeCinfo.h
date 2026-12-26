#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkGeometry;
	struct hknpShapeInstance;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hknpCompressedMeshShapeCinfo
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompressedMeshShapeCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpCompressedMeshShapeCinfo };

		// add
		virtual ~hknpCompressedMeshShapeCinfo();                                                                // 00
		virtual std::int32_t             GetNumVertices() const;                                                // 01
		virtual std::int32_t             GetNumTriangles() const;                                               // 02
		virtual void                     GetVertex(std::int32_t a_index, hkVector4f& a_vertexOut) const;        // 03
		virtual void                     GetTriangle(std::int32_t a_index, std::int32_t* a_verticesOut) const;  // 04 - 3 vertex numbers
		virtual std::uint16_t            GetTriangleShapeTag(std::int32_t a_index) const;                       // 05
		virtual std::int32_t             GetNumShapeInstances() const;                                          // 06 - convex shapes put in the mesh beside its triangles
		virtual const hknpShapeInstance* GetShapeInstance(std::int32_t a_index) const;                          // 07
		virtual std::uint16_t            GetShapeInstanceTag(std::int32_t a_index) const;                       // 08

		// members
		float                   convexRadius;                     // 08
		bool                    mergeCoplanarTriangles;           // 0C - true from the constructor: pairs of triangles become quads
		std::uint8_t            pad0D[3];                         // 0D
		float                   mergeCoplanarTrianglesTolerance;  // 10 - 0.01
		bool                    flagInteriorTriangles;            // 14 - true: marks the triangles on the inner side of an edge
		std::uint8_t            pad15[3];                         // 15
		float                   unk18;                            // 18 - 1e-7, of the tree's builder
		float                   unk1C;                            // 1C - as good as endless
		bool                    unk20;                            // 20 - of the tree's builder
		bool                    optimizeForSpeed;                 // 21
		std::uint8_t            pad22[6];                         // 22
		hkArray<std::uint32_t>* instanceShapeKeys;                // 28 - nullptr, or filled with the shape key of each instance
		hkArray<std::uint8_t>*  unk30;                            // 30 - nullptr, or filled with a byte of the tree's builder for each
	};
	static_assert(sizeof(hknpCompressedMeshShapeCinfo) == 0x38);

	/**
	 * A hknpCompressedMeshShapeCinfo of the engine's.
	 */
	class __declspec(novtable) hknpDefaultCompressedMeshShapeCinfo :
		public hknpCompressedMeshShapeCinfo  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDefaultCompressedMeshShapeCinfo };
		static constexpr auto VTABLE{ VTABLE::hknpDefaultCompressedMeshShapeCinfo };

		// members
		const hkGeometry*        geometry;      // 38 - the mesh, or nullptr; a triangle's material is its shape tag
		const hknpShapeInstance* instances;     // 40
		std::int32_t             numInstances;  // 48
		std::uint32_t            pad4C;         // 4C
	};
	static_assert(sizeof(hknpDefaultCompressedMeshShapeCinfo) == 0x50);
}
