#pragma once

#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	struct hkGeometry;

	/**
	 * Where a hknpExternMeshShape gets its triangles from. A mod can derive its own and hand out a mesh it already has. The physics'
	 * threads call it, several at a time, whenever something is near a triangle: it has to be quick, and the triangles have to stay.
	 */
	class __declspec(novtable) hknpExternMeshShapeGeometry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpExternMeshShapeGeometry };
		static constexpr auto VTABLE{ VTABLE::hknpExternMeshShapeGeometry };

		// add
		virtual std::int32_t  GetNumTriangles() const = 0;                                               // 04
		virtual void          GetTriangle(std::int32_t a_index, hkVector4f (&a_vertices)[3]) const = 0;  // 05 - in the shape's space
		virtual std::uint16_t GetTriangleShapeTag(std::int32_t a_index) const = 0;                       // 06 - what the world's shape tag codec turns into a material and a filter
		virtual bool          NeedsBuildContext() const { return false; }                                // 07 - true: the shape's tree keeps a record for building it anew
	};
	static_assert(sizeof(hknpExternMeshShapeGeometry) == 0x10);

	/**
	 * One that reads a hkGeometry; a triangle's material is its tag.
	 */
	class __declspec(novtable) hknpDefaultExternMeshShapeGeometry :
		public hknpExternMeshShapeGeometry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpDefaultExternMeshShapeGeometry };
		static constexpr auto VTABLE{ VTABLE::hknpDefaultExternMeshShapeGeometry };

		// members
		alignas(0x10) hkRefPtr<hkGeometry> geometry;  // 10
	};
	static_assert(sizeof(hknpDefaultExternMeshShapeGeometry) == 0x20);
}
