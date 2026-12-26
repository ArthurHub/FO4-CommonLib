#pragma once

#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	class hkTypeInfo;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkTypeInfoRegistry :
		public hkReferencedObject,              // 00
		public hkSingleton<hkTypeInfoRegistry>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTypeInfoRegistry };
		static constexpr auto VTABLE{ VTABLE::hkTypeInfoRegistry };

		/**
		 * The game's, or null before Havok is started.
		 */
		[[nodiscard]] static hkTypeInfoRegistry* GetSingleton()
		{
			static REL::Relocation<hkTypeInfoRegistry**> singleton{ REL::RelocationID(137679, 2702925) };  // VR: tested
			return *singleton;
		}

		// add
		virtual void              RegisterTypeInfo(const hkTypeInfo* a_info);                       // 04
		virtual const hkTypeInfo* FinishLoadedObject(void* a_obj, const char* a_className) const;   // 05
		virtual const hkTypeInfo* CleanupLoadedObject(void* a_obj, const char* a_className) const;  // 06
		virtual void              Merge(const hkTypeInfoRegistry& a_mergeFrom);                     // 07
		virtual const hkTypeInfo* GetTypeInfo(const char* a_typeName) const;                        // 08

		// members
		hkStringMap<const hkTypeInfo*> typeInfos;            // 10 - by class name
		std::int32_t                   finishFlag;           // 28
		std::int32_t                   informMemoryTracker;  // 2C
	};
	static_assert(sizeof(hkTypeInfoRegistry) == 0x30);
}
