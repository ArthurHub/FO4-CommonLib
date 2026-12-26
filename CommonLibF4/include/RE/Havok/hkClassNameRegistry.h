#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	class hkClass;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkClassNameRegistry :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkClassNameRegistry };

		// add
		virtual const char*    GetName() const;                                       // 04
		virtual const hkClass* GetClassByName(const char* a_className) const;         // 05
		virtual void           GetClasses(hkArray<const hkClass*>& a_classes) const;  // 06
	};
	static_assert(sizeof(hkClassNameRegistry) == 0x10);

	/**
	 * A hkClassNameRegistry of the engine's.
	 */
	class __declspec(novtable) hkDynamicClassNameRegistry :
		public hkClassNameRegistry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDynamicClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkDynamicClassNameRegistry };

		// add
		virtual void SetName(const char* a_name);                                // 07
		virtual void RegisterClass(const hkClass* a_class, const char* a_name);  // 08
		virtual void RegisterList(const hkClass* const* a_classes);              // 09
		virtual void Merge(const hkStringMap<const hkClass*>& a_mergeFrom);      // 0B
		virtual void Merge(const hkClassNameRegistry& a_mergeFrom);              // 0A

		// members
		const char*                 name;     // 10
		hkStringMap<const hkClass*> classes;  // 18 - by class name
	};
	static_assert(sizeof(hkDynamicClassNameRegistry) == 0x30);

	/**
	 * A hkClassNameRegistry of the engine's.
	 */
	class __declspec(novtable) hkStaticClassNameRegistry :
		public hkClassNameRegistry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkStaticClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkStaticClassNameRegistry };

		// members
		const char*           name;          // 10
		const hkClass* const* classes;       // 18 - null after the last
		std::int32_t          classVersion;  // 20
		hkBool32              ready;         // 24
	};
	static_assert(sizeof(hkStaticClassNameRegistry) == 0x28);

	/**
	 * The classes the game was built with, by name.
	 */
	class __declspec(novtable) hkDefaultClassNameRegistry :
		public hkDynamicClassNameRegistry,              // 00
		public hkSingleton<hkDefaultClassNameRegistry>  // 30
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDefaultClassNameRegistry };
		static constexpr auto VTABLE{ VTABLE::hkDefaultClassNameRegistry };

		/**
		 * The game's, or null before Havok is started.
		 */
		[[nodiscard]] static hkDefaultClassNameRegistry* GetSingleton()
		{
			static REL::Relocation<hkDefaultClassNameRegistry**> singleton{ REL::RelocationID(1501045, 2702924) };  // VR: tested
			return *singleton;
		}
	};
	static_assert(sizeof(hkDefaultClassNameRegistry) == 0x38);
}
