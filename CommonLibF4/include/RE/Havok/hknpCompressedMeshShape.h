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
		std::uint64_t          unk60;  // 60
		hkArray<std::uint32_t> unk68;  // 68 - element type unproven
		std::uint32_t          unk78;  // 78
		hkArray<std::uint32_t> unk80;  // 80 - element type unproven
		std::uint32_t          unk90;  // 90
		std::uint32_t          unk94;  // 94
		std::uint64_t          unk98;  // 98
	};
	static_assert(offsetof(hknpCompressedMeshShape, unk68) == 0x68);
	static_assert(offsetof(hknpCompressedMeshShape, unk80) == 0x80);
	static_assert(sizeof(hknpCompressedMeshShape) == 0xA0);
}
