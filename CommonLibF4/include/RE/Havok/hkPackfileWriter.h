#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkMap.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkVariant.h"

namespace RE
{
	class hkVtableClassRegistry;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkPackfileWriter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkPackfileWriter };
		static constexpr auto VTABLE{ VTABLE::hkPackfileWriter };

		using SectionTag = const char*;

		class AddObjectListener;

		struct Options
		{
		public:
			// members
			std::uint32_t          userTag;               // 00
			std::uint8_t           bytesInPointer;        // 04 - of the platform the file is for, as the three below
			std::uint8_t           littleEndian;          // 05
			std::uint8_t           reusePadding;          // 06
			std::uint8_t           emptyBaseClass;        // 07
			hkBool                 writeMetaInfo;         // 08
			hkBool                 writeSerializedFalse;  // 09
			std::uint8_t           pad0A[6];              // 0A
			const char*            contentsVersion;       // 10
			hkArray<std::uint16_t> truePredicates;        // 18
		};
		static_assert(sizeof(Options) == 0x28);

		struct PendingWrite
		{
		public:
			// members
			const void*    pointer;       // 00
			const hkClass* type;          // 08
			const void*    origPointer;   // 10
			const hkClass* origType;      // 18
			std::int32_t   sectionIndex;  // 20
			std::int32_t   dataSize;      // 24
		};
		static_assert(sizeof(PendingWrite) == 0x28);

		// add
		virtual void SetContentsWithRegistry();  // 04 - PDB: hkPackfileWriter::setContentsWithRegistry(void*,hkClass&,hkVtableClassRegistry*,hkPackfileWriter::AddObjectListener*)
		virtual void SetContents();              // 05 - PDB: hkPackfileWriter::setContents(void*,hkClass&,hkPackfileWriter::AddObjectListener*)
		virtual void AddImport();                // 06 - PDB: hkPackfileWriter::addImport(void*,char*)
		virtual void Unk_07();                   // 07
		virtual void Save();                     // 08 - PDB: hkBinaryPackfileWriter::save(hkStreamWriter*,hkPackfileWriter::Options&)
		virtual void AddSection();               // 09 - PDB: hkPackfileWriter::addSection
		virtual void SetSectionForPointer();     // 0A - PDB: hkPackfileWriter::setSectionForPointer(void*,char*)
		virtual void SetSectionForClass();       // 0B - PDB: hkPackfileWriter::setSectionForClass(hkClass&,char*)

		// members
		hkArray<PendingWrite>                    pendingWrites;                 // 10
		hkPointerMap<const void*, std::int32_t>  knownObjects;                  // 20
		hkPointerMap<const void*, const char*>   imports;                       // 30
		hkPointerMap<const void*, const char*>   exports;                       // 40
		hkStringMap<const hkClass*>              knownClasses;                  // 50
		hkPointerMap<const void*, const void*>   replacements;                  // 68
		hkArray<char*>                           knownSections;                 // 78
		hkStringMap<std::int32_t>                sectionTagToIndex;             // 88
		hkArray<hkVariant>                       objectsWithUnregisteredClass;  // A0
		std::int32_t                             contentsPointerIndex;          // B0 - in pendingWrites
		std::int32_t                             contentsClassIndex;            // B4
		std::int32_t                             numDataInstances;              // B8
		std::int32_t                             numClassInstances;             // BC
		hkPointerMap<const void*, std::uint32_t> sectionOverrideByPointer;      // C0
		hkStringMap<std::uint32_t>               sectionOverrideByType;         // D0
		hkArray<std::uint64_t>                   referencingValues;             // E8 - a chain of write indices per object that is referred to
		hkPointerMap<const void*, std::int32_t>  referencingIndices;            // F8
		std::int32_t                             referencingFreeIndex;          // 108
		std::uint32_t                            pad10C;                        // 10C
		Options                                  startOptions;                  // 110
	};
	static_assert(sizeof(hkPackfileWriter) == 0x138);

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkPackfileWriter::AddObjectListener :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkPackfileWriter__AddObjectListener };
		static constexpr auto VTABLE{ VTABLE::hkPackfileWriter__AddObjectListener };

		using ObjectPointer = const void*;
		using ClassPointer = const hkClass*;

		// add
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hkPackfileWriter::AddObjectListener) == 0x10);

	/**
	 * A hkPackfileWriter of the engine's.
	 */
	class __declspec(novtable) hkBinaryPackfileWriter :
		public hkPackfileWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBinaryPackfileWriter };
		static constexpr auto VTABLE{ VTABLE::hkBinaryPackfileWriter };

		// members
		hkBool       writeSerializeIgnored;  // 138
		std::uint8_t pad139[7];              // 139
	};
	static_assert(sizeof(hkBinaryPackfileWriter) == 0x140);

}
