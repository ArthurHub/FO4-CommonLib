#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMatrix3.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"
#include "RE/Havok/hkbNode.h"

namespace RE
{
	class hkReferencedObject;
	class hkbBoneIndexArray;
	class hkbBoneWeightArray;
	class hkbCustomIdSelector;
	class hkbGenerator;
	class hkbModifier;
	struct hkbCustomTestGeneratorNestedTypesBase;

	/**
	 * A hkbGenerator of the engine's.
	 */
	class __declspec(novtable) hkbReferencePoseGenerator :
		public hkbGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbReferencePoseGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbReferencePoseGenerator };

		// members
		void* skeleton;  // 88
	};
	static_assert(sizeof(hkbReferencePoseGenerator) == 0x90);

	/**
	 * A hkbReferencePoseGenerator of the engine's.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorHiddenTypes :
		public hkbReferencePoseGenerator  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorHiddenTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorHiddenTypes };

		// members
		hkBool inheritedHiddenMember;           // 90
		hkBool protectedInheritedHiddenMember;  // 91
		hkBool privateInheritedHiddenMember;    // 92
	};
	static_assert(sizeof(hkbCustomTestGeneratorHiddenTypes) == 0x98);

	/**
	 * A hkbCustomTestGeneratorHiddenTypes of the engine's.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorSimpleTypes :
		public hkbCustomTestGeneratorHiddenTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorSimpleTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorSimpleTypes };

		// members
		std::int64_t  simpleTypeHkInt64;          // 98
		std::uint64_t simpleTypeHkUint64;         // A0
		hkBool        simpleHiddenTypeCopyStart;  // A8
		hkBool        simpleTypeBool;             // A9
		hkBool        simpleTypeHkBool;           // AA
		const char*   simpleTypeCString;          // B0
		hkStringPtr   simpleTypeHkStringPtr;      // B8
		std::int8_t   simpleTypeHkInt8;           // C0
		std::int16_t  simpleTypeHkInt16;          // C2
		std::int32_t  simpleTypeHkInt32;          // C4
		std::uint8_t  simpleTypeHkUint8;          // C8
		std::uint16_t simpleTypeHkUint16;         // CA
		std::uint32_t simpleTypeHkUint32;         // CC
		float         simpleTypeHkReal;           // D0
		std::int8_t   simpleTypeHkInt8Default;    // D4 - default 1
		std::int16_t  simpleTypeHkInt16Default;   // D6 - default 1
		std::int32_t  simpleTypeHkInt32Default;   // D8 - default 1
		std::uint8_t  simpleTypeHkUint8Default;   // DC - default 1
		std::uint16_t simpleTypeHkUint16Default;  // DE - default 1
		std::uint32_t simpleTypeHkUint32Default;  // E0 - default 1
		float         simpleTypeHkRealDefault;    // E4 - default 1
		std::int8_t   simpleTypeHkInt8Clamp;      // E8
		std::int16_t  simpleTypeHkInt16Clamp;     // EA
		std::int32_t  simpleTypeHkInt32Clamp;     // EC
		std::uint8_t  simpleTypeHkUint8Clamp;     // F0
		std::uint16_t simpleTypeHkUint16Clamp;    // F2
		std::uint32_t simpleTypeHkUint32Clamp;    // F4
		float         simpleTypeHkRealClamp;      // F8
		hkBool        simpleHiddenTypeCopyEnd;    // FC
	};
	static_assert(sizeof(hkbCustomTestGeneratorSimpleTypes) == 0x100);

	/**
	 * A hkbCustomTestGeneratorSimpleTypes of the engine's.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorComplexTypes :
		public hkbCustomTestGeneratorSimpleTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorComplexTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorComplexTypes };

		enum class CustomEnum : std::int8_t
		{
			kAla = 0,
			kDepeche = 1,
			kFurious = 5
		};

		enum class CustomFlag : std::uint8_t
		{
			kNone = 0,
			kUno = 1 << 0,
			kZwei = 1 << 1,
			kShiOrYon = 1 << 2,
			kLotsOBits = 0xF0
		};

		// members
		hkRefPtr<hkReferencedObject>       complexTypeHkObjectPtr;                // 100
		hkBool                             complexHiddenTypeCopyStart;            // 108
		hkQuaternionf                      complexTypeHkQuaternion;               // 110
		hkVector4f                         complexTypeHkVector4;                  // 120
		hkEnum<CustomEnum, std::int8_t>    complexTypeEnumHkInt8;                 // 130
		hkEnum<CustomEnum, std::int16_t>   complexTypeEnumHkInt16;                // 132
		hkEnum<CustomEnum, std::int32_t>   complexTypeEnumHkInt32;                // 134
		hkEnum<CustomEnum, std::uint8_t>   complexTypeEnumHkUint8;                // 138
		hkEnum<CustomEnum, std::uint16_t>  complexTypeEnumHkUint16;               // 13A
		hkEnum<CustomEnum, std::uint32_t>  complexTypeEnumHkUint32;               // 13C
		hkEnum<CustomEnum, std::int8_t>    complexTypeEnumHkInt8InvalidCheck;     // 140
		hkEnum<CustomEnum, std::int16_t>   complexTypeEnumHkInt16InvalidCheck;    // 142
		hkEnum<CustomEnum, std::int32_t>   complexTypeEnumHkInt32InvalidCheck;    // 144
		hkEnum<CustomEnum, std::uint8_t>   complexTypeEnumHkUint8InvalidCheck;    // 148
		hkEnum<CustomEnum, std::uint16_t>  complexTypeEnumHkUint16InvalidCheck;   // 14A
		hkEnum<CustomEnum, std::uint32_t>  complexTypeEnumHkUint32InvalidCheck;   // 14C
		hkFlags<CustomFlag, std::int8_t>   complexTypeFlagsHkInt8;                // 150
		hkFlags<CustomFlag, std::int16_t>  complexTypeFlagsHkInt16;               // 152
		hkFlags<CustomFlag, std::int32_t>  complexTypeFlagsHkInt32;               // 154
		hkFlags<CustomFlag, std::uint8_t>  complexTypeFlagsHkUint8;               // 158
		hkFlags<CustomFlag, std::uint16_t> complexTypeFlagsHkUint16;              // 15A
		hkFlags<CustomFlag, std::uint32_t> complexTypeFlagsHkUint32;              // 15C
		hkFlags<CustomFlag, std::int8_t>   complexTypeFlagsHkInt8InvalidCheck;    // 160
		hkFlags<CustomFlag, std::int16_t>  complexTypeFlagsHkInt16InvalidCheck;   // 162
		hkFlags<CustomFlag, std::int32_t>  complexTypeFlagsHkInt32InvalidCheck;   // 164
		hkFlags<CustomFlag, std::uint8_t>  complexTypeFlagsHkUint8InvalidCheck;   // 168
		hkFlags<CustomFlag, std::uint16_t> complexTypeFlagsHkUint16InvalidCheck;  // 16A
		hkFlags<CustomFlag, std::uint32_t> complexTypeFlagsHkUint32InvalidCheck;  // 16C
		hkBool                             complexHiddenTypeCopyEnd;              // 170
	};
	static_assert(sizeof(hkbCustomTestGeneratorComplexTypes) == 0x180);

	/**
	 * A hkbCustomTestGeneratorComplexTypes of the engine's.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorNestedTypesBase :
		public hkbCustomTestGeneratorComplexTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorNestedTypesBase };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorNestedTypesBase };

		// members
		hkbGenerator*                 nestedTypeHkbGeneratorPtr;                 // 180
		hkRefPtr<hkbGenerator>        nestedTypeHkbGeneratorRefPtr;              // 188
		hkbModifier*                  nestedTypeHkbModifierPtr;                  // 190
		hkRefPtr<hkbModifier>         nestedTypeHkbModifierRefPtr;               // 198
		hkbCustomIdSelector*          nestedTypeHkbCustomIdSelectorPtr;          // 1A0
		hkRefPtr<hkbCustomIdSelector> nestedTypeHkbCustomIdSelectorRefPtr;       // 1A8
		hkArray<hkBool>               nestedTypeArrayBool;                       // 1B0
		hkArray<hkBool>               nestedTypeArrayHkBool;                     // 1C0
		hkArray<const char*>          nestedTypeArrayCString;                    // 1D0
		hkArray<hkStringPtr>          nestedTypeArrayHkStringPtr;                // 1E0
		hkArray<std::int8_t>          nestedTypeArrayHkInt8;                     // 1F0
		hkArray<std::int16_t>         nestedTypeArrayHkInt16;                    // 200
		hkArray<std::int32_t>         nestedTypeArrayHkInt32;                    // 210
		hkArray<std::uint8_t>         nestedTypeArrayHkUint8;                    // 220
		hkArray<std::uint16_t>        nestedTypeArrayHkUint16;                   // 230
		hkArray<std::uint32_t>        nestedTypeArrayHkUint32;                   // 240
		hkArray<float>                nestedTypeArrayHkReal;                     // 250
		hkArray<hkbGenerator*>        nestedTypeArrayHkbGeneratorPtr;            // 260
		hkArray<hkbGenerator*>        nestedTypeArrayHkbGeneratorRefPtr;         // 270
		hkArray<hkbModifier*>         nestedTypeArrayHkbModifierPtr;             // 280
		hkArray<hkbModifier*>         nestedTypeArrayHkbModifierRefPtr;          // 290
		hkArray<hkbCustomIdSelector*> nestedTypeArrayHkbCustomIdSelectorPtr;     // 2A0
		hkArray<hkbCustomIdSelector*> nestedTypeArrayHkbCustomIdSelectorRefPtr;  // 2B0
	};
	static_assert(sizeof(hkbCustomTestGeneratorNestedTypesBase) == 0x2C0);

	/**
	 * A hkbCustomTestGeneratorNestedTypesBase of the engine's.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorNestedTypes :
		public hkbCustomTestGeneratorNestedTypesBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorNestedTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorNestedTypes };

		// members
		std::uint8_t                                   nestedTypeStruct[0x2C0];  // 2C0 - a hkbCustomTestGeneratorNestedTypesBase
		hkArray<hkbCustomTestGeneratorNestedTypesBase> nestedTypeArrayStruct;    // 580
	};
	static_assert(sizeof(hkbCustomTestGeneratorNestedTypes) == 0x590);

	/**
	 * A hkbCustomTestGeneratorNestedTypes of the engine's.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorBoneTypes :
		public hkbCustomTestGeneratorNestedTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorBoneTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorBoneTypes };

		// members
		hkBool                       boneHiddenTypeCopyStart;  // 590
		std::int16_t                 oldBoneIndex;             // 592
		std::int16_t                 oldBoneIndexNoVar;        // 594
		std::int16_t                 boneIndex;                // 596
		std::int16_t                 boneIndexNoVar;           // 598
		std::int16_t                 boneChainIndex0;          // 59A
		std::int16_t                 boneChainIndex1;          // 59C
		std::int16_t                 boneChainIndex2;          // 59E
		std::int16_t                 boneContractIndex0;       // 5A0
		std::int16_t                 boneContractIndex1;       // 5A2
		std::int16_t                 boneContractIndex2;       // 5A4
		hkBool                       boneHiddenTypeCopyEnd;    // 5A6
		hkRefPtr<hkbBoneWeightArray> boneWeightArray;          // 5A8
		hkRefPtr<hkbBoneIndexArray>  boneIndexArray;           // 5B0
	};
	static_assert(sizeof(hkbCustomTestGeneratorBoneTypes) == 0x5C0);

	/**
	 * A hkbCustomTestGeneratorBoneTypes of the engine's.
	 */
	struct __declspec(novtable) hkbCustomTestGeneratorAnnotatedTypes :
		public hkbCustomTestGeneratorBoneTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGeneratorAnnotatedTypes };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGeneratorAnnotatedTypes };

		// members
		const char*   annotatedTypeCStringFilename;            // 5C0
		hkStringPtr   annotatedTypeHkStringPtrFilename;        // 5C8
		const char*   annotatedTypeCStringScript;              // 5D0
		hkStringPtr   annotatedTypeHkStringPtrScript;          // 5D8
		const char*   annotatedTypeCStringBoneAttachment;      // 5E0
		hkStringPtr   annotatedTypeHkStringPtrBoneAttachment;  // 5E8
		const char*   annotatedTypeCStringLocalFrame;          // 5F0
		hkStringPtr   annotatedTypeHkStringPtrLocalFrame;      // 5F8
		hkBool        annotatedHiddenTypeCopyStart;            // 600
		std::int32_t  annotatedTypeHkInt32EventID;             // 604
		std::int32_t  annotatedTypeHkInt32VariableIndex;       // 608
		std::int32_t  annotatedTypeHkInt32AttributeIndex;      // 60C
		float         annotatedTypeHkRealTime;                 // 610
		hkBool        annotatedTypeBoolNoVar;                  // 614
		hkBool        annotatedTypeHkBoolNoVar;                // 615
		std::int8_t   annotatedTypeHkInt8NoVar;                // 616
		std::int16_t  annotatedTypeHkInt16NoVar;               // 618
		std::int32_t  annotatedTypeHkInt32NoVar;               // 61C
		std::uint8_t  annotatedTypeHkUint8NoVar;               // 620
		std::uint16_t annotatedTypeHkUint16NoVar;              // 622
		std::uint32_t annotatedTypeHkUint32NoVar;              // 624
		float         annotatedTypeHkRealNoVar;                // 628
		hkBool        annotatedTypeBoolOutput;                 // 62C
		hkBool        annotatedTypeHkBoolOutput;               // 62D
		std::int8_t   annotatedTypeHkInt8Output;               // 62E
		std::int16_t  annotatedTypeHkInt16Output;              // 630
		std::int32_t  annotatedTypeHkInt32Output;              // 634
		std::uint8_t  annotatedTypeHkUint8Output;              // 638
		std::uint16_t annotatedTypeHkUint16Output;             // 63A
		std::uint32_t annotatedTypeHkUint32Output;             // 63C
		float         annotatedTypeHkRealOutput;               // 640
		hkBool        annotatedHiddenTypeBool;                 // 644
		hkBool        annotatedHiddenTypeHkBool;               // 645
		const char*   annotatedHiddenTypeCString1;             // 648
		hkStringPtr   annotatedHiddenTypeHkStringPtr1;         // 650
		const char*   annotatedHiddenTypeCString2;             // 658
		hkStringPtr   annotatedHiddenTypeHkStringPtr2;         // 660
		std::int8_t   annotatedHiddenTypeHkInt8;               // 668
		std::int16_t  annotatedHiddenTypeHkInt16;              // 66A
		std::int32_t  annotatedHiddenTypeHkInt32;              // 66C
		std::uint8_t  annotatedHiddenTypeHkUint8;              // 670
		std::uint16_t annotatedHiddenTypeHkUint16;             // 672
		std::uint32_t annotatedHiddenTypeHkUint32;             // 674
		hkBool        annotatedHiddenTypeCopyEnd;              // 678
	};
	static_assert(sizeof(hkbCustomTestGeneratorAnnotatedTypes) == 0x680);

	/**
	 * A hkbCustomTestGeneratorAnnotatedTypes of the engine's.
	 */
	class __declspec(novtable) hkbCustomTestGenerator :
		public hkbCustomTestGeneratorAnnotatedTypes  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCustomTestGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbCustomTestGenerator };

		// members
		hkBool protectedHiddenMember;  // 680
		hkBool privateHiddenMember;    // 681
	};
	static_assert(sizeof(hkbCustomTestGenerator) == 0x690);
}
