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
		virtual void Unk_04();            // 04
		virtual void Close();             // 05 - PDB: hkBsdSocket::close(void)
		virtual void Read();              // 06 - PDB: hkBsdSocket::read(void*,int)
		virtual void Write();             // 07 - PDB: hkBsdSocket::write(void*,int)
		virtual void Connect();           // 08 - PDB: hkBsdSocket::connect(char*,int)
		virtual void Listen();            // 09 - PDB: hkBsdSocket::listen(int)
		virtual void AsyncSelect();       // 0A - PDB: hkBsdSocket::asyncSelect(void*,uint,hkSocket::SOCKET_EVENTS)
		virtual void Unk_0B();            // 0B
		virtual void PollForNewClient();  // 0C - PDB: hkBsdSocket::pollForNewClient(void)
		virtual void GetAddress();        // 0D - PDB: hkSocket::getAddress(hkStringBuf&,int&)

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
