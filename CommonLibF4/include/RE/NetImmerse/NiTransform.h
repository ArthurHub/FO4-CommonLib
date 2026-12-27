#pragma once

#include "RE/NetImmerse/NiMatrix3.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiQuaternion.h"

namespace RE
{
	/**
	 * A pose as the interpolators work it out. A part that has no value is -FLT_MAX: translate.x, rotate.w, scale.
	 */
	class NiQuatTransform
	{
	public:
		// members
		NiPoint3     translate;  // 00
		NiQuaternion rotate;     // 0C
		float        scale;      // 1C
	};
	static_assert(sizeof(NiQuatTransform) == 0x20);

	/**
	 * A rotation, a scale and a translation from a node's space to its parent's, or to the world.
	 * The engine stores the rotation transposed: each row of rotate is one of the node's axes. So rotate * point goes the
	 * other way, from the parent's space to the node's, while the operators of this class follow the engine's order.
	 */
	class NiTransform
	{
	public:
		/**
		 * Equal within NiFloatEqual's epsilon in every element, the rows' unused w included.
		 */
		[[nodiscard]] bool operator==(const NiTransform& a_rhs) const noexcept
		{
			return rotate == a_rhs.rotate && translate == a_rhs.translate && NiFloatEqual(scale, a_rhs.scale);
		}

		[[nodiscard]] bool operator!=(const NiTransform& a_rhs) const noexcept { return !operator==(a_rhs); }

		/**
		 * Composes as the engine's own operator does: parent.world * node.local is node.world.
		 */
		[[nodiscard]] NiTransform operator*(const NiTransform& a_rhs) const noexcept
		{
			NiTransform result;
			result.rotate = a_rhs.rotate * rotate;
			result.translate = operator*(a_rhs.translate);
			result.scale = scale * a_rhs.scale;
			return result;
		}

		/**
		 * A point of the node's space in the parent's space: node.world * localPoint is the point in the world.
		 */
		[[nodiscard]] NiPoint3 operator*(const NiPoint3& a_rhs) const noexcept
		{
			return translate + rotate.Transpose() * a_rhs * scale;
		}

		/**
		 * The transform back: parent.world.Invert() * node.world is node.local. The scale must not be 0.
		 */
		[[nodiscard]] NiTransform Invert() const noexcept
		{
			NiTransform result;
			result.rotate = rotate.Transpose();
			result.translate = rotate * -translate / scale;
			result.scale = 1.0F / scale;
			return result;
		}

		NiTransform& MakeInvert() noexcept
		{
			*this = Invert();
			return *this;
		}

		/**
		 * Whether the rotation rows are exactly the identity's (w included), the translation 0 and the scale 1.
		 */
		[[nodiscard]] bool IsIdentity() const
		{
			using func_t = decltype(&NiTransform::IsIdentity);
			static REL::Relocation<func_t> func{ REL::RelocationID(835466, 2269799) };  // VR: tested
			return func(this);
		}

		/**
		 * The point operator for a_count points: a_out[i] = translate + rotate.Transpose() * a_in[i] * scale. a_in
		 * and a_out must not overlap (each point is read again after its x is written).
		 */
		void TransformPoints(std::uint16_t a_count, const NiPoint3* a_in, NiPoint3* a_out) const
		{
			using func_t = decltype(&NiTransform::TransformPoints);
			static REL::Relocation<func_t> func{ REL::VariantID(649110, 2269800, 0x1C0F390) };  // VR: tested
			return func(this, a_count, a_in, a_out);
		}

		void MakeIdentity() noexcept
		{
			rotate.MakeIdentity();
			translate = NiPoint3{};
			scale = 1.0F;
		}

		// members
		NiMatrix3 rotate;         // 00
		NiPoint3  translate;      // 30
		float     scale{ 1.0F };  // 3C
	};
	static_assert(sizeof(NiTransform) == 0x40);
}
