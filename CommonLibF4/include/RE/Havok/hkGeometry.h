#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkHeap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * A triangle mesh: hknpShape::BuildSurfaceGeometry fills one with a shape's surface, in Havok's units. A mod's own
	 * can be on the stack; it frees its arrays when it goes. The calling thread needs a hkMemoryRouter.
	 */
	struct __declspec(novtable) hkGeometry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkGeometry };
		static constexpr auto VTABLE{ VTABLE::hkGeometry };

		enum class GeometryType : std::int32_t
		{
			kStatic = 0,
			kDynamicVertices = 1
		};

		/**
		 * Three indices into vertices, and the material.
		 */
		struct Triangle
		{
		public:
			// members
			std::int32_t a;         // 0
			std::int32_t b;         // 4
			std::int32_t c;         // 8
			std::int32_t material;  // C - a convex shape has none (-1 or 0xFFFF)
		};
		static_assert(sizeof(Triangle) == 0x10);

		HK_HEAP_REDEFINE_NEW()

		hkGeometry()
		{
			stl::emplace_vtable(this);
			memSizeAndRefCount = 0xFFFF0001;
		}

		hkGeometry(const hkGeometry&) = delete;

		~hkGeometry() override
		{
			triangles.clear_and_deallocate();
			vertices.clear_and_deallocate();
		}

		hkGeometry& operator=(const hkGeometry&) = delete;

		// members
		hkArray<hkVector4f> vertices;   // 10
		hkArray<Triangle>   triangles;  // 20
	};
	static_assert(offsetof(hkGeometry, vertices) == 0x10);
	static_assert(offsetof(hkGeometry, triangles) == 0x20);
	static_assert(sizeof(hkGeometry) == 0x30);
}
