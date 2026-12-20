#pragma once

#include "RE/Havok/hknpConvexPolytopeShape.h"

namespace RE
{
	/**
	 * A triangle, with a front and a back face. It takes 0xF0 bytes, its arrays included.
	 */
	class __declspec(novtable) hknpTriangleShape :
		public hknpConvexPolytopeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpTriangleShape };
		static constexpr auto VTABLE{ VTABLE::hknpTriangleShape };

		/**
		 * A copy of Havok's model triangle, for SetVertices. The shape has one reference, which RemoveReference gives back.
		 */
		[[nodiscard]] static hknpTriangleShape* CreateEmptyTriangleShape(float a_radius)
		{
			using func_t = decltype(&hknpTriangleShape::CreateEmptyTriangleShape);
			static REL::Relocation<func_t> func{ REL::RelocationID(1355865, 2256226) };  // VR: tested
			return func(a_radius);
		}

		[[nodiscard]] static hknpTriangleShape* CreateTriangleShape(const hkVector4f& a_vertexA, const hkVector4f& a_vertexB, const hkVector4f& a_vertexC, float a_radius)
		{
			auto* shape = CreateEmptyTriangleShape(a_radius);
			shape->SetVertices(a_vertexA, a_vertexB, a_vertexC);
			return shape;
		}

		/**
		 * Sets the three vertices and the planes of both faces.
		 */
		void SetVertices(const hkVector4f& a_vertexA, const hkVector4f& a_vertexB, const hkVector4f& a_vertexC)
		{
			using func_t = decltype(&hknpTriangleShape::SetVertices);
			static REL::Relocation<func_t> func{ REL::RelocationID(1435439, 2256228) };  // VR: tested
			func(this, a_vertexA, a_vertexB, a_vertexC);
		}
	};
	static_assert(sizeof(hknpTriangleShape) == 0x50);
}
