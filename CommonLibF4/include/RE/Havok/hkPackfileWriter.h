#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkPackfileWriter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkPackfileWriter };
		static constexpr auto VTABLE{ VTABLE::hkPackfileWriter };

		class AddObjectListener;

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
		std::uint8_t unk10[0x128];  // 10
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

		// add
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hkPackfileWriter::AddObjectListener) == 0x10);

	/**
	 * A hkPackfileWriter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkBinaryPackfileWriter :
		public hkPackfileWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBinaryPackfileWriter };
		static constexpr auto VTABLE{ VTABLE::hkBinaryPackfileWriter };

		// members
		std::uint8_t unk138[0x8];  // 138
	};
	static_assert(sizeof(hkBinaryPackfileWriter) == 0x140);

}
