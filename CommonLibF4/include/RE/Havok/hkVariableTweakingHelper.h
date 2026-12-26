#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	struct hkVariableTweakingHelper
	{
	public:
		struct BoolVariableInfo
		{
		public:
			// members
			hkStringPtr name;     // 00
			hkBool      value;    // 08
			hkBool      tweakOn;  // 09
		};
		static_assert(sizeof(BoolVariableInfo) == 0x10);

		struct IntVariableInfo
		{
		public:
			// members
			hkStringPtr  name;     // 00
			std::int32_t value;    // 08
			hkBool       tweakOn;  // 0C
		};
		static_assert(sizeof(IntVariableInfo) == 0x10);

		struct RealVariableInfo
		{
		public:
			// members
			hkStringPtr name;     // 00
			float       value;    // 08
			hkBool      tweakOn;  // 0C
		};
		static_assert(sizeof(RealVariableInfo) == 0x10);

		struct Vector4VariableInfo
		{
		public:
			// members
			hkStringPtr name;     // 00
			float       x;        // 08
			float       y;        // 0C
			float       z;        // 10
			float       w;        // 14
			hkBool      tweakOn;  // 18
		};
		static_assert(sizeof(Vector4VariableInfo) == 0x20);

		// members
		hkArray<BoolVariableInfo>    boolVariableInfo;     // 00
		hkArray<IntVariableInfo>     intVariableInfo;      // 10
		hkArray<RealVariableInfo>    realVariableInfo;     // 20
		hkArray<Vector4VariableInfo> vector4VariableInfo;  // 30
		void*                        behavior;             // 40
		hkArray<std::byte>           boolIndices;          // 48 - of what is not reflected
		hkArray<std::byte>           intIndices;           // 58 - of what is not reflected
		hkArray<std::byte>           realIndices;          // 68 - of what is not reflected
		hkArray<std::byte>           vector4Indices;       // 78 - of what is not reflected
	};
	static_assert(sizeof(hkVariableTweakingHelper) == 0x88);
}
