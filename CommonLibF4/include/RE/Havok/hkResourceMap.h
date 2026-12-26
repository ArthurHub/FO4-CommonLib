#pragma once

#include "RE/Havok/hkMap.h"

namespace RE
{
	class hkClass;
	class hkResourceHandle;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkResourceMap
	{
	public:
		static constexpr auto RTTI{ RTTI::hkResourceMap };
		static constexpr auto VTABLE{ VTABLE::hkResourceMap };

		// add
		virtual void* FindObjectByName(const char* a_objectName, const hkClass** a_classOut) const;  // 00
		virtual ~hkResourceMap();                                                                    // 01
	};
	static_assert(sizeof(hkResourceMap) == 0x8);

	/**
	 * A hkResourceMap of the engine's.
	 */
	class __declspec(novtable) hkContainerResourceMap :
		public hkResourceMap  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkContainerResourceMap };
		static constexpr auto VTABLE{ VTABLE::hkContainerResourceMap };

		// members
		hkStringMap<hkResourceHandle*> resources;  // 08 - by name
	};
	static_assert(sizeof(hkContainerResourceMap) == 0x20);
}
