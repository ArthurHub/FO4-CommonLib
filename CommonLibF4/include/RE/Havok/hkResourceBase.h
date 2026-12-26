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
		virtual Type        GetType() const;                       // 04
		virtual const char* GetName(hkStringBuf& a_buffer) const;  // 05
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
		virtual void           SetName(const char* a_name);                                          // 06
		virtual void*          GetObject() const;                                                    // 07
		virtual const hkClass* GetClass() const;                                                     // 08
		virtual void           SetObject(void* a_object, const hkClass* a_class);                    // 09
		virtual void           AddExternalLink(const char* a_memberName, const char* a_externalId);  // 0A
		virtual void           RemoveExternalLink(const char* a_name);                               // 0B
		virtual void           GetExternalLinks(hkArray<Link>& a_linksOut);                          // 0C
		virtual void           ClearExternalLinks();                                                 // 0D
		virtual void           TryToResolveLinks(hkResourceMap& a_map);                              // 0E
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
		virtual hkResourceHandle*    CreateResource(const char* a_name, void* a_object, const hkClass* a_class);                                          // 06
		virtual void                 DestroyResource(hkResourceHandle* a_handle);                                                                         // 07
		virtual std::int32_t         GetNumResources();                                                                                                   // 08
		virtual hkResourceHandle*    FindResourceByName(const char* a_resourceName, const hkClass* a_class, const hkResourceHandle* a_prevObject) const;  // 09
		virtual hkResourceContainer* GetParent();                                                                                                         // 0A
		virtual hkResourceContainer* CreateContainer(const char* a_path);                                                                                 // 0B
		virtual void                 DestroyContainer(hkResourceContainer* a_container);                                                                  // 0C
		virtual std::int32_t         GetNumContainers();                                                                                                  // 0D
		virtual hkResourceContainer* FindContainerByName(const char* a_containerName, const hkResourceContainer* a_prevContainer) const;                  // 0E
		virtual hkResult             ParentTo(hkResourceContainer* a_newParent);                                                                          // 0F
		virtual void                 TryToResolveLinks(hkResourceMap& a_resourceMap);                                                                     // 10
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
