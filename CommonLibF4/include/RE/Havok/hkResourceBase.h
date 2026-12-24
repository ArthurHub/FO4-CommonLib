#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkResourceBase :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkResourceBase };
		static constexpr auto VTABLE{ VTABLE::hkResourceBase };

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
	 * A hkResourceHandle of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMemoryResourceHandle :
		public hkResourceHandle  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryResourceHandle };
		static constexpr auto VTABLE{ VTABLE::hkMemoryResourceHandle };

		// members
		std::uint8_t unk10[0x20];  // 10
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
	 * A hkResourceContainer of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkMemoryResourceContainer :
		public hkResourceContainer  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkMemoryResourceContainer };
		static constexpr auto VTABLE{ VTABLE::hkMemoryResourceContainer };

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkMemoryResourceContainer) == 0x40);
}
