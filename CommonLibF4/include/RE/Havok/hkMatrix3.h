#pragma once

#include "RE/Havok/hkVector4.h"

namespace RE
{
	/**
	 * Three columns, each padded to four floats. The engine keeps other data in a column's w in places, as hknpBody does.
	 */
	class hkMatrix3f
	{
	public:
		hkMatrix3f() = default;
		hkMatrix3f(const hkVector4f& a_col0, const hkVector4f& a_col1, const hkVector4f& a_col2) :
			col{ a_col0, a_col1, a_col2 }
		{}

		[[nodiscard]] hkVector4f&       operator[](std::size_t a_column) noexcept { return col[a_column]; }
		[[nodiscard]] const hkVector4f& operator[](std::size_t a_column) const noexcept { return col[a_column]; }

		[[nodiscard]] bool operator==(const hkMatrix3f& a_rhs) const noexcept { return col[0] == a_rhs.col[0] && col[1] == a_rhs.col[1] && col[2] == a_rhs.col[2]; }

		/**
		 * The product as the engine's hkMatrix3f::setMul(this, a_rhs) gives it: applied to a vector, a_rhs comes first.
		 */
		[[nodiscard]] hkMatrix3f operator*(const hkMatrix3f& a_rhs) const noexcept
		{
			hkMatrix3f result;
			for (std::size_t i = 0; i < 3; ++i) {
				const auto& v = a_rhs.col[i];
				result.col[i] = {
					col[0].x * v.x + col[1].x * v.y + col[2].x * v.z,
					col[0].y * v.x + col[1].y * v.y + col[2].y * v.z,
					col[0].z * v.x + col[1].z * v.y + col[2].z * v.z,
					col[0].w * v.x + col[1].w * v.y + col[2].w * v.z
				};
			}
			return result;
		}

		[[nodiscard]] hkMatrix3f operator*(float a_scalar) const noexcept
		{
			hkMatrix3f result;
			for (std::size_t i = 0; i < 3; ++i) {
				result.col[i] = { col[i].x * a_scalar, col[i].y * a_scalar, col[i].z * a_scalar, col[i].w * a_scalar };
			}
			return result;
		}

		// members
		hkVector4f col[3];  // 00
	};
	static_assert(sizeof(hkMatrix3f) == 0x30);
	using hkMatrix3 = hkMatrix3f;

	class hkRotationf :
		public hkMatrix3f  // 00
	{
	public:
		using hkMatrix3f::hkMatrix3f;
	};
	static_assert(sizeof(hkRotationf) == 0x30);

	class hkQuaternionf
	{
	public:
		// members
		hkVector4f vec;  // 00 - x, y, z and the real part in w
	};
	static_assert(sizeof(hkQuaternionf) == 0x10);
	using hkQuaternion = hkQuaternionf;

	class hkQsTransformf
	{
	public:
		// members
		hkVector4f    translation;  // 00
		hkQuaternionf rotation;     // 10
		hkVector4f    scale;        // 20
	};
	static_assert(sizeof(hkQsTransformf) == 0x30);
	using hkQsTransform = hkQsTransformf;
}
