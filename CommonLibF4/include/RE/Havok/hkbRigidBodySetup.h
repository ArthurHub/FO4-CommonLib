#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkReferencedObject;

	struct hkbShapeSetup
	{
	public:
		enum class Type : std::int8_t
		{
			kCapsule = 0,
			kFile = 1
		};

		// members
		float                     capsuleHeight;  // 00 - default 1.7
		float                     capsuleRadius;  // 04 - default 0.4
		hkStringPtr               fileName;       // 08
		hkEnum<Type, std::int8_t> type;           // 10
	};
	static_assert(sizeof(hkbShapeSetup) == 0x18);

	struct hkbRigidBodySetup
	{
	public:
		enum class Type : std::int8_t
		{
			kInvalid = -1,
			kKeyframed = 0,
			kDynamic = 1,
			kFixed = 2
		};

		// members
		std::uint32_t             collisionFilterInfo;  // 00 - default 1
		hkEnum<Type, std::int8_t> type;                 // 04
		hkbShapeSetup             shapeSetup;           // 08
	};
	static_assert(sizeof(hkbRigidBodySetup) == 0x20);

	struct hkbCharacterControllerSetup
	{
	public:
		// members
		hkbRigidBodySetup   rigidBodySetup;   // 00
		hkReferencedObject* controllerCinfo;  // 20
	};
	static_assert(sizeof(hkbCharacterControllerSetup) == 0x28);

	struct hkbConstraintSetup
	{
	public:
		enum class Type : std::int8_t
		{
			kBallAndSocket = 0,
			kRagdoll = 1
		};

		// members
		hkEnum<Type, std::int8_t> type;  // 00
	};
	static_assert(sizeof(hkbConstraintSetup) == 0x1);

	struct hkbRagdollControllerSetup
	{
	public:
		enum class Type : std::int8_t
		{
			kPowered = 1,
			kRigidBody = 2
		};

		// members
		hkEnum<Type, std::int8_t> type;  // 00
	};
	static_assert(sizeof(hkbRagdollControllerSetup) == 0x1);
}
