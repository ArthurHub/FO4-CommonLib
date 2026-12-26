#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"

namespace RE
{
	class hkMemoryResourceContainer;
	class hkMemoryResourceHandle;
	class hkReferencedObject;
	class hkResourceMap;
	class hkStringBuf;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkResourceBase :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkResourceBase };
		static constexpr auto VTABLE{ VTABLE::hkResourceBase };

		enum class Type : std::int32_t
		{
			kResource = 0,
			kContainer = 1
		};

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
	};
	static_assert(sizeof(hkResourceBase) == 0x10);

	/**
	 * A hkResourceBase of the engine's. It adds no fields to hkResourceBase.
	 */
	class __declspec(novtable) hkResourceHandle :
		public hkResourceBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkResourceHandle };
		static constexpr auto VTABLE{ VTABLE::hkResourceHandle };

		/**
		 * A member of the resource's object that names another resource.
		 */
		struct Link
		{
		public:
			// members
			const char* memberName;   // 00
			const char* externalId;   // 08
			void*       object;       // 10 - the member's owner
			const void* classMember;  // 18 - the member's hkClassMember
		};
		static_assert(sizeof(Link) == 0x20);

		// add
		virtual void Unk_06();                                // 06
		virtual void Unk_07();                                // 07
		virtual void Unk_08();                                // 08
		virtual void Unk_09();                                // 09
		virtual void AddExternalLink();                       // 0A - PDB: hkMemoryResourceHandle::addExternalLink(char*,char*)
		virtual void RemoveExternalLink(const char* a_name);  // 0B
		virtual void GetExternalLinks();                      // 0C - PDB: hkMemoryResourceHandle::getExternalLinks(hkArray<hkResourceHandle::Link,hkContainerHeapAllocator>&)
		virtual void ClearExternalLinks();                    // 0D
		virtual void TryToResolveLinks();                     // 0E - PDB: hkResourceHandle::tryToResolveLinks(hkResourceMap&)
	};
	static_assert(sizeof(hkResourceHandle) == 0x10);

	/**
	 * A hkResourceHandle of the engine's.
	 */
	class __declspec(novtable) hkMemoryResourceHandle :
		public hkResourceHandle  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryResourceHandle };
		static constexpr auto VTABLE{ VTABLE::hkMemoryResourceHandle };

		struct ExternalLink
		{
		public:
			// members
			hkStringPtr memberName;  // 00
			hkStringPtr externalId;  // 08
		};
		static_assert(sizeof(ExternalLink) == 0x10);

		// members
		hkRefPtr<hkReferencedObject> variant;     // 10
		hkStringPtr                  name;        // 18
		hkArray<ExternalLink>        references;  // 20
	};
	static_assert(sizeof(hkMemoryResourceHandle) == 0x30);

	/**
	 * A hkResourceBase of the engine's. It adds no fields to hkResourceBase.
	 */
	class __declspec(novtable) hkResourceContainer :
		public hkResourceBase  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkResourceContainer };
		static constexpr auto VTABLE{ VTABLE::hkResourceContainer };

		// add
		virtual void CreateResource();       // 06 - PDB: hkMemoryResourceContainer::createResource(char*,void*,hkClass*)
		virtual void DestroyResource();      // 07 - PDB: hkMemoryResourceContainer::destroyResource(hkResourceHandle*)
		virtual void Unk_08();               // 08
		virtual void FindResourceByName();   // 09 - PDB: hkMemoryResourceContainer::findResourceByName(char*,hkClass*,hkResourceHandle*)
		virtual void Unk_0A();               // 0A
		virtual void CreateContainer();      // 0B - PDB: hkMemoryResourceContainer::createContainer(char*)
		virtual void DestroyContainer();     // 0C - PDB: hkMemoryResourceContainer::destroyContainer(hkResourceContainer*)
		virtual void Unk_0D();               // 0D
		virtual void FindContainerByName();  // 0E - PDB: hkMemoryResourceContainer::findContainerByName(char*,hkResourceContainer*)
		virtual void ParentTo();             // 0F - PDB: hkMemoryResourceContainer::parentTo(hkResourceContainer*)
		virtual void TryToResolveLinks();    // 10 - PDB: hkResourceContainer::tryToResolveLinks(hkResourceMap&)
	};
	static_assert(sizeof(hkResourceContainer) == 0x10);

	/**
	 * A hkResourceContainer of the engine's.
	 */
	class __declspec(novtable) hkMemoryResourceContainer :
		public hkResourceContainer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryResourceContainer };
		static constexpr auto VTABLE{ VTABLE::hkMemoryResourceContainer };

		// members
		hkStringPtr                         name;             // 10
		hkMemoryResourceContainer*          parent;           // 18
		hkArray<hkMemoryResourceHandle*>    resourceHandles;  // 20
		hkArray<hkMemoryResourceContainer*> children;         // 30
	};
	static_assert(sizeof(hkMemoryResourceContainer) == 0x40);
}
