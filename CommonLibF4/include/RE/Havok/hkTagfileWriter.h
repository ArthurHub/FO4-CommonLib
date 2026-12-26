#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkTagfileWriter :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTagfileWriter };
		static constexpr auto VTABLE{ VTABLE::hkTagfileWriter };

		class AddDataObjectListener;

		// add
		virtual void Save();  // 04 - PDB: hkBinaryTagfileWriter::save(hkDataObject&,hkStreamWriter*,hkTagfileWriter::AddDataObjectListener*,hkTagfileWriter::Options&)
	};
	static_assert(sizeof(hkTagfileWriter) == 0x10);

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkTagfileWriter::AddDataObjectListener :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTagfileWriter__AddDataObjectListener };
		static constexpr auto VTABLE{ VTABLE::hkTagfileWriter__AddDataObjectListener };

		// add
		virtual void AddDataObjectCallback();  // 04
	};
	static_assert(sizeof(hkTagfileWriter::AddDataObjectListener) == 0x10);

	/**
	 * A hkTagfileWriter of the engine's. It adds no fields to hkTagfileWriter.
	 */
	class __declspec(novtable) hkBinaryTagfileWriter :
		public hkTagfileWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBinaryTagfileWriter };
		static constexpr auto VTABLE{ VTABLE::hkBinaryTagfileWriter };
	};
	static_assert(sizeof(hkBinaryTagfileWriter) == 0x10);

	/**
	 * A hkTagfileWriter of the engine's. It adds no fields to hkTagfileWriter.
	 */
	class __declspec(novtable) hkXmlTagfileWriter :
		public hkTagfileWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlTagfileWriter };
		static constexpr auto VTABLE{ VTABLE::hkXmlTagfileWriter };
	};
	static_assert(sizeof(hkXmlTagfileWriter) == 0x10);
}
