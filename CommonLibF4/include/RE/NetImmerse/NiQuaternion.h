#pragma once

namespace RE
{
	class NiMatrix3;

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

		// members
		float w;  // 00
		float x;  // 04
		float y;  // 08
		float z;  // 0C
	};
	static_assert(sizeof(NiQuaternion) == 0x10);
}
