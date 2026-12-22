#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hclTransformSetDefinition :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hclTransformSetDefinition };
		static constexpr auto VTABLE{ VTABLE::hclTransformSetDefinition };

		// add
		virtual void Unk_04();  // 04 - hclTransformSetDefinition::checkTransformSetValidity

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hclTransformSetDefinition) == 0x20);
}
