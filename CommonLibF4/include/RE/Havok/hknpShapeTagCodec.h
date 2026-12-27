#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped (0x18 by its sized delete on all four runtimes).
	 */
	class __declspec(novtable) hknpShapeTagCodec :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpShapeTagCodec };
		static constexpr auto VTABLE{ VTABLE::hknpShapeTagCodec };

		enum class Type : std::uint8_t
		{
			kNull = 0,
			kMaterialPalette = 1,
			kUfm = 2,
			kUser = 3
		};

		// add
		virtual void overrideInitialFilterData() const;  // 04 - PDB: hknpShapeTagCodec::overrideInitialFilterData(hknpCollisionQueryType::Enum,hknpBody const *,hknpShape const *,hknpQueryFilterData *)const
		virtual void Decode();                           // 05 - PDB: hknpBSShapeCodec::decode(ushort,hknpCollisionQueryType::Enum,hknpBody*,hknpShape*,hknpShape*,uint,hknpShape*,hknpQueryFilterData*)

		// members
		hkEnum<Type, std::uint8_t> type;  // 10
	};
	static_assert(sizeof(hknpShapeTagCodec) == 0x18);

	/**
	 * A hknpShapeTagCodec of the engine's. It adds no fields to hknpShapeTagCodec.
	 */
	class __declspec(novtable) hknpNullShapeTagCodec :
		public hknpShapeTagCodec  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpNullShapeTagCodec };
		static constexpr auto VTABLE{ VTABLE::hknpNullShapeTagCodec };
	};
	static_assert(sizeof(hknpNullShapeTagCodec) == 0x18);
}
