#pragma once

#include "RE/Havok/hkRelArray.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpConvexShape.h"

namespace RE
{
	/**
	 * A convex shape with its faces. Its four arrays lie behind it, in its own memory.
	 */
	class __declspec(novtable) hknpConvexPolytopeShape :
		public hknpConvexShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpConvexPolytopeShape };
		static constexpr auto VTABLE{ VTABLE::hknpConvexPolytopeShape };

		struct Face
		{
		public:
			// members
			std::uint16_t firstIndex;    // 0 - in indices
			std::uint8_t  numIndices;    // 2
			std::uint8_t  minHalfAngle;  // 3
		};
		static_assert(sizeof(Face) == 0x4);

		/**
		 * What CreateFromVertices calls for four points or more. nullptr when they lie in a line, or a_radius is negative.
		 */
		[[nodiscard]] static hknpConvexPolytopeShape* CreateFromVerticesInternal(const hkStridedVertices& a_vertices, float a_radius, const BuildConfig& a_config = {})
		{
			using func_t = decltype(&hknpConvexPolytopeShape::CreateFromVerticesInternal);
			static REL::Relocation<func_t> func{ REL::RelocationID(720930, 2257201) };  // VR: tested
			return func(a_vertices, a_radius, a_config);
		}

		// members
		hkRelArray<hkVector4f>   planes;   // 40 - one for each face, then zeros up to a multiple of four
		hkRelArray<Face>         faces;    // 44
		hkRelArray<std::uint8_t> indices;  // 48 - into vertices
	};
	static_assert(sizeof(hknpConvexPolytopeShape) == 0x50);
}
