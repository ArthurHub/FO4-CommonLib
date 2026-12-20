#pragma once

#include "RE/Havok/hknpConvexShape.h"

namespace RE
{
	/**
	 * A sphere: its center four times as vertices, and the radius in convexRadius.
	 */
	class __declspec(novtable) hknpSphereShape :
		public hknpConvexShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpSphereShape };
		static constexpr auto VTABLE{ VTABLE::hknpSphereShape };

		/**
		 * In Havok's units. The shape has one reference, which RemoveReference gives back.
		 */
		[[nodiscard]] static hknpSphereShape* CreateSphereShape(const hkVector4f& a_center, float a_radius)
		{
			using func_t = decltype(&hknpSphereShape::CreateSphereShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(1116388, 2256377) };  // VR: tested
			return func(a_center, a_radius);
		}
	};
	static_assert(sizeof(hknpSphereShape) == 0x40);
}
