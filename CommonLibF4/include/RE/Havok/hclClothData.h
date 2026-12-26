#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hclAction;
	class hclBufferDefinition;
	class hclClothState;
	class hclOperator;
	class hclSimClothData;
	class hclTransformSetDefinition;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hclClothData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclClothData };
		static constexpr auto VTABLE{ VTABLE::hclClothData };

		enum class Platform : std::uint32_t
		{
			kInvalid = 0,
			kWin32 = 1,
			kX64 = 2,
			kMacppc = 4,
			kIos = 8,
			kMac386 = 16,
			kPs3 = 32,
			kXbox360 = 64,
			kWii = 128,
			kLrb = 256,
			kLinux = 512,
			kPsvita = 1024,
			kAndroid = 2048,
			kCtr = 4096,
			kWiiu = 8192,
			kPs4 = 16384,
			kXboxone = 32768
		};

		// members
		hkStringPtr                         name;                     // 10
		hkArray<hclSimClothData*>           simClothDatas;            // 18
		hkArray<hclBufferDefinition*>       bufferDefinitions;        // 28
		hkArray<hclTransformSetDefinition*> transformSetDefinitions;  // 38
		hkArray<hclOperator*>               operators;                // 48
		hkArray<hclClothState*>             clothStateDatas;          // 58
		hkArray<hclAction*>                 actions;                  // 68
		hkEnum<Platform, std::uint32_t>     targetPlatform;           // 78
	};
	static_assert(sizeof(hclClothData) == 0x80);
}
