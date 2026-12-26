#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkReferencedObject;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbAssetBundle :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAssetBundle };
		static constexpr auto VTABLE{ VTABLE::hkbAssetBundle };

		enum class BundleType : std::int8_t
		{
			kAnimationBundle = 0
		};

		// members
		hkArray<hkReferencedObject*>    assets;  // 10
		hkStringPtr                     name;    // 20
		hkEnum<BundleType, std::int8_t> type;    // 28
	};
	static_assert(sizeof(hkbAssetBundle) == 0x30);
}
