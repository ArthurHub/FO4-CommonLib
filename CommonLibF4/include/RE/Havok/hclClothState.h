#pragma once

#include "RE/Havok/hclBufferUsage.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hclClothState :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclClothState };
		static constexpr auto VTABLE{ VTABLE::hclClothState };

		struct BufferAccess
		{
		public:
			// members
			std::uint32_t  bufferIndex;        // 00
			hclBufferUsage bufferUsage;        // 04
			std::uint32_t  shadowBufferIndex;  // 0C
		};
		static_assert(sizeof(BufferAccess) == 0x10);

		struct TransformSetAccess
		{
		public:
			// members
			std::uint32_t        transformSetIndex;  // 00
			hclTransformSetUsage transformSetUsage;  // 08
		};
		static_assert(sizeof(TransformSetAccess) == 0x20);

		// members
		hkStringPtr                 name;               // 10
		hkArray<std::uint32_t>      operators;          // 18
		hkArray<BufferAccess>       usedBuffers;        // 28
		hkArray<TransformSetAccess> usedTransformSets;  // 38
		hkArray<std::uint32_t>      usedSimCloths;      // 48
	};
	static_assert(sizeof(hclClothState) == 0x58);
}
