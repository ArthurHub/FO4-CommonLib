#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSocket
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSocket };
		static constexpr auto VTABLE{ VTABLE::BSSocket };

		// add
		virtual void Send();          // 00 - PDB: BSSocket::Send(uchar*,unsigned___int64)
		virtual void Receive();       // 01 - PDB: BSSocket::Receive(uchar*,unsigned___int64,unsigned___int64&)
		virtual void DoDisconnect();  // 02 - PDB: BSCompanionSocket::DoDisconnect(void)
		virtual void DoClose();       // 03 - PDB: BSSocketServer::DoClose(void)

		// members
		std::uint8_t unk08[0x8];  // 08
	};
	static_assert(sizeof(BSSocket) == 0x10);
}
