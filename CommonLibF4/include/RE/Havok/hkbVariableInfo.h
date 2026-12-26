#pragma once

#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	struct hkbEventInfo
	{
	public:
		enum class Flags : std::uint32_t
		{
			kSilent = 1u << 0,
			kSyncPoint = 1u << 1
		};

		// members
		hkFlags<Flags, std::uint32_t> flags;  // 00
	};
	static_assert(sizeof(hkbEventInfo) == 0x4);

	struct hkbRoleAttribute
	{
	public:
		enum class Role : std::int16_t
		{
			kDefault = 0,
			kFileName = 1,
			kBoneIndex = 2,
			kEventId = 3,
			kVariableIndex = 4,
			kAttributeIndex = 5,
			kTime = 6,
			kScript = 7,
			kLocalFrame = 8,
			kBoneAttachment = 9
		};

		enum class RoleFlags : std::int16_t
		{
			kNone = 0,
			kRagdoll = 1 << 0,
			kNormalized = 1 << 1,
			kNotVariable = 1 << 2,
			kHidden = 1 << 3,
			kOutput = 1 << 4,
			kNotCharacterProperty = 1 << 5,
			kChain = 1 << 6
		};

		// members
		hkEnum<Role, std::int16_t>       role;   // 00
		hkFlags<RoleFlags, std::int16_t> flags;  // 02
	};
	static_assert(sizeof(hkbRoleAttribute) == 0x4);

	class hkbVariableValue
	{
	public:
		// members
		std::int32_t value;  // 00
	};
	static_assert(sizeof(hkbVariableValue) == 0x4);

	struct hkbVariableBounds
	{
	public:
		// members
		hkbVariableValue min;  // 00
		hkbVariableValue max;  // 04
	};
	static_assert(sizeof(hkbVariableBounds) == 0x8);

	struct hkbVariableInfo
	{
	public:
		enum class VariableType : std::int8_t
		{
			kInvalid = -1,
			kBool = 0,
			kInt8 = 1,
			kInt16 = 2,
			kInt32 = 3,
			kReal = 4,
			kPointer = 5,
			kVector3 = 6,
			kVector4 = 7,
			kQuaternion = 8
		};

		// members
		hkbRoleAttribute                  role;  // 00
		hkEnum<VariableType, std::int8_t> type;  // 04
	};
	static_assert(sizeof(hkbVariableInfo) == 0x6);
}
