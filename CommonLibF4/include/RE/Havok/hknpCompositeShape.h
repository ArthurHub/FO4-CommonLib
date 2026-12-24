#pragma once

#include "RE/Havok/hkMap.h"
#include "RE/Havok/hknpShape.h"

namespace RE
{
	/**
	 * The base of the shapes made of parts, which a shape key names.
	 */
	class __declspec(novtable) hknpCompositeShape :
		public hknpShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompositeShape };
		static constexpr auto VTABLE{ VTABLE::hknpCompositeShape };

		// members
		hknpSparseCompactMap<std::uint16_t> edgeWeldingMap;     // 30
		std::uint32_t                       shapeTagCodecInfo;  // 58
	};
	static_assert(offsetof(hknpCompositeShape, edgeWeldingMap) == 0x30);
	static_assert(sizeof(hknpCompositeShape) == 0x60);

	/**
	 * A hknpCompositeShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpHeightFieldShape :
		public hknpCompositeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpHeightFieldShape };
		static constexpr auto VTABLE{ VTABLE::hknpHeightFieldShape };

		// add
		virtual void GetQuadInfoAt();    // 1E - PDB: hknpCompressedHeightFieldShape::getQuadInfoAt(int,int,hkVector4f*,ushort*,uint*)
		virtual void GetCoarseMinMax();  // 1F - PDB: hknpHeightFieldShape::getCoarseMinMax(int,int,int,hkVector4f*,hkVector4f*)

		// members
		std::uint8_t unk60[0x90];  // 60
	};
	static_assert(sizeof(hknpHeightFieldShape) == 0xF0);

	/**
	 * A hknpHeightFieldShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpCompressedHeightFieldShape :
		public hknpHeightFieldShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpCompressedHeightFieldShape };
		static constexpr auto VTABLE{ VTABLE::hknpCompressedHeightFieldShape };

		// members
		std::uint8_t unkF0[0x30];  // F0
	};
	static_assert(sizeof(hknpCompressedHeightFieldShape) == 0x120);

	/**
	 * A hknpCompositeShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpExternMeshShape :
		public hknpCompositeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpExternMeshShape };
		static constexpr auto VTABLE{ VTABLE::hknpExternMeshShape };

		// members
		std::uint8_t unk60[0x10];  // 60
	};
	static_assert(sizeof(hknpExternMeshShape) == 0x70);

	/**
	 * A hknpCompositeShape of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpLodShape :
		public hknpCompositeShape  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpLodShape };
		static constexpr auto VTABLE{ VTABLE::hknpLodShape };

		// members
		std::uint8_t unk60[0xE0];  // 60
	};
	static_assert(sizeof(hknpLodShape) == 0x140);
}
