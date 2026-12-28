#pragma once

#include "RE/NetImmerse/NiPoint.h"

// hkVector4f — 16-byte aligned 4-component vector (Havok's SIMD vector type)
//
// Used throughout the Havok 2014 physics engine for positions, velocities,
// normals, impulses, and quaternions. Always 16-byte aligned for SSE.
//
// Coordinate space:
//   Havok uses a different scale than Bethesda game units.
//   1 Havok unit is 69.99125 game units.
//   Convert with NI_TO_HK and HK_TO_NI of RE/Bethesda/BSHavok.h.
//
// The w component:
//   - For positions: usually 0 or contains encoded data (ignore)
//   - For quaternions: w is the scalar part {x,y,z,w}
//   - For velocities/impulses: should be 0
//
// Interop with NiPoint3:
//   hkVector4f v(niPoint);     // implicit conversion from NiPoint3
//   NiPoint3 p = (NiPoint3)v;  // explicit cast back (drops w)

typedef float hkReal;
namespace RE
{
	class hkMatrix3f;
	class hkQsTransformf;
	class hkQuaternionf;
	class hkTransformf;

	/// hkVector4f — 16-byte aligned SIMD vector.
	///
	/// Memory layout: 16 bytes, 16-byte aligned.
	/// {x, y, z, w} — w is typically 0 for directions/positions, or the
	/// quaternion scalar part for orientations.
	class hkVector4f
	{
	public:
		__declspec(align(16)) hkReal x;
		hkReal y;
		hkReal z;
		hkReal w;

		/// Default constructor — zero vector.
		hkVector4f()
		{
			x = 0;
			y = 0;
			z = 0;
			w = 0;
		};

		/// Construct from NiPoint3 (game-space point, w = 0).
		/// Note: does NOT apply Havok scale — caller must scale if needed.
		hkVector4f(NiPoint3 p)
		{
			x = p.x;
			y = p.y;
			z = p.z;
			w = 0.0f;
		}

		/// Construct from individual components.
		hkVector4f(float _x, float _y, float _z, float _w = 0.0f)
		{
			x = _x;
			y = _y;
			z = _z;
			w = _w;
		}

		[[nodiscard]] hkReal& operator[](std::size_t a_pos) noexcept
		{
			assert(a_pos < 4);
			return std::addressof(x)[a_pos];
		}

		[[nodiscard]] const hkReal& operator[](std::size_t a_pos) const noexcept
		{
			assert(a_pos < 4);
			return std::addressof(x)[a_pos];
		}

		/**
		 * Equal within NiFloatEqual's epsilon, w included. A NiPoint3 compares without w.
		 */
		[[nodiscard]] bool operator==(const hkVector4f& a_rhs) const noexcept
		{
			return NiFloatEqual(x, a_rhs.x) && NiFloatEqual(y, a_rhs.y) && NiFloatEqual(z, a_rhs.z) && NiFloatEqual(w, a_rhs.w);
		}
		[[nodiscard]] bool operator==(const NiPoint3& a_rhs) const noexcept { return NiFloatEqual(x, a_rhs.x) && NiFloatEqual(y, a_rhs.y) && NiFloatEqual(z, a_rhs.z); }

		// By x, then y, z and w, exactly: an order to sort by.
		[[nodiscard]] bool operator<(const hkVector4f& a_rhs) const noexcept { return std::tie(x, y, z, w) < std::tie(a_rhs.x, a_rhs.y, a_rhs.z, a_rhs.w); }
		[[nodiscard]] bool operator>(const hkVector4f& a_rhs) const noexcept { return a_rhs < *this; }

		hkVector4f& operator=(const hkVector4f& v)
		{
			this->x = v.x;
			this->y = v.y;
			this->z = v.z;
			this->w = v.w;
			return *this;
		}
		hkVector4f operator+(const hkVector4f& v)
		{
			return hkVector4f(x + v.x, y + v.y, z + v.z);
		}
		hkVector4f& operator+=(const hkVector4f& v)
		{
			this->x += v.x;
			this->y += v.y;
			this->z += v.z;
			this->w += v.w;
			return *this;
		}
		hkVector4f operator-(const hkVector4f& v)
		{
			return hkVector4f(x - v.x, y - v.y, z - v.z);
		}
		hkVector4f operator-()
		{
			return hkVector4f(x * -1.0f, y * -1.0f, z * -1.0f);
		}
		hkVector4f& operator-=(const hkVector4f& v)
		{
			this->x -= v.x;
			this->y -= v.y;
			this->z -= v.z;
			this->w -= v.w;
			return *this;
		}
		hkVector4f operator*(float a)
		{
			return hkVector4f(x * a, y * a, z * a, w * a);
		}
		hkVector4f& operator*=(float a)
		{
			this->x *= a;
			this->y *= a;
			this->z *= a;
			this->w *= a;
			return *this;
		}
		hkVector4f operator*(const hkVector4f& v)
		{
			return hkVector4f(x * v.x, y * v.y, z * v.z, w * v.w);
		}
		hkVector4f& operator*=(const hkVector4f& v)
		{
			this->x *= v.x;
			this->y *= v.y;
			this->z *= v.z;
			this->w *= v.w;
			return *this;
		}
		hkVector4f operator/(float a)
		{
			return hkVector4f(x / a, y / a, z / a);
		}
		hkVector4f& operator/=(float a)
		{
			this->x /= a;
			this->y /= a;
			this->z /= a;
			this->w /= a;
			return *this;
		}
		hkVector4f operator/(const hkVector4f& v)
		{
			return hkVector4f(x / v.x, y / v.y, z / v.z, w / v.w);
		}
		hkVector4f& operator/=(const hkVector4f& v)
		{
			this->x /= v.x;
			this->y /= v.y;
			this->z /= v.z;
			this->w /= v.w;
			return *this;
		}

