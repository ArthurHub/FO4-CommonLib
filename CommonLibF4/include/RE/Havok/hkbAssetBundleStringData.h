#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	struct hkbAssetBundleStringData
	{
	public:
		// members
		hkStringPtr          bundleName;  // 00
		hkArray<hkStringPtr> assetNames;  // 08
	};
	static_assert(sizeof(hkbAssetBundleStringData) == 0x18);
}
