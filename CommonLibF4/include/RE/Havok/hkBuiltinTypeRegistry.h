#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	class hkClass;
	class hkClassNameRegistry;
	class hkTypeInfo;
	class hkTypeInfoRegistry;
	class hkVtableClassRegistry;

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

		/**
		 * The game's, or null before Havok is started.
		 */
		[[nodiscard]] static hkBuiltinTypeRegistry* GetSingleton()
		{
			static REL::Relocation<hkBuiltinTypeRegistry**> singleton{ REL::RelocationID(411716, 411716) };  // VR: checked
			return *singleton;
		}

		// add
		virtual void Unk_04();        // 04
		virtual void Unk_05();        // 05
		virtual void Unk_06();        // 06
		virtual void AddType();       // 07 - PDB: hkBuiltinTypeRegistry::addType(hkTypeInfo*,hkClass*)
		virtual void Reinitialize();  // 08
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
