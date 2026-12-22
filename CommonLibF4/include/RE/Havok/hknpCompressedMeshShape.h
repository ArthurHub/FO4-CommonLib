#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hknpCompositeShape.h"

namespace RE
{
	/**
	 * A compressed triangle mesh, the shape of most static world geometry (hknpShapeType::Enum::kCompressedMesh). Made from
	 * a hknpCompressedMeshShapeCinfo while a mesh loads; its members past the composite base are not named yet.
	 */
	class __declspec(novtable) hknpCompressedMeshShape :
		public hknpCompositeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompressedMeshShape };
		static constexpr auto VTABLE{ VTABLE::hknpCompressedMeshShape };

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
