#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkTagfileReader :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTagfileReader };
		static constexpr auto VTABLE{ VTABLE::hkTagfileReader };

		// add
		virtual void Load();  // 04 - PDB: hkXmlTagfileReader::load(hkStreamReader*,hkDataWorld&)
	};
	static_assert(sizeof(hkTagfileReader) == 0x10);

	/**
	 * A hkTagfileReader of the engine's. It adds no fields to hkTagfileReader.
	 */
	class __declspec(novtable) hkBinaryTagfileReader :
		public hkTagfileReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBinaryTagfileReader };
		static constexpr auto VTABLE{ VTABLE::hkBinaryTagfileReader };
	};
	static_assert(sizeof(hkBinaryTagfileReader) == 0x10);

	/**
	 * A hkTagfileReader of the engine's. It adds no fields to hkTagfileReader.
	 */
	class __declspec(novtable) hkXmlTagfileReader :
		public hkTagfileReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkXmlTagfileReader };
		static constexpr auto VTABLE{ VTABLE::hkXmlTagfileReader };
	};
	static_assert(sizeof(hkXmlTagfileReader) == 0x10);
}
