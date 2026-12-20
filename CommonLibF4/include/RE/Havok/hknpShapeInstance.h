#pragma once

#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hknpShape.h"

// hknpShapeInstance — one child shape of a compound shape, placed by a transform
//
// Compound shapes (hknpDynamicCompoundShape and others) store their children as an array of
// these 0x80-byte records. The first 0x40 bytes hold the child's transform; Havok keeps
// flag bits in the w components of that transform, so change it with SetTransform rather
// than by writing the floats directly.

namespace RE
{
	class hkTransformf;

	struct alignas(0x10) hknpShapeInstance
	{
	public:
		static constexpr REL::ID SetTransformID{ 1387039 };  // FO4VR 0x1416E1840

		/// True when FO4VR's SetTransform starts with the expected code.
		[[nodiscard]] static bool VRCodeMatches()
		{
			static constexpr std::uint8_t code[]{ 0x48, 0x89, 0x5C, 0x24, 0x08, 0x48, 0x89, 0x6C };
			return REL::code_matches(SetTransformID.address(), code);
		}

		/// Sets the child transform and refreshes the flag bits kept in its w components.
		/// a_transform must be 16-byte aligned (the engine copies it with aligned SSE moves).
		void SetTransform(const hkTransformf& a_transform)
		{
			using func_t = void (*)(hknpShapeInstance*, const hkTransformf&);
			static REL::Relocation<func_t> func{ REL::RelocationID(1387039, 2257219) };  // VR: checked
			func(this, a_transform);
		}

		/**
		 * Makes this record Havok's empty instance: no shape, no turn, at the origin, at scale 1. Call it once on a new
		 * record, before the other functions: they read what is there.
		 */
		void Reset()
		{
			static constexpr std::uint32_t FLAGS = 0x3F000040;
			static constexpr float         IDENTITY[5][4]{ { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f } };
			std::memset(static_cast<void*>(this), 0, sizeof(*this));
			std::memcpy(static_cast<void*>(this), IDENTITY, sizeof(IDENTITY));
			std::memcpy(transform + 0x0C, &FLAGS, sizeof(FLAGS));
			std::memset(data + 0x18, 0xFF, 4);
		}

		/**
		 * Takes a reference on the shape, and gives back the one on the shape before. A record of your own needs a last
		 * SetShape(nullptr): a compound takes references of its own.
		 */
		void SetShape(const hknpShape* a_shape)
		{
			using func_t = void (*)(hknpShapeInstance*, const hknpShape*);
			static REL::Relocation<func_t> func{ REL::RelocationID(868770, 2257218) };  // VR: checked
			func(this, a_shape);
		}

		void SetScale(const hkVector4f& a_scale, hknpShape::ScaleMode a_mode = hknpShape::ScaleMode::kSurface)
		{
			using func_t = void (*)(hknpShapeInstance*, const hkVector4f&, hknpShape::ScaleMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(762205, 2257220) };  // VR: checked
			func(this, a_scale, a_mode);
		}

		// The w components of the transform and of the scale aren't numbers.
		[[nodiscard]] const hkTransformf& GetTransform() const noexcept { return reinterpret_cast<const hkTransformf&>(transform); }
		[[nodiscard]] const hkVector4f&   GetScale() const noexcept { return reinterpret_cast<const hkVector4f&>(data); }
		[[nodiscard]] const hknpShape*    GetShape() const noexcept { return *reinterpret_cast<const hknpShape* const*>(data + 0x10); }
		[[nodiscard]] std::uint16_t       GetShapeTag() const noexcept { return *reinterpret_cast<const std::uint16_t*>(data + 0x18); }

		/**
		 * True for a slot of a compound's array without a child. The rest of the record is meaningless then.
		 */
		[[nodiscard]] bool IsFree() const noexcept { return data[0x20] != std::byte{ 0 }; }

		// members
		std::byte transform[0x40];  // 00 - rotation columns and translation; w components hold flags
		std::byte data[0x40];       // 40 - scale, +0x50 counted shape, +0x58 shape tag, +0x5A destruction tag; in a free slot +0x5C is the next one's index and +0x60 is set
	};
	static_assert(sizeof(hknpShapeInstance) == 0x80);

	/// Index of an instance inside its compound shape (Havok's hknpShapeInstanceId).
	using hknpShapeInstanceId = std::int16_t;
}
