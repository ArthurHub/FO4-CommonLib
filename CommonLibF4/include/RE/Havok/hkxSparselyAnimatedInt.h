#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxSparselyAnimatedInt :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxSparselyAnimatedInt };
		static constexpr auto VTABLE{ VTABLE::hkxSparselyAnimatedInt };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkxSparselyAnimatedInt) == 0x30);

	/**
	 * A hkxSparselyAnimatedInt of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkxSparselyAnimatedEnum :
		public hkxSparselyAnimatedInt  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxSparselyAnimatedEnum };
		static constexpr auto VTABLE{ VTABLE::hkxSparselyAnimatedEnum };

		// members
		std::uint8_t unk30[0x8];  // 30
	};
	static_assert(sizeof(hkxSparselyAnimatedEnum) == 0x38);
}
