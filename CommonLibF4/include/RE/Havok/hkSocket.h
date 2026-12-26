#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStreamReader.h"
#include "RE/Havok/hkStreamWriter.h"

namespace RE
{
	class hkStringBuf;

	/**
	 * A hkReferencedObject of the engine's.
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
		virtual hkBool       IsOk() const;                                                                             // 04
		virtual void         Close();                                                                                  // 05
		virtual std::int32_t Read(void* a_buf, std::int32_t a_numBytes);                                               // 06
		virtual std::int32_t Write(const void* a_buf, std::int32_t a_numBytes);                                        // 07
		virtual hkResult     Connect(const char* a_remote, std::int32_t a_port);                                       // 08
		virtual hkResult     Listen(std::int32_t a_port);                                                              // 09
		virtual hkResult     AsyncSelect(void* a_notificationHandle, std::uint32_t a_message, std::int32_t a_events);  // 0A
		virtual bool         CanRead();                                                                                // 0B
		virtual hkSocket*    PollForNewClient();                                                                       // 0C
		virtual void         GetAddress(hkStringBuf& a_hostOut, std::int32_t& a_portOut) const;                        // 0D

		// members
		std::uint64_t reader[3];  // 10 - an inline ReaderAdapter
		std::uint64_t writer[3];  // 28 - an inline WriterAdapter
	};
	static_assert(sizeof(hkSocket) == 0x40);

	/**
	 * A hkSocket of the engine's.
	 */
	class __declspec(novtable) hkBsdSocket :
		public hkSocket  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkBsdSocket };
		static constexpr auto VTABLE{ VTABLE::hkBsdSocket };

		// members
		std::uint64_t handle;  // 40 - the WinSock socket
	};
	static_assert(sizeof(hkBsdSocket) == 0x48);

	/**
	 * A hkStreamReader of the engine's.
	 */
	class __declspec(novtable) hkSocket::ReaderAdapter :
		public hkStreamReader  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSocket__ReaderAdapter };
		static constexpr auto VTABLE{ VTABLE::hkSocket__ReaderAdapter };

		// members
		hkSocket* socket;  // 10
	};
	static_assert(sizeof(hkSocket::ReaderAdapter) == 0x18);

	/**
	 * A hkStreamWriter of the engine's.
	 */
	class __declspec(novtable) hkSocket::WriterAdapter :
		public hkStreamWriter  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkSocket__WriterAdapter };
		static constexpr auto VTABLE{ VTABLE::hkSocket__WriterAdapter };

		// members
		hkSocket* socket;  // 10
	};
	static_assert(sizeof(hkSocket::WriterAdapter) == 0x18);
}
