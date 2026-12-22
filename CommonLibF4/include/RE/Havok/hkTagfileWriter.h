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
		virtual void Unk_04();  // 04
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
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hkTagfileWriter::AddDataObjectListener) == 0x10);
}
