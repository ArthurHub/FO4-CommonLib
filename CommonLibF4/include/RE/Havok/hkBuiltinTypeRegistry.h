#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkBuiltinTypeRegistry :
		public hkReferencedObject,                 // 00
		public hkSingleton<hkBuiltinTypeRegistry>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBuiltinTypeRegistry };
		static constexpr auto VTABLE{ VTABLE::hkBuiltinTypeRegistry };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07 - hkBuiltinTypeRegistry::addType
		virtual void Unk_08();  // 08
	};
	static_assert(sizeof(hkBuiltinTypeRegistry) == 0x10);

	/**
	 * A hkBuiltinTypeRegistry of the engine's. It adds no fields to hkBuiltinTypeRegistry.
	 */
	class __declspec(novtable) hkDefaultBuiltinTypeRegistry :
		public hkBuiltinTypeRegistry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDefaultBuiltinTypeRegistry };
		static constexpr auto VTABLE{ VTABLE::hkDefaultBuiltinTypeRegistry };
	};
	static_assert(sizeof(hkDefaultBuiltinTypeRegistry) == 0x10);
}
