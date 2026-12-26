#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkBitField.h"

namespace RE
{
	struct hclBufferUsage
	{
	public:
		enum class Component : std::int32_t
		{
			kPosition = 0,
			kNormal = 1,
			kTangent = 2,
			kBitangent = 3
		};

		enum class InternalFlags : std::uint32_t
		{
			kNone = 0,
			kRead = 1u << 0,
			kWrite = 1u << 1,
			kFullWrite = 1u << 2,
			kReadBeforeWrite = 1u << 3
		};

		// members
		std::uint8_t perComponentFlags[4];  // 00
		hkBool       trianglesRead;         // 04
	};
	static_assert(sizeof(hclBufferUsage) == 0x5);

	struct hclTransformSetUsage
	{
	public:
		enum class Component : std::int32_t
		{
			kComponentTransform = 0,
			kComponentInvtranspose = 1,
			kNumComponents = 2
		};

		enum class InternalFlags : std::uint32_t
		{
			kNone = 0,
			kRead = 1u << 0,
			kWrite = 1u << 1,
			kFullWrite = 1u << 2,
			kReadBeforeWrite = 1u << 3
		};

		struct TransformTracker
		{
		public:
			// members
			hkBitField read;             // 00
			hkBitField readBeforeWrite;  // 18
			hkBitField written;          // 30
		};
		static_assert(sizeof(TransformTracker) == 0x48);

		// members
		std::uint8_t              perComponentFlags[2];           // 00
		hkArray<TransformTracker> perComponentTransformTrackers;  // 08
	};
	static_assert(sizeof(hclTransformSetUsage) == 0x18);
}
