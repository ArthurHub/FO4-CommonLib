#pragma once

#include "RE/Havok/hkHandle.h"
#include "RE/Havok/hkMatrix3.h"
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
		// RETYPED: was REL::ID, which has no 1.10.984 or 1.11.x ID and stopped those games with the missing-ID box.
		static constexpr REL::RelocationID SetTransformID{ 1387039, 2257219 };  // FO4VR 0x1416E1840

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
			static REL::Relocation<func_t> func{ REL::RelocationID(1387039, 2257219) };  // VR: tested
			func(this, a_transform);
		}

		/**
		 * Makes this record Havok's empty instance: no shape, no turn, at the origin, at scale 1. Call it once on a new
		 * record, before the other functions: they read what is there.
		 */
		void Reset()
		{
			*this = {};
			rotation = { { 1.0f, 0.0f, 0.0f, std::bit_cast<float>(0x3F000040) }, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 1.0f } };
			translation = { 0.0f, 0.0f, 0.0f, 1.0f };
			scale = { 1.0f, 1.0f, 1.0f, 1.0f };
			shapeTag = 0xFFFF;
			destructionTag = 0xFFFF;
		}

		/**
		 * Takes a reference on the shape, and gives back the one on the shape before. A record of your own needs a last
		 * SetShape(nullptr): a compound takes references of its own.
		 */
		void SetShape(const hknpShape* a_shape)
		{
			using func_t = void (*)(hknpShapeInstance*, const hknpShape*);
			static REL::Relocation<func_t> func{ REL::RelocationID(868770, 2257218) };  // VR: tested
			func(this, a_shape);
		}

		void SetScale(const hkVector4f& a_scale, hknpShape::ScaleMode a_mode = hknpShape::ScaleMode::kSurface)
		{
			using func_t = void (*)(hknpShapeInstance*, const hkVector4f&, hknpShape::ScaleMode);
			static REL::Relocation<func_t> func{ REL::RelocationID(762205, 2257220) };  // VR: tested
			func(this, a_scale, a_mode);
		}

		[[nodiscard]] const hkTransformf& GetTransform() const noexcept { return reinterpret_cast<const hkTransformf&>(rotation); }
		[[nodiscard]] const hkVector4f&   GetScale() const noexcept { return scale; }
		[[nodiscard]] const hknpShape*    GetShape() const noexcept { return shape; }
		[[nodiscard]] std::uint16_t       GetShapeTag() const noexcept { return shapeTag; }

		/**
		 * True for a slot of a compound's array without a child. The rest of the record is meaningless then.
		 */
		[[nodiscard]] bool IsFree() const noexcept { return padding[4] != 0; }

		// members
		// The w components of the rotation, the translation and the scale hold flags: change the three with the functions.
		// SPLIT: transform[0x40] is rotation and translation, data[0x40] is scale and what follows. Read them with GetTransform,
		// GetScale, GetShape and GetShapeTag.
		hkRotationf      rotation;        // 00
		hkVector4f       translation;     // 30
		hkVector4f       scale;           // 40
		const hknpShape* shape;           // 50 - counted
		std::uint16_t    shapeTag;        // 58
		std::uint16_t    destructionTag;  // 5A
		std::uint8_t     padding[30];     // 5C - in a free slot the next one's index, and a set byte at +60
	};
	static_assert(sizeof(hknpShapeInstance) == 0x80);

	/// Index of an instance inside its compound shape (Havok's hknpShapeInstanceId).
	struct hknpShapeInstanceIdDiscriminant;

	// RETYPED: was std::int16_t. Write { index } to make one, and read its value.
	struct hknpShapeInstanceId :
		public hkHandle<std::int16_t, 0x7FFF, hknpShapeInstanceIdDiscriminant>
	{
	public:
	};
	static_assert(sizeof(hknpShapeInstanceId) == 0x2);
}
