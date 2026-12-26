#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkxEnum;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkxSparselyAnimatedInt :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxSparselyAnimatedInt };
		static constexpr auto VTABLE{ VTABLE::hkxSparselyAnimatedInt };

		// members
		hkArray<std::int32_t> ints;   // 10
		hkArray<float>        times;  // 20
	};
	static_assert(sizeof(hkxSparselyAnimatedInt) == 0x30);

	/**
	 * A hkxSparselyAnimatedInt of the engine's.
	 */
	class __declspec(novtable) hkxSparselyAnimatedEnum :
		public hkxSparselyAnimatedInt  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkxSparselyAnimatedEnum };
		static constexpr auto VTABLE{ VTABLE::hkxSparselyAnimatedEnum };

		// members
		hkRefPtr<hkxEnum> enum_;  // 30
	};
	static_assert(sizeof(hkxSparselyAnimatedEnum) == 0x38);
}
