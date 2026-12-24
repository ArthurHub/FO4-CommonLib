#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStreamReader.h"
#include "RE/Havok/hkStreamWriter.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkSocket :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSocket };
		static constexpr auto VTABLE{ VTABLE::hkSocket };
		class ReaderAdapter;
		class WriterAdapter;

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D - hkSocket::getAddress

		// members
		std::uint8_t unk10[0x30];  // 10
	};
	static_assert(sizeof(hkSocket) == 0x40);

	/**
	 * A hkSocket of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkBsdSocket :
		public hkSocket  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBsdSocket };
		static constexpr auto VTABLE{ VTABLE::hkBsdSocket };

		// members
		std::uint8_t unk40[0x8];  // 40
	};
	static_assert(sizeof(hkBsdSocket) == 0x48);

	/**
	 * A hkStreamReader of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkSocket::ReaderAdapter :
		public hkStreamReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSocket__ReaderAdapter };
		static constexpr auto VTABLE{ VTABLE::hkSocket__ReaderAdapter };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkSocket::ReaderAdapter) == 0x18);

	/**
	 * A hkStreamWriter of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkSocket::WriterAdapter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSocket__WriterAdapter };
		static constexpr auto VTABLE{ VTABLE::hkSocket__WriterAdapter };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkSocket::WriterAdapter) == 0x18);
}