		/// 3D vector length (ignores w).
		float Length()
		{
			return sqrt(x * x + y * y + z * z);
		}

		/// Normalize in-place (3D, ignores w). Returns zero vector if length is 0.
		hkVector4f& Normalize()
		{
			float l = Length();
			if (l == 0) {
				this->x = 0;
				this->y = 0;
				this->z = 0;
				return *this;
			}
			this->x /= l;
			this->y /= l;
			this->z /= l;
			return *this;
		}

		/// Return a normalized copy (3D, ignores w).
		hkVector4f GetNormalized()
		{
			hkVector4f norm = *this;
			norm.Normalize();
			return norm;
		}

		/// 3D dot product (ignores w).
		float Dot(const hkVector4f& v)
		{
			return this->x * v.x + this->y * v.y + this->z * v.z;
		}

		/// 3D cross product (ignores w, result w = 0).
		hkVector4f Cross(const hkVector4f& v)
		{
			return hkVector4f(
				y * v.z - z * v.y,
				z * v.x - x * v.z,
				x * v.y - y * v.x,
				0.0f);
		}

		/// 3D distance to another point.
		float DistanceTo(const hkVector4f& v)
		{
			return (*this - v).Length();
		}

		/// Implicit conversion to NiPoint3 (drops w component).
		operator NiPoint3()
		{
			return NiPoint3(x, y, z);
		}

		// The engine's own: a_vector turned (Dir) or turned and moved (Pos), into this; Inverse undoes the turn or move.
		// A hkQsTransformf scales too. w is left as the computation leaves it.
		void SetRotatedDir(const hkMatrix3f& a_rotation, const hkVector4f& a_vector)
		{
			using func_t = void (*)(hkVector4f*, const hkMatrix3f&, const hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(293659, 2257143) };  // VR: tested
			return func(this, a_rotation, a_vector);
		}

		void SetRotatedInverseDir(const hkMatrix3f& a_rotation, const hkVector4f& a_vector)
		{
			using func_t = void (*)(hkVector4f*, const hkMatrix3f&, const hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(466371, 2257144) };  // VR: tested
			return func(this, a_rotation, a_vector);
		}

		void SetRotatedDir(const hkQuaternionf& a_rotation, const hkVector4f& a_vector)
		{
			using func_t = void (*)(hkVector4f*, const hkQuaternionf&, const hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1157662, 2257147) };  // VR: tested
			return func(this, a_rotation, a_vector);
		}

		void SetRotatedInverseDir(const hkQuaternionf& a_rotation, const hkVector4f& a_vector)
		{
			using func_t = void (*)(hkVector4f*, const hkQuaternionf&, const hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1503515, 2257148) };  // VR: verified
			return func(this, a_rotation, a_vector);
		}

		void SetTransformedPos(const hkTransformf& a_transform, const hkVector4f& a_position)
		{
			using func_t = void (*)(hkVector4f*, const hkTransformf&, const hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1517105, 2257145) };  // VR: tested
			return func(this, a_transform, a_position);
		}

		void SetTransformedInversePos(const hkTransformf& a_transform, const hkVector4f& a_position)
		{
			using func_t = void (*)(hkVector4f*, const hkTransformf&, const hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(107454, 2257146) };  // VR: tested
			return func(this, a_transform, a_position);
		}

		void SetTransformedPos(const hkQsTransformf& a_transform, const hkVector4f& a_position)
		{
			using func_t = void (*)(hkVector4f*, const hkQsTransformf&, const hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(266448, 2257149) };  // VR: tested
			return func(this, a_transform, a_position);
		}

		void SetTransformedInversePos(const hkQsTransformf& a_transform, const hkVector4f& a_position)
		{
			using func_t = void (*)(hkVector4f*, const hkQsTransformf&, const hkVector4f&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1050604, 2257150) };  // VR: tested
			return func(this, a_transform, a_position);
		}
	};
	static_assert(sizeof(hkVector4f) == 0x10);
};
