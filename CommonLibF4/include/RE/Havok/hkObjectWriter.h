#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkClass;
	class hkObjectCopier;
	class hkRelocationInfo;
	class hkStreamWriter;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkObjectWriter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkObjectWriter };
		static constexpr auto VTABLE{ VTABLE::hkObjectWriter };

		// add
		virtual void WriteObject();  // 04 - PDB: hkPlatformObjectWriter::writeObject(hkStreamWriter*,void*,hkClass&,hkRelocationInfo&)
		virtual void WriteRaw();     // 05 - PDB: hkPlatformObjectWriter::writeRaw(hkStreamWriter*,void*,int)
	};
	static_assert(sizeof(hkObjectWriter) == 0x10);

	/**
	 * A hkObjectWriter of the engine's.
	 */
	class __declspec(novtable) hkPlatformObjectWriter :
		public hkObjectWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkPlatformObjectWriter };
		static constexpr auto VTABLE{ VTABLE::hkPlatformObjectWriter };

		class Cache;

		// members
		hkObjectCopier* copier;  // 10
		Cache*          cache;   // 18
	};
	static_assert(sizeof(hkPlatformObjectWriter) == 0x20);

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkPlatformObjectWriter::Cache :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkPlatformObjectWriter__Cache };
		static constexpr auto VTABLE{ VTABLE::hkPlatformObjectWriter__Cache };

		// members
		hkPointerMap<const void*, void*>           platformClassFromHostClass;  // 10
		hkPointerMap<const hkClass*, std::int32_t> platformClassComputed;       // 20
		hkArray<void*>                             allocations;                 // 30
	};
	static_assert(sizeof(hkPlatformObjectWriter::Cache) == 0x40);
}
