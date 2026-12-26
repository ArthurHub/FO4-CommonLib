#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVariant.h"

namespace RE
{
	class hkClassNameRegistry;
	class hkTypeInfo;
	class hkTypeInfoRegistry;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkResource :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkResource };
		static constexpr auto VTABLE{ VTABLE::hkResource };

		/**
		 * An object of the resource that others may refer to by name.
		 */
		struct Export
		{
		public:
			// members
			const char* name;  // 00
			void*       data;  // 08
		};
		static_assert(sizeof(Export) == 0x10);

		/**
		 * A pointer of the resource that the address of the object of that name has to be written to.
		 */
		struct Import
		{
		public:
			// members
			const char* name;      // 00
			void**      location;  // 08
		};
		static_assert(sizeof(Import) == 0x10);

		// add
		virtual const char* GetName() const;                                                                             // 04
		virtual void        CallDestructors();                                                                           // 05
		virtual void        GetImportsExports(hkArray<Import>& a_imports, hkArray<Export>& a_exports) const;             // 06
		virtual void*       GetContentsPointer(const char* a_typeName, const hkTypeInfoRegistry* a_typeRegistry) const;  // 07
		virtual const char* GetContentsTypeName() const;                                                                 // 08
	};
	static_assert(sizeof(hkResource) == 0x10);

	/**
	 * A hkResource of the engine's.
	 */
	class __declspec(novtable) hkObjectResource :
		public hkResource  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkObjectResource };
		static constexpr auto VTABLE{ VTABLE::hkObjectResource };

		// add
		virtual void* StealContentsPointer(const char* a_typeName, const hkTypeInfoRegistry* a_typeRegistry);  // 09

		// members
		hkVariant                  topLevelObject;  // 10
		const hkClassNameRegistry* classRegistry;   // 20 - a counted reference
		const hkTypeInfoRegistry*  typeRegistry;    // 28 - a counted reference
	};
	static_assert(sizeof(hkObjectResource) == 0x30);

	/**
	 * A hkResource of the engine's.
	 */
	class __declspec(novtable) hkPackfileData :
		public hkResource  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkPackfileData };
		static constexpr auto VTABLE{ VTABLE::hkPackfileData };

		struct Chunk
		{
		public:
			// members
			void*        pointer;      // 00
			std::int32_t numBytes;     // 08
			std::int32_t memoryClass;  // 0C
		};
		static_assert(sizeof(Chunk) == 0x10);

		// members
		void*                            topLevelObject;         // 10
		const char*                      name;                   // 18
		hkPointerMap<void*, const char*> trackedObjects;         // 20 - the class of each object to destroy
		hkStringMap<const hkTypeInfo*>   trackedTypes;           // 30
		const hkClassNameRegistry*       packfileClassRegistry;  // 48 - a counted reference
		hkBool32                         destructorsEnabled;     // 50
		std::uint32_t                    pad54;                  // 54
		hkArray<void*>                   memory;                 // 58 - freed with the resource
		hkArray<Chunk>                   chunks;                 // 68
		hkArray<Export>                  exports;                // 78
		hkArray<Import>                  imports;                // 88
		hkArray<hkVariant>               postFinishObjects;      // 98
	};
	static_assert(sizeof(hkPackfileData) == 0xA8);

	namespace LOCALNAMESPACE
	{
		/**
		 * A hkResource of the engine's. Its fields are not mapped.
		 */
		struct __declspec(novtable) hkNativeResource :
			public hkResource  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LOCALNAMESPACE__hkNativeResource };
			static constexpr auto VTABLE{ VTABLE::LOCALNAMESPACE__hkNativeResource };

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(hkNativeResource) == 0x30);
	}
}
