#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkVariant.h"

namespace RE
{
	class hkClass;
	struct hkClassEnum;
	struct hkClassMember;
	struct hkCustomAttributes;

	class hkClass
	{
	public:
		enum class SignatureFlags : std::uint32_t
		{
			kLocal = 1
		};

		enum class FlagValues : std::uint32_t
		{
			kNone = 0,
			kNotSerializable = 1
		};

		// members
		const char*                        name;                      // 00
		hkClass*                           parent;                    // 08
		std::int32_t                       objectSize;                // 10
		std::int32_t                       numImplementedInterfaces;  // 14
		hkClassEnum*                       declaredEnums;             // 18
		std::int32_t                       numDeclaredEnums;          // 20
		hkClassMember*                     declaredMembers;           // 28
		std::int32_t                       numDeclaredMembers;        // 30
		void*                              defaults;                  // 38
		hkCustomAttributes*                attributes;                // 40
		hkFlags<FlagValues, std::uint32_t> flags;                     // 48
		std::int32_t                       describedVersion;          // 4C
	};
	static_assert(sizeof(hkClass) == 0x50);

	struct hkClassEnum
	{
	public:
		enum class FlagValues : std::uint32_t
		{
			kFlagsNone = 0
		};

		struct Item
		{
		public:
			// members
			std::int32_t value;  // 00
			const char*  name;   // 08
		};
		static_assert(sizeof(Item) == 0x10);

		// members
		const char*                        name;        // 00
		Item*                              items;       // 08
		std::int32_t                       numItems;    // 10
		hkCustomAttributes*                attributes;  // 18
		hkFlags<FlagValues, std::uint32_t> flags;       // 20
	};
	static_assert(sizeof(hkClassEnum) == 0x28);

	struct hkClassMember
	{
	public:
		enum class Type : std::uint8_t
		{
			kVoid = 0,
			kBool = 1,
			kChar = 2,
			kInt8 = 3,
			kUint8 = 4,
			kInt16 = 5,
			kUint16 = 6,
			kInt32 = 7,
			kUint32 = 8,
			kInt64 = 9,
			kUint64 = 10,
			kReal = 11,
			kVector4 = 12,
			kQuaternion = 13,
			kMatrix3 = 14,
			kRotation = 15,
			kQstransform = 16,
			kMatrix4 = 17,
			kTransform = 18,
			kZero = 19,
			kPointer = 20,
			kFunctionpointer = 21,
			kArray = 22,
			kInplacearray = 23,
			kEnum = 24,
			kStruct = 25,
			kSimplearray = 26,
			kHomogeneousarray = 27,
			kVariant = 28,
			kCstring = 29,
			kUlong = 30,
			kFlags = 31,
			kHalf = 32,
			kStringptr = 33,
			kMax = 34
		};

		enum class FlagValues : std::uint16_t
		{
			kFlagsNone = 0,
			kAlign8 = 1u << 7,
			kAlign16 = 1u << 8,
			kNotOwned = 1u << 9,
			kSerializeIgnored = 1u << 10
		};

		enum class DeprecatedFlagValues : std::uint32_t
		{
			kSize8 = 1u << 3,
			kEnum8 = 1u << 3,
			kSize16 = 1u << 4,
			kEnum16 = 1u << 4,
			kSize32 = 1u << 5,
			kEnum32 = 1u << 5
		};

		// members
		const char*                        name;        // 00
		hkClass*                           class_;      // 08
		hkClassEnum*                       enum_;       // 10
		hkEnum<Type, std::uint8_t>         type;        // 18
		hkEnum<Type, std::uint8_t>         subtype;     // 19
		std::int16_t                       cArraySize;  // 1A
		hkFlags<FlagValues, std::uint16_t> flags;       // 1C
		std::uint16_t                      offset;      // 1E
		hkCustomAttributes*                attributes;  // 20
	};
	static_assert(sizeof(hkClassMember) == 0x28);

	struct hkCustomAttributes
	{
	public:
		struct Attribute
		{
		public:
			// members
			const char* name;   // 00
			hkVariant   value;  // 08
		};
		static_assert(sizeof(Attribute) == 0x18);

		// members
		Attribute*   attributes;     // 00
		std::int32_t numAttributes;  // 08
	};
	static_assert(sizeof(hkCustomAttributes) == 0x10);
}
