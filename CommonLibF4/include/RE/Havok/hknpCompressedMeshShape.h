#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBitField.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hknpCompositeShape.h"
#include "RE/Havok/hknpCompressedMeshShapeData.h"

namespace RE
{
	struct hknpCompressedMeshShapeData;

	/**
	 * A compressed triangle mesh, the shape of most static world geometry (hknpShapeType::Enum::kCompressedMesh). Made from
	 * a hknpCompressedMeshShapeCinfo while a mesh loads.
	 */
	class __declspec(novtable) hknpCompressedMeshShape :
		public hknpCompositeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompressedMeshShape };
		static constexpr auto VTABLE{ VTABLE::hknpCompressedMeshShape };

		[[nodiscard]] const hknpCompressedMeshShapeData* GetData() const noexcept { return REL::RelocateMember<const hknpCompressedMeshShapeData* const>(this, 0x60); }

		/**
		 * The shape key of a triangle: what hknpShapeKeyMask takes and hits give. a_second is the second triangle of the primitive.
		 */
		[[nodiscard]] std::uint32_t GetShapeKey(std::uint32_t a_section, std::uint32_t a_primitive, bool a_second) const noexcept
		{
			const auto index = a_section << 8 | a_primitive << 1 | static_cast<std::uint32_t>(a_second);
			return ((index + 1) << (32 - numShapeKeyBits)) - 1;
		}

		// members
		hkRefPtr<hknpCompressedMeshShapeData> data;                // 60
		hkBitField                            quadIsFlat;          // 68
		hkBitField                            triangleIsInterior;  // 80
		std::int32_t                          numTriangles;        // 98
		std::int32_t                          numConvexShapes;     // 9C
	};
	static_assert(offsetof(hknpCompressedMeshShape, quadIsFlat) == 0x68);
	static_assert(offsetof(hknpCompressedMeshShape, triangleIsInterior) == 0x80);
	static_assert(sizeof(hknpCompressedMeshShape) == 0xA0);

	namespace hknpCompressedMeshShapeInternals
	{
		/**
		 * What the queries of a compressed mesh have in common. Its fields are not mapped.
		 */
		class alignas(16) __declspec(novtable) BaseUnaryQuery
		{
		public:
			static constexpr auto RTTI{ RTTI::hknpCompressedMeshShapeInternals__BaseUnaryQuery };

			// members
			std::uint8_t unk00[0xA0];  // 00
		};
		static_assert(sizeof(BaseUnaryQuery) == 0xA0);
	}
}
