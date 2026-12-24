#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/MessageMenuManager.h"

namespace RE
{
	struct GameActiveChangeEvent;

	namespace MarketplaceGameState
	{
		/**
		 * The Creations marketplace's listener for the game becoming active. Only 1.11.240 has it. Its fields are not
		 * mapped.
		 */
		class __declspec(novtable) gameActiveListener :
			public BSTEventSink<GameActiveChangeEvent>  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::MarketplaceGameState__gameActiveListener };
			static constexpr auto VTABLE{ VTABLE::MarketplaceGameState__gameActiveListener };

			~gameActiveListener() override;  // 00

			// override (BSTEventSink<GameActiveChangeEvent>)
			BSEventNotifyControl ProcessEvent(const GameActiveChangeEvent& a_event, BSTEventSource<GameActiveChangeEvent>* a_source) override;  // 01

			// members
			std::uint8_t unk08[0x8];  // 08
		};
		static_assert(sizeof(gameActiveListener) == 0x10);
	}

	namespace MarketplaceMessages
	{
		/**
		 * The message box callback of a Creations marketplace OK message. Only 1.11.240 has it. Its fields are not
		 * mapped.
		 */
		class __declspec(novtable) OkMessageCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::MarketplaceMessages__OkMessageCallback };
			static constexpr auto VTABLE{ VTABLE::MarketplaceMessages__OkMessageCallback };

			~OkMessageCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x8];  // 10
		};
		static_assert(sizeof(OkMessageCallback) == 0x18);

		/**
		 * The message box callback of a Creations marketplace yes / no message. Only 1.11.240 has it. Its fields are
		 * not mapped.
		 */
		class __declspec(novtable) yesNoMessageCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::MarketplaceMessages__yesNoMessageCallback };
			static constexpr auto VTABLE{ VTABLE::MarketplaceMessages__yesNoMessageCallback };

			~yesNoMessageCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x8];  // 10
		};
		static_assert(sizeof(yesNoMessageCallback) == 0x18);
	}

	/**
	 * The base of the Creations menu's interface elements. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_element
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_element };
		static constexpr auto VTABLE{ VTABLE::UI_element };

		virtual ~UI_element();  // 00

		// add
		virtual void Unk_01();  // 01
		virtual void Unk_02();  // 02
		virtual void Unk_03();  // 03
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
		virtual void Unk_0C();  // 0C
		virtual void Unk_0D();  // 0D

		// members
		std::uint8_t unk08[0x68];  // 08
	};
	static_assert(sizeof(UI_element) == 0x70);

	/**
	 * A page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_page :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_page };
		static constexpr auto VTABLE{ VTABLE::UI_page };

		~UI_page() override;  // 00

		// add
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10
		virtual void Unk_11();  // 11
		virtual void Unk_12();  // 12
		virtual void Unk_13();  // 13
		virtual void Unk_14();  // 14

		// members
		std::uint8_t unk70[0x10];  // 70
	};
	static_assert(sizeof(UI_page) == 0x80);

	/**
	 * The Creations menu's page of a creation's details. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_detailsPage :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_detailsPage };
		static constexpr auto VTABLE{ VTABLE::UI_detailsPage };

		class OnSale;

		~UI_detailsPage() override;  // 00

		// members
		std::uint8_t unk80[0x1D0];  // 80
	};
	static_assert(sizeof(UI_detailsPage) == 0x250);

	/**
	 * The sale banner of the Creations menu's details page. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_detailsPage::OnSale :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_detailsPage__OnSale };
		static constexpr auto VTABLE{ VTABLE::UI_detailsPage__OnSale };

		~OnSale() override;  // 00

		// members
		std::uint8_t unk70[0x30];  // 70
	};
	static_assert(sizeof(UI_detailsPage::OnSale) == 0xA0);

	/**
	 * An entry of a Creations menu list. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_listEntry :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_listEntry };
		static constexpr auto VTABLE{ VTABLE::UI_listEntry };

		class OnSale;

		~UI_listEntry() override;  // 00

		// add
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10
		virtual void Unk_11();  // 11
		virtual void Unk_12();  // 12
		virtual void Unk_13();  // 13

		// members
		std::uint8_t unk70[0x120];  // 70
	};
	static_assert(sizeof(UI_listEntry) == 0x190);

	/**
	 * The sale banner of a Creations menu list entry. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_listEntry::OnSale :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_listEntry__OnSale };
		static constexpr auto VTABLE{ VTABLE::UI_listEntry__OnSale };

		~OnSale() override;  // 00

		// members
		std::uint8_t unk70[0x30];  // 70
	};
	static_assert(sizeof(UI_listEntry::OnSale) == 0xA0);
}
