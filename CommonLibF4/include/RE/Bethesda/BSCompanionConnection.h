#pragma once

#include "RE/Bethesda/BSCompanionIListener.h"
#include "RE/Bethesda/BSSocket.h"
#include "RE/Bethesda/BSTEvent.h"

namespace RE
{
	namespace LocalMapPostRendered
	{
		struct Event;
	}

	namespace LocalMapRendered
	{
		struct Event;
	}

	namespace OnCompanionDisconnected
	{
		struct Event;
	}

	/**
	 * The service behind a companion app's connection. T is the class that derives from it. Its fields are not mapped.
	 */
	template <class T>
	class __declspec(novtable) BSCompanionService :
		public BSTEventSink<OnCompanionDisconnected::Event>,  // 000
		public BSTSingletonSDM<T>                             // 008
	{
	public:
		// add
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04

		// members
		std::uint64_t unk010[0x31];  // 010
	};

	/**
	 * A class of the engine's. Its fields are not mapped. It is 0xB8 bytes on 1.10.984 and 1.11. The declared size is the
	 * smaller one.
	 */
	class __declspec(novtable) BSCompanionConnection
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCompanionConnection };
		static constexpr auto VTABLE{ VTABLE::BSCompanionConnection };

		// add
		virtual ~BSCompanionConnection();  // 00
		virtual void Unk_01() = 0;         // 01
		virtual void Unk_02() = 0;         // 02
		virtual void Unk_03() = 0;         // 03
		virtual void Unk_04() = 0;         // 04
		virtual void Unk_05() = 0;         // 05
		virtual void Unk_06() = 0;         // 06
		virtual void Unk_07() = 0;         // 07

		// members
		std::uint8_t unk08[0x90];  // 08
	};
	static_assert(sizeof(BSCompanionConnection) == 0x98);

	/**
	 * A BSCompanionIListener of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSCompanionDirectListener :
		public BSCompanionIListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCompanionDirectListener };
		static constexpr auto VTABLE{ VTABLE::BSCompanionDirectListener };

		// override (BSCompanionIListener)
		~BSCompanionDirectListener() override;  // 00
		void Accept() override;                 // 01

		// members
		std::uint8_t unk08[0x28];  // 08
	};
	static_assert(sizeof(BSCompanionDirectListener) == 0x30);

	/**
	 * A BSSocket of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSCompanionSocket :
		public BSSocket  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCompanionSocket };
		static constexpr auto VTABLE{ VTABLE::BSCompanionSocket };

		// override (BSSocket)
		void Send() override;          // 00
		void Receive() override;       // 01
		void DoDisconnect() override;  // 02

		// add
		virtual void Unk_04();  // 04

		// members
		std::uint8_t unk10[0x60];  // 10
	};
	static_assert(sizeof(BSCompanionSocket) == 0x70);

	/**
	 * A BSSocket of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSListenSocket :
		public BSSocket  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSListenSocket };
		static constexpr auto VTABLE{ VTABLE::BSListenSocket };

		// members
		std::uint8_t unk10[0x18];  // 10
	};
	static_assert(sizeof(BSListenSocket) == 0x28);

	/**
	 * A BSSocket of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSSocketServer :
		public BSSocket  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSocketServer };
		static constexpr auto VTABLE{ VTABLE::BSSocketServer };

		// override (BSSocket)
		void DoDisconnect() override;  // 02
		void DoClose() override;       // 03

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BSSocketServer) == 0x18);

	/**
	 * A BSCompanionService of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) PipboyCompanionService :
		public BSCompanionService<PipboyCompanionService>,  // 00
		public BSTEventSink<LocalMapRendered::Event>,       // 198
		public BSTEventSink<LocalMapPostRendered::Event>    // 1A0
	{
	public:
		static constexpr auto RTTI{ RTTI::PipboyCompanionService };
		static constexpr auto VTABLE{ VTABLE::PipboyCompanionService };

		// members
		std::uint8_t unk1A8[0x50];  // 1A8
	};
	static_assert(sizeof(PipboyCompanionService) == 0x1F8);

	/**
	 * A BSCompanionConnection of the engine's. Its fields are not mapped. It is 0x128 bytes on 1.10.984 and 1.11. The
	 * declared size is the smaller one.
	 */
	class __declspec(novtable) BSCompanionDirectConnection :
		public BSCompanionConnection  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCompanionDirectConnection };
		static constexpr auto VTABLE{ VTABLE::BSCompanionDirectConnection };

		// members
		std::uint8_t unk98[0x70];  // 98
	};
	static_assert(sizeof(BSCompanionDirectConnection) == 0x108);
}
