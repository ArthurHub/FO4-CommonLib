#pragma once

#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	// A plane: the points p with normal.Dot(p) equal to constant.
	class NiPlane
	{
	public:
		NiPlane() noexcept = default;

		NiPlane(const NiPoint3& a_normal, float a_constant) noexcept :
			normal(a_normal), constant(a_constant)
		{}

		// The plane through a_point.
		NiPlane(const NiPoint3& a_normal, const NiPoint3& a_point) noexcept :
			normal(a_normal), constant(a_normal.Dot(a_point))
		{}

		// How far a_point is in front of the plane, negative behind it.
		[[nodiscard]] float Distance(const NiPoint3& a_point) const noexcept { return normal.Dot(a_point) - constant; }

		// members
		NiPoint3 normal;            // 00
		float    constant{ 0.0F };  // 0C
	};
	static_assert(sizeof(NiPlane) == 0x10);
}
