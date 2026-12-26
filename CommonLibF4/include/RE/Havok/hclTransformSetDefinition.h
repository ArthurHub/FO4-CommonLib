#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hclTransformSetDefinition :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclTransformSetDefinition };
		static constexpr auto VTABLE{ VTABLE::hclTransformSetDefinition };

		// add
		virtual hkResult CheckTransformSetValidity(hclTransformSet* a_transformSet);  // 04

		// members
		hkStringPtr   name;           // 10
		std::int32_t  type;           // 18
		std::uint32_t numTransforms;  // 1C
	};
	static_assert(sizeof(hclTransformSetDefinition) == 0x20);
}
