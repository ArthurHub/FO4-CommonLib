#pragma once

#include "RE/Havok/hclBufferLayout.h"
#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hkVector4.h"

namespace RE
{
	class hclBuffer;
	struct hclBufferUsage;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hclBufferDefinition :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclBufferDefinition };
		static constexpr auto VTABLE{ VTABLE::hclBufferDefinition };

		// add
		virtual hkBool   checkBufferValidity(const hclBuffer* a_buffer, const hclBufferUsage& a_bufferUsage) const;  // 04
		virtual hkResult CheckBufferValidity(hclBuffer* a_buffer);                                                   // 05

		// members
		hkStringPtr     name;          // 10
		std::int32_t    type;          // 18
		std::int32_t    subType;       // 1C
		std::uint32_t   numVertices;   // 20
		std::uint32_t   numTriangles;  // 24
		hclBufferLayout bufferLayout;  // 28
	};
	static_assert(sizeof(hclBufferDefinition) == 0x48);

	/**
	 * A hclBufferDefinition of the engine's.
	 */
	class __declspec(novtable) hclScratchBufferDefinition :
		public hclBufferDefinition  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclScratchBufferDefinition };
		static constexpr auto VTABLE{ VTABLE::hclScratchBufferDefinition };

		// members
		hkArray<std::uint16_t> triangleIndices;             // 48
		hkBool                 storeNormals;                // 58
		hkBool                 storeTangentsAndBiTangents;  // 59
	};
	static_assert(sizeof(hclScratchBufferDefinition) == 0x60);

	/**
	 * A hclBufferDefinition of the engine's.
	 */
	class __declspec(novtable) hclShadowBufferDefinition :
		public hclBufferDefinition  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclShadowBufferDefinition };
		static constexpr auto VTABLE{ VTABLE::hclShadowBufferDefinition };

		// members
		hkArray<std::uint16_t> triangleIndices;   // 48
		hkBool                 shadowPositions;   // 58
		hkBool                 shadowNormals;     // 59
		hkBool                 shadowTangents;    // 5A
		hkBool                 shadowBiTangents;  // 5B
	};
	static_assert(sizeof(hclShadowBufferDefinition) == 0x60);

	/**
	 * A hclBufferDefinition of the engine's.
	 */
	class __declspec(novtable) hclStaticShadowBufferDefinition :
		public hclBufferDefinition  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclStaticShadowBufferDefinition };
		static constexpr auto VTABLE{ VTABLE::hclStaticShadowBufferDefinition };

		// members
		hkArray<hkVector4f>    staticPositions;   // 48
		hkArray<hkVector4f>    staticNormals;     // 58
		hkArray<hkVector4f>    staticTangents;    // 68
		hkArray<hkVector4f>    staticBiTangents;  // 78
		hkArray<std::uint16_t> triangleIndices;   // 88
	};
	static_assert(sizeof(hclStaticShadowBufferDefinition) == 0x98);
}
