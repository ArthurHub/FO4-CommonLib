#pragma once

#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class alignas(0x10) NiMatrix3
	{
	public:
		static const NiMatrix3 ZERO;
		static const NiMatrix3 IDENTITY;

		NiMatrix3() noexcept = default;
		NiMatrix3(const NiPoint4& a_point0, const NiPoint4& a_point1, const NiPoint4& a_point2) noexcept;
		NiMatrix3(
			float a_x0, float a_y0, float a_z0, float a_w0,
			float a_x1, float a_y1, float a_z1, float a_w1,
			float a_x2, float a_y2, float a_z2, float a_w2) noexcept;

		NiPoint4&       operator[](std::size_t a_pos) noexcept;
		const NiPoint4& operator[](std::size_t a_pos) const noexcept;
		bool            operator==(const NiMatrix3& a_rhs) const noexcept;
		bool            operator!=(const NiMatrix3& a_rhs) const noexcept;

		NiMatrix3 operator*(const NiMatrix3& a_rhs) const noexcept;
		NiMatrix3 operator*(float a_scalar) const noexcept;
		NiPoint3  operator*(const NiPoint3& a_rhs) const noexcept;

		void      MakeIdentity() noexcept;
		NiMatrix3 Transpose() const noexcept;

		bool ToEulerAnglesXYZ(NiPoint3& a_point) const;
		bool ToEulerAnglesXYZ(float& a_x, float& a_y, float& a_z) const;
		bool ToEulerAnglesXZY(float& a_x, float& a_z, float& a_y) const;
		bool ToEulerAnglesYXZ(float& a_y, float& a_x, float& a_z) const;
		bool ToEulerAnglesYZX(float& a_y, float& a_z, float& a_x) const;
		bool ToEulerAnglesZYX(float& a_z, float& a_y, float& a_x) const;
		bool ToEulerAnglesZXY(float& a_z, float& a_y, float& a_x) const;

		void FromEulerAnglesXYZ(const NiPoint3& a_point);
		void FromEulerAnglesXYZ(float a_x, float a_y, float a_z);
		void FromEulerAnglesXZY(float a_x, float a_z, float a_y);
		void FromEulerAnglesYXZ(float a_y, float a_x, float a_z);
		void FromEulerAnglesYZX(float a_y, float a_z, float a_x);
		void FromEulerAnglesZYX(float a_z, float a_y, float a_x);
		void FromEulerAnglesZXY(float a_z, float a_x, float a_y);

		/**
		 * The determinant of the 3x3 part (the rows' w is not read), as the game's Inverse works it out.
		 */
		[[nodiscard]] float Determinant() const noexcept
		{
			return entry[0].x * (entry[1].y * entry[2].z - entry[1].z * entry[2].y) +
			       entry[0].y * (entry[1].z * entry[2].x - entry[1].x * entry[2].z) +
			       entry[0].z * (entry[1].x * entry[2].y - entry[1].y * entry[2].x);
		}

		/**
		 * Writes the inverse into a_inverse (the rows' w set to 0). False, and a_inverse holds the adjugate, when the
		 * determinant is too close to 0.
		 */
		bool Inverse(NiMatrix3& a_inverse) const
		{
			using func_t = decltype(&NiMatrix3::Inverse);
			static REL::Relocation<func_t> func{ REL::RelocationID(549485, 2195582) };  // VR: tested
			return func(this, a_inverse);
		}

		/**
		 * a_rhs * Transpose(): element [i][j] is the dot product of a_rhs's row i with this matrix's row j.
		 */
		[[nodiscard]] NiMatrix3 TransposeTimes(const NiMatrix3& a_rhs) const
		{
			using func_t = decltype(&NiMatrix3::TransposeTimes);
			static REL::Relocation<func_t> func{ REL::RelocationID(716725, 2269818) };  // VR: tested
			return func(this, a_rhs);
		}

		/**
		 * a_out[i] = a_rotate.Transpose() * a_in[i] + a_translate for a_count points: NiTransform's point operator
		 * without the scale. a_in and a_out may be the same array.
		 */
		static void TransformVertices(const NiMatrix3& a_rotate, const NiPoint3& a_translate, std::uint32_t a_count, const NiPoint3* a_in, NiPoint3* a_out)
		{
			using func_t = decltype(&NiMatrix3::TransformVertices);
			static REL::Relocation<func_t> func{ REL::RelocationID(689123, 2269819) };  // VR: tested
			return func(a_rotate, a_translate, a_count, a_in, a_out);
		}

		/**
		 * The rotation this matrix holds as an angle in radians and a unit axis (a_x, a_y, a_z).
		 */
		void ExtractAngleAndAxis(float& a_angle, float& a_x, float& a_y, float& a_z) const
		{
			using func_t = decltype(&NiMatrix3::ExtractAngleAndAxis);
			static REL::Relocation<func_t> func{ REL::RelocationID(514430, 2269805) };  // VR: tested
			return func(this, a_angle, a_x, a_y, a_z);
		}

		/**
		 * ToEulerAnglesXYZ with the C library's asin and atan2 in place of the engine's fast ones: a_angles gets
		 * (x, y, z) in radians. True at the gimbal lock too (|y| = pi/2): the engine's test excludes only |y| > pi/2,
		 * which its clamped asin never gives, so its false branch (z 0) isn't reached. SlowToEulerAngleZXY's includes the ends.
		 */
		bool SlowToEulerAngleXYZ(NiPoint3& a_angles) const
		{
			using func_t = decltype(&NiMatrix3::SlowToEulerAngleXYZ);
			static REL::Relocation<func_t> func{ REL::VariantID(1202538, 2269811, 0x1C0FFD0) };  // VR: checked
			return func(this, a_angles);
		}

		/**
		 * ToEulerAnglesZXY with the C library's asin and atan2: a_angles gets (x, y, z) in radians, x from row 1's z.
		 * False at the gimbal lock (|x| = pi/2), where y is 0.
		 */
		bool SlowToEulerAngleZXY(NiPoint3& a_angles) const
		{
			using func_t = decltype(&NiMatrix3::SlowToEulerAngleZXY);
			static REL::Relocation<func_t> func{ REL::VariantID(1454738, 2269812, 0x1C100C0) };  // VR: checked
			return func(this, a_angles);
		}

		/**
		 * TransformVertices for a_count vertices and their normals at once: a_outVertices[i] = a_rotate.Transpose() *
		 * a_inVertices[i] + a_translate, a_outNormals[i] = a_rotate.Transpose() * a_inNormals[i].
		 */
		static void TransformVerticesAndNormals(const NiMatrix3& a_rotate, const NiPoint3& a_translate, std::uint32_t a_count, const NiPoint3* a_inVertices, NiPoint3* a_outVertices, const NiPoint3* a_inNormals, NiPoint3* a_outNormals)
		{
			using func_t = decltype(&NiMatrix3::TransformVerticesAndNormals);
			static REL::Relocation<func_t> func{ REL::VariantID(1072478, 2269821, 0x1C118D0) };  // VR: checked
			return func(a_rotate, a_translate, a_count, a_inVertices, a_outVertices, a_inNormals, a_outNormals);
		}

		/**
		 * Tridiagonalizes this symmetric matrix in place by one Householder reflection: this becomes Q (Q^T A Q is
		 * tridiagonal), a_diagonal[3] and a_subdiagonal[2] get T's. True when it reflected, false when A[0][2] was ~0 (Q = I).
		 */
		bool Tridiagonal(float* a_diagonal, float* a_subdiagonal)
		{
			using func_t = decltype(&NiMatrix3::Tridiagonal);
			static REL::Relocation<func_t> func{ REL::RelocationID(789966, 2269828) };  // VR: checked
			return func(this, a_diagonal, a_subdiagonal);
		}

		/**
		 * Tridiagonal on a copy of this symmetric matrix: a_diagonal[3] gets T's diagonal and a_axes[3] Q's columns,
		 * the last one negated after a reflection so the axes are a rotation. It does no further iteration.
		 */
		void EigenSolveSymmetric(float* a_diagonal, NiPoint3* a_axes) const
		{
			using func_t = decltype(&NiMatrix3::EigenSolveSymmetric);
			static REL::Relocation<func_t> func{ REL::RelocationID(793017, 2269823) };  // VR: checked
			return func(this, a_diagonal, a_axes);
		}

		// members
		NiPoint4 entry[3];  // 00
	};
	static_assert(sizeof(NiMatrix3) == 0x30);
}

template <>
struct std::formatter<RE::NiMatrix3>
{
	template <class ParseContext>
	constexpr auto parse(ParseContext& a_ctx)
	{
		return a_ctx.begin();
	}

	template <class FormatContext>
	constexpr auto format(const RE::NiMatrix3& a_matrix, FormatContext& a_ctx) const
	{
		return format_to(a_ctx.out(), "[{}, {}, {}]", a_matrix[0], a_matrix[1], a_matrix[2]);
	}
};

#ifdef FMT_VERSION
template <>
struct fmt::formatter<RE::NiMatrix3>
{
	template <class ParseContext>
	constexpr auto parse(ParseContext& a_ctx)
	{
		return a_ctx.begin();
	}

	template <class FormatContext>
	constexpr auto format(const RE::NiMatrix3& a_matrix, FormatContext& a_ctx) const
	{
		return fmt::format_to(a_ctx.out(), "[{}, {}, {}]", a_matrix[0], a_matrix[1], a_matrix[2]);
	}
};
#endif
