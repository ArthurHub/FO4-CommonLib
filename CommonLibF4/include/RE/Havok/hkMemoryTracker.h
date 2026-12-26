#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkCriticalSection.h"
#include "RE/Havok/hkFreeList.h"
#include "RE/Havok/hkMap.h"

namespace RE
{
	class hkClass;

	/**
	 * What Havok tells of each object it makes and deletes, and of the types it knows. The game's own is one that does
	 * nothing.
	 */
	class __declspec(novtable) hkMemoryTracker
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryTracker };
		static constexpr auto VTABLE{ VTABLE::hkMemoryTracker };

		struct TypeDefinition
		{
		public:
			// members
			const char*   typeName;   // 00
			const char*   library;    // 08
			std::uint16_t size;       // 10
			std::uint8_t  alignment;  // 12
			std::uint8_t  type;       // 13
		};
		static_assert(sizeof(TypeDefinition) == 0x18);

		// add
		virtual void                  OnNewReferencedObject(const char* a_typeName, std::uint64_t a_size, void* a_object) = 0;  // 00
		virtual void                  OnDeleteReferencedObject(void* a_object) = 0;                                             // 01
		virtual void                  OnNewObject(const char* a_typeName, std::uint64_t a_size, void* a_object) = 0;            // 02
		virtual void                  OnDeleteObject(void* a_object) = 0;                                                       // 03
		virtual void                  OnNewRaw(const char* a_name, std::uint64_t a_size, void* a_memory) = 0;                   // 04
		virtual void                  OnDeleteRaw(void* a_memory) = 0;                                                          // 05
		virtual void                  AddTypeDefinition(const TypeDefinition& a_definition) = 0;                                // 06
		virtual void                  ClearTypeDefinitions() = 0;                                                               // 07
		virtual const TypeDefinition* FindTypeDefinition(const char* a_name) = 0;                                               // 08
		virtual const hkClass*        GetClassType() const;                                                                     // 09
		virtual std::uint64_t         GetTypeDefinitions(const TypeDefinition** a_definitionsOut) = 0;                          // 0A - returns how many
		virtual ~hkMemoryTracker() = default;                                                                                   // 0B
	};
	static_assert(sizeof(hkMemoryTracker) == 0x8);

	/**
	 * The game's: it keeps nothing, and every one of its functions returns at once.
	 */
	class __declspec(novtable) hkDummyMemoryTrackerImpl :
		public hkMemoryTracker  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDummyMemoryTrackerImpl };
		static constexpr auto VTABLE{ VTABLE::hkDummyMemoryTrackerImpl };
	};
	static_assert(sizeof(hkDummyMemoryTrackerImpl) == 0x8);

	/**
	 * The tracker that keeps a list of all live objects by address.
	 */
	class __declspec(novtable) hkDefaultMemoryTracker :
		public hkMemoryTracker  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkDefaultMemoryTracker };
		static constexpr auto VTABLE{ VTABLE::hkDefaultMemoryTracker };

		// members
		hkBool                             trackingEnabled;  // 08
		hkPointerMap<void*, std::int32_t>  deletedObjects;   // 10
		hkPointerMap<void*, void*>         liveObjects;      // 20
		hkFreeList                         recordFreeList;   // 30
		hkPointerMap<void*, void*>         liveRaw;          // A0
		hkStringMap<const TypeDefinition*> typeDefinitions;  // B0 - by name
		void*                              assertOnRemove;   // C8 - deleting this one raises an assert
		hkCriticalSection                  criticalSection;  // D0
	};
	static_assert(sizeof(hkDefaultMemoryTracker) == 0xF8);
}
