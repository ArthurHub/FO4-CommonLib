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
		virtual void Unk_04();  // 04 - hkPackfileWriter::setContentsWithRegistry
		virtual void Unk_05();  // 05 - hkPackfileWriter::setContents
		virtual void Unk_06();  // 06 - hkPackfileWriter::addImport
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09 - hkPackfileWriter::addSection
		virtual void Unk_0A();  // 0A - hkPackfileWriter::setSectionForPointer
		virtual void Unk_0B();  // 0B - hkPackfileWriter::setSectionForClass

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
