#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hknpShapeTagCodec :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpShapeTagCodec };
		static constexpr auto VTABLE{ VTABLE::hknpShapeTagCodec };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
	};
	static_assert(sizeof(hknpShapeTagCodec) == 0x10);

	/**
	 * A hknpShapeTagCodec of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hknpNullShapeTagCodec :
		public hknpShapeTagCodec  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpNullShapeTagCodec };
		static constexpr auto VTABLE{ VTABLE::hknpNullShapeTagCodec };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hknpNullShapeTagCodec) == 0x18);
}
