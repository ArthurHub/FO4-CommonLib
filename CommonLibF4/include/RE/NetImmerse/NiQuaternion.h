#pragma once

namespace RE
{
	class NiMatrix3;
	class NiPoint3;

	class NiQuaternion
	{
	public:
		/**
		 * Sets this quaternion to the rotation a_rotate holds.
		 */
		void FromRotation(const NiMatrix3& a_rotate)
		{
			using func_t = decltype(&NiQuaternion::FromRotation);
			static REL::Relocation<func_t> func{ REL::RelocationID(616807, 2270246) };  // VR: tested
			return func(this, a_rotate);
		}

		/**
		 * Sets each of x, y, z, w whose size is within the engine's float epsilon to 0, as SaveBinary does before it
		 * writes. 1.10.163 and VR only: 1.10.984 and 1.11.x inline it into SaveBinary and keep a copy of the body
		 * without an Address Library ID, so a call there stops with the missing-ID box.
		 */
		void Snap()
		{
			using func_t = decltype(&NiQuaternion::Snap);
			static REL::Relocation<func_t> func{ REL::RelocationID(948403, 0) };  // VR: checked
			return func(this);
		}

		/**
		 * The spherical interpolation from a_from (a_t 0) to a_to (a_t 1), along the shorter arc.
		 */
		[[nodiscard]] static NiQuaternion Slerp(float a_t, const NiQuaternion& a_from, const NiQuaternion& a_to)
		{
			using func_t = decltype(&NiQuaternion::Slerp);
			static REL::Relocation<func_t> func{ REL::RelocationID(1338018, 2270238) };  // VR: tested
			return func(a_t, a_from, a_to);
		}

		/**
		 * The inverse of a unit quaternion: its conjugate (w, -x, -y, -z).
		 */
		[[nodiscard]] static NiQuaternion UnitInverse(const NiQuaternion& a_quat)
		{
			using func_t = decltype(&NiQuaternion::UnitInverse);
			static REL::Relocation<func_t> func{ REL::RelocationID(1310622, 2270240) };  // VR: tested
			return func(a_quat);
		}

		/**
		 * The logarithm of a unit quaternion: w 0 and the axis scaled by the half angle. Exp is its inverse.
		 */
		[[nodiscard]] static NiQuaternion Log(const NiQuaternion& a_quat)
		{
			using func_t = decltype(&NiQuaternion::Log);
			static REL::Relocation<func_t> func{ REL::RelocationID(1483822, 2270241) };  // VR: tested
			return func(a_quat);
		}

		/**
		 * The exponential of a quaternion whose w is 0: the unit quaternion Log made it from.
		 */
		[[nodiscard]] static NiQuaternion Exp(const NiQuaternion& a_quat)
		{
			using func_t = decltype(&NiQuaternion::Exp);
			static REL::Relocation<func_t> func{ REL::RelocationID(1223920, 2270818) };  // VR: tested
			return func(a_quat);
		}

		/**
		 * Sets this quaternion from angles in radians, in the engine's own convention: the product qz(-a_z) qy(a_y)
		 * qx(-a_x) of half-angle quaternions. It isn't the rotation of NiMatrix3::FromEulerAnglesXYZ's matrix.
		 */
		void FromEulerAnglesXYZ(float a_x, float a_y, float a_z)
		{
			using func_t = decltype(&NiQuaternion::FromEulerAnglesXYZ);
			static REL::Relocation<func_t> func{ REL::RelocationID(896501, 2270245) };  // VR: tested
			return func(this, a_x, a_y, a_z);
		}

		/**
		 * Sets this quaternion to the rotation of a_angle radians about a_axis, a unit vector.
		 */
		void FromAngleAxis(float a_angle, const NiPoint3& a_axis)
		{
			using func_t = decltype(&NiQuaternion::FromAngleAxis);
			static REL::Relocation<func_t> func{ REL::VariantID(965178, 2270239, 0x1C284B0) };  // VR: tested
			return func(this, a_angle, a_axis);
		}

		/**
		 * The rotation of this unit quaternion as an angle in radians and a unit axis; angle 0 and axis (1, 0, 0) when it
		 * is (almost) none.
		 */
		void ToAngleAxis(float& a_angle, NiPoint3& a_axis) const
		{
			using func_t = decltype(&NiQuaternion::ToAngleAxis);
			static REL::Relocation<func_t> func{ REL::RelocationID(1082915, 2270244) };  // VR: tested
			return func(this, a_angle, a_axis);
		}

		/**
		 * The control point between a_q0, a_q1 and a_q2 that Squad needs at a_q1 for a smooth curve through them.
		 */
		[[nodiscard]] static NiQuaternion Intermediate(const NiQuaternion& a_q0, const NiQuaternion& a_q1, const NiQuaternion& a_q2)
		{
			using func_t = decltype(&NiQuaternion::Intermediate);
			static REL::Relocation<func_t> func{ REL::RelocationID(419306, 2270242) };  // VR: tested
			return func(a_q0, a_q1, a_q2);
		}

		/**
		 * The spherical quadrangle interpolation from a_p (a_t 0) to a_q (a_t 1) with the control points a_a and a_b:
		 * Slerp(2t(1 - t), Slerp(t, p, q), Slerp(t, a, b)).
		 */
		[[nodiscard]] static NiQuaternion Squad(float a_t, const NiQuaternion& a_p, const NiQuaternion& a_a, const NiQuaternion& a_b, const NiQuaternion& a_q)
		{
			using func_t = decltype(&NiQuaternion::Squad);
			static REL::Relocation<func_t> func{ REL::VariantID(298567, 2270243, 0x1C288E0) };  // VR: tested
			return func(a_t, a_p, a_a, a_b, a_q);
		}

		// members
		float w;  // 00
		float x;  // 04
		float y;  // 08
		float z;  // 0C
	};
	static_assert(sizeof(NiQuaternion) == 0x10);
}
