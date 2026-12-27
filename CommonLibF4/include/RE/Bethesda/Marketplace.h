#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/BSThread.h"
#include "RE/Bethesda/IMenu.h"
#include "RE/Bethesda/MessageMenuManager.h"

namespace RE
{
	struct GameActiveChangeEvent;
	struct TESLoadGameEvent;
	class MenuOpenCloseEvent;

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

	/**
	 * The options page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) Options :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Options };
		static constexpr auto VTABLE{ VTABLE::Options };

		~Options() override;  // 00

		// members
		std::uint8_t unk80[0x80];  // 80
	};
	static_assert(sizeof(Options) == 0x100);

	/**
	 * The search page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) SearchPage :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SearchPage };
		static constexpr auto VTABLE{ VTABLE::SearchPage };

		~SearchPage() override;  // 00

		// members
		std::uint8_t unk80[0xD0];  // 80
	};
	static_assert(sizeof(SearchPage) == 0x150);

	/**
	 * The load order page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) LoadOrder :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadOrder };
		static constexpr auto VTABLE{ VTABLE::LoadOrder };

		~LoadOrder() override;  // 00

		// members
		std::uint8_t unk80[0x90];  // 80
	};
	static_assert(sizeof(LoadOrder) == 0x110);

	/**
	 * A bar of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_bar :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_bar };
		static constexpr auto VTABLE{ VTABLE::UI_bar };

		~UI_bar() override;  // 00

		// members
		std::uint8_t unk70[0x10];  // 70
	};
	static_assert(sizeof(UI_bar) == 0x80);

	/**
	 * A second base of the Creations menu's interface elements. It adds no fields to UI_element. Only 1.11.240 has it.
	 */
	class __declspec(novtable) UI_element2 :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_element2 };
		static constexpr auto VTABLE{ VTABLE::UI_element2 };

		~UI_element2() override;  // 00
	};
	static_assert(sizeof(UI_element2) == 0x70);

	/**
	 * The bottom bar of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_bottomBar :
		public UI_bar  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_bottomBar };
		static constexpr auto VTABLE{ VTABLE::UI_bottomBar };

		~UI_bottomBar() override;  // 00

		// members
		std::uint8_t unk80[0x30];  // 80
	};
	static_assert(sizeof(UI_bottomBar) == 0xB0);

	/**
	 * An image element of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_image :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_image };
		static constexpr auto VTABLE{ VTABLE::UI_image };

		~UI_image() override;  // 00

		// members
		std::uint8_t unk70[0x90];  // 70
	};
	static_assert(sizeof(UI_image) == 0x100);

	/**
	 * A piece of the Creations marketplace's content (a creation). Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) MarketplaceContent
	{
	public:
		static constexpr auto RTTI{ RTTI::MarketplaceContent };
		static constexpr auto VTABLE{ VTABLE::MarketplaceContent };

		virtual ~MarketplaceContent();  // 00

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
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F

		// members
		std::uint8_t unk08[0x128];  // 08
	};
	static_assert(sizeof(MarketplaceContent) == 0x130);

	/**
	 * A scroll bar of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) ScrollBar :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ScrollBar };
		static constexpr auto VTABLE{ VTABLE::ScrollBar };

		~ScrollBar() override;  // 00

		// add
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10

		// members
		std::uint8_t unk70[0x30];  // 70
	};
	static_assert(sizeof(ScrollBar) == 0xA0);

	/**
	 * An entry of the Creations menu's load order. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) LoadOrderEntry :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadOrderEntry };
		static constexpr auto VTABLE{ VTABLE::LoadOrderEntry };

		~LoadOrderEntry() override;  // 00

		// add
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10
		virtual void Unk_11();  // 11

		// members
		std::uint8_t unk70[0x90];  // 70
	};
	static_assert(sizeof(LoadOrderEntry) == 0x100);

	/**
	 * A tag element of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_tag :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_tag };
		static constexpr auto VTABLE{ VTABLE::UI_tag };

		~UI_tag() override;  // 00

		// members
		std::uint8_t unk70[0x10];  // 70
	};
	static_assert(sizeof(UI_tag) == 0x80);

	/**
	 * A root interface of the Creations menu's classes: a destructor and one pure function. Only 1.11.240 has it.
	 */
	class __declspec(novtable) InterfacedClass
	{
	public:
		static constexpr auto RTTI{ RTTI::InterfacedClass };
		static constexpr auto VTABLE{ VTABLE::InterfacedClass };

		virtual ~InterfacedClass();  // 00

		// add
		virtual void Unk_01() = 0;  // 01
	};
	static_assert(sizeof(InterfacedClass) == 0x8);

	/**
	 * A scrolling list of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_ScrollingList :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_ScrollingList };
		static constexpr auto VTABLE{ VTABLE::UI_ScrollingList };

		~UI_ScrollingList() override;  // 00

		// add
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F
		virtual void Unk_10();  // 10
		virtual void Unk_11();  // 11
		virtual void Unk_12();  // 12
		virtual void Unk_13();  // 13
		virtual void Unk_14();  // 14
		virtual void Unk_15();  // 15
		virtual void Unk_16();  // 16
		virtual void Unk_17();  // 17
		virtual void Unk_18();  // 18
		virtual void Unk_19();  // 19
		virtual void Unk_1A();  // 1A
		virtual void Unk_1B();  // 1B
		virtual void Unk_1C();  // 1C
		virtual void Unk_1D();  // 1D
		virtual void Unk_1E();  // 1E
		virtual void Unk_1F();  // 1F

		// members
		std::uint8_t unk70[0x90];  // 70
	};
	static_assert(sizeof(UI_ScrollingList) == 0x100);

	/**
	 * The home page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_homePage :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_homePage };
		static constexpr auto VTABLE{ VTABLE::UI_homePage };

		~UI_homePage() override;  // 00

		// members
		std::uint8_t unk80[0x80];  // 80
	};
	static_assert(sizeof(UI_homePage) == 0x100);

	/**
	 * A text element of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_Text :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_Text };
		static constexpr auto VTABLE{ VTABLE::UI_Text };

		~UI_Text() override;  // 00

		// add
		virtual void Unk_0E();  // 0E

		// members
		std::uint8_t unk70[0x90];  // 70
	};
	static_assert(sizeof(UI_Text) == 0x100);

	/**
	 * A button of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_Button3 :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_Button3 };
		static constexpr auto VTABLE{ VTABLE::UI_Button3 };

		~UI_Button3() override;  // 00

		// add
		virtual void Unk_0E();  // 0E
		virtual void Unk_0F();  // 0F

		// members
		std::uint8_t unk70[0x50];  // 70
	};
	static_assert(sizeof(UI_Button3) == 0xC0);

	/**
	 * The storage space bar of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) StorageSpaceBar :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::StorageSpaceBar };
		static constexpr auto VTABLE{ VTABLE::StorageSpaceBar };

		~StorageSpaceBar() override;  // 00

		// add
		virtual void Unk_0E();  // 0E

		// members
		std::uint8_t unk70[0xA0];  // 70
	};
	static_assert(sizeof(StorageSpaceBar) == 0x110);

	/**
	 * A markdown text element of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_MarkdownText :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_MarkdownText };
		static constexpr auto VTABLE{ VTABLE::UI_MarkdownText };

		~UI_MarkdownText() override;  // 00

		// members
		std::uint8_t unk70[0x40];  // 70
	};
	static_assert(sizeof(UI_MarkdownText) == 0xB0);

	/**
	 * A scrolling list of banners of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_ScrollingBannerList :
		public UI_ScrollingList  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_ScrollingBannerList };
		static constexpr auto VTABLE{ VTABLE::UI_ScrollingBannerList };

		~UI_ScrollingBannerList() override;  // 00

		// members
		std::uint8_t unk100[0x30];  // 100
	};
	static_assert(sizeof(UI_ScrollingBannerList) == 0x130);

	/**
	 * A tag field of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) TagField :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::TagField };
		static constexpr auto VTABLE{ VTABLE::TagField };

		~TagField() override;  // 00

		// members
		std::uint8_t unk70[0x30];  // 70
	};
	static_assert(sizeof(TagField) == 0xA0);

	/**
	 * The side bar page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) SideBar :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SideBar };
		static constexpr auto VTABLE{ VTABLE::SideBar };

		~SideBar() override;  // 00

		// members
		std::uint8_t unk80[0x90];  // 80
	};
	static_assert(sizeof(SideBar) == 0x110);

	/**
	 * An arrow scroller of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) ArrowScroller :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ArrowScroller };
		static constexpr auto VTABLE{ VTABLE::ArrowScroller };

		~ArrowScroller() override;  // 00

		// members
		std::uint8_t unk70[0x40];  // 70
	};
	static_assert(sizeof(ArrowScroller) == 0xB0);

	/**
	 * The download progress bar of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) DownloadProgressBar :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DownloadProgressBar };
		static constexpr auto VTABLE{ VTABLE::DownloadProgressBar };

		~DownloadProgressBar() override;  // 00

		// members
		std::uint8_t unk70[0x50];  // 70
	};
	static_assert(sizeof(DownloadProgressBar) == 0xC0);

	/**
	 * An endless list of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) InfiniteList :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::InfiniteList };
		static constexpr auto VTABLE{ VTABLE::InfiniteList };

		~InfiniteList() override;  // 00

		// members
		std::uint8_t unk70[0x40];  // 70
	};
	static_assert(sizeof(InfiniteList) == 0xB0);

	/**
	 * The description box of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) DescriptionBox :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DescriptionBox };
		static constexpr auto VTABLE{ VTABLE::DescriptionBox };

		~DescriptionBox() override;  // 00

		// members
		std::uint8_t unk70[0xC0];  // 70
	};
	static_assert(sizeof(DescriptionBox) == 0x130);

	/**
	 * An entry of the Creations menu's image gallery. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) Gallery_Entry :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::Gallery_Entry };
		static constexpr auto VTABLE{ VTABLE::Gallery_Entry };

		~Gallery_Entry() override;  // 00

		// members
		std::uint8_t unk70[0x20];  // 70
	};
	static_assert(sizeof(Gallery_Entry) == 0x90);

	/**
	 * An image gallery of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_Gallery :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_Gallery };
		static constexpr auto VTABLE{ VTABLE::UI_Gallery };

		~UI_Gallery() override;  // 00

		// members
		std::uint8_t unk70[0xA0];  // 70
	};
	static_assert(sizeof(UI_Gallery) == 0x110);

	/**
	 * The missing content page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) MissingContent :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MissingContent };
		static constexpr auto VTABLE{ VTABLE::MissingContent };

		~MissingContent() override;  // 00

		// members
		std::uint8_t unk80[0xC0];  // 80
	};
	static_assert(sizeof(MissingContent) == 0x140);

	/**
	 * The load order box of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) LoadOrderBox :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadOrderBox };
		static constexpr auto VTABLE{ VTABLE::LoadOrderBox };

		~LoadOrderBox() override;  // 00

		// members
		std::uint8_t unk70[0x70];  // 70
	};
	static_assert(sizeof(LoadOrderBox) == 0xE0);

	/**
	 * The offline load order page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) OfflineLoadOrder :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::OfflineLoadOrder };
		static constexpr auto VTABLE{ VTABLE::OfflineLoadOrder };

		~OfflineLoadOrder() override;  // 00

		// members
		std::uint8_t unk80[0x60];  // 80
	};
	static_assert(sizeof(OfflineLoadOrder) == 0xE0);

	/**
	 * The downloading pop-up page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) DownloadingPopUp :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DownloadingPopUp };
		static constexpr auto VTABLE{ VTABLE::DownloadingPopUp };

		~DownloadingPopUp() override;  // 00

		// members
		std::uint8_t unk80[0x40];  // 80
	};
	static_assert(sizeof(DownloadingPopUp) == 0xC0);

	/**
	 * The top bar of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_topBar :
		public UI_bar  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_topBar };
		static constexpr auto VTABLE{ VTABLE::UI_topBar };

		~UI_topBar() override;  // 00

		// members
		std::uint8_t unk80[0x20];  // 80
	};
	static_assert(sizeof(UI_topBar) == 0xA0);

	/**
	 * The storage space bar of the Creations menu's load order page. It adds no fields. Only 1.11.240 has it.
	 */
	class __declspec(novtable) LoadOrder_SSB :
		public StorageSpaceBar  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadOrder_SSB };
		static constexpr auto VTABLE{ VTABLE::LoadOrder_SSB };

		~LoadOrder_SSB() override;  // 00
	};
	static_assert(sizeof(LoadOrder_SSB) == 0x110);

	/**
	 * The search results page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) SearchResultsPage :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SearchResultsPage };
		static constexpr auto VTABLE{ VTABLE::SearchResultsPage };

		~SearchResultsPage() override;  // 00

		// members
		std::uint8_t unk80[0xA0];  // 80
	};
	static_assert(sizeof(SearchResultsPage) == 0x120);

	/**
	 * The load order archive page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) LoadOrderArchive :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadOrderArchive };
		static constexpr auto VTABLE{ VTABLE::LoadOrderArchive };

		~LoadOrderArchive() override;  // 00

		// members
		std::uint8_t unk80[0xC0];  // 80
	};
	static_assert(sizeof(LoadOrderArchive) == 0x140);

	/**
	 * The filter side bar page of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) FilterSideBar :
		public UI_page  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::FilterSideBar };
		static constexpr auto VTABLE{ VTABLE::FilterSideBar };

		~FilterSideBar() override;  // 00

		// members
		std::uint8_t unk80[0x80];  // 80
	};
	static_assert(sizeof(FilterSideBar) == 0x100);

	/**
	 * A button of a Creations menu bar. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_BarButton :
		public UI_Button3  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_BarButton };
		static constexpr auto VTABLE{ VTABLE::UI_BarButton };

		~UI_BarButton() override;  // 00

		// members
		std::uint8_t unkC0[0x10];  // C0
	};
	static_assert(sizeof(UI_BarButton) == 0xD0);

	/**
	 * The "view all" entry of a Creations menu list. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) ViewAllEntry :
		public UI_listEntry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ViewAllEntry };
		static constexpr auto VTABLE{ VTABLE::ViewAllEntry };

		~ViewAllEntry() override;  // 00

		// members
		std::uint8_t unk190[0x10];  // 190
	};
	static_assert(sizeof(ViewAllEntry) == 0x1A0);

	/**
	 * The reload progress bar of the Creations menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) ReloadProgressBar :
		public UI_element  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ReloadProgressBar };
		static constexpr auto VTABLE{ VTABLE::ReloadProgressBar };

		~ReloadProgressBar() override;  // 00

		// add
		virtual void Unk_0E();  // 0E

		// members
		std::uint8_t unk70[0x190];  // 70
	};
	static_assert(sizeof(ReloadProgressBar) == 0x200);

	/**
	 * A horizontal scroll bar of the Creations menu. It adds no fields. Only 1.11.240 has it.
	 */
	class __declspec(novtable) ScrollBar_Horizontal :
		public ScrollBar  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ScrollBar_Horizontal };
		static constexpr auto VTABLE{ VTABLE::ScrollBar_Horizontal };

		~ScrollBar_Horizontal() override;  // 00
	};
	static_assert(sizeof(ScrollBar_Horizontal) == 0xA0);

	/**
	 * A bundle of creations in the Creations marketplace. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) MarketplaceBundleContent :
		public MarketplaceContent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MarketplaceBundleContent };
		static constexpr auto VTABLE{ VTABLE::MarketplaceBundleContent };

		~MarketplaceBundleContent() override;  // 00

		// members
		std::uint8_t unk130[0x8];  // 130
	};
	static_assert(sizeof(MarketplaceBundleContent) == 0x138);

	/**
	 * A collection of creations in the Creations marketplace. It adds no fields. Only 1.11.240 has it.
	 */
	class __declspec(novtable) MarketplaceContentCollection :
		public MarketplaceContent  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MarketplaceContentCollection };
		static constexpr auto VTABLE{ VTABLE::MarketplaceContentCollection };

		~MarketplaceContentCollection() override;  // 00
	};
	static_assert(sizeof(MarketplaceContentCollection) == 0x130);

	/**
	 * The producer of the Creations marketplace's data. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) MarketplaceDataProducer
	{
	public:
		static constexpr auto RTTI{ RTTI::MarketplaceDataProducer };
		static constexpr auto VTABLE{ VTABLE::MarketplaceDataProducer };

		virtual ~MarketplaceDataProducer();  // 00

		// members
		std::uint8_t unk08[0x70];  // 08
	};
	static_assert(sizeof(MarketplaceDataProducer) == 0x78);

	/**
	 * The singleton list of the installed creations, which listens for a game load. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) InstalledContent :
		public BSTEventSink<TESLoadGameEvent>,    // 00
		public BSTSingletonSDM<InstalledContent>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::InstalledContent };
		static constexpr auto VTABLE{ VTABLE::InstalledContent };

		~InstalledContent() override;  // 00

		// override (BSTEventSink<TESLoadGameEvent>)
		BSEventNotifyControl ProcessEvent(const TESLoadGameEvent& a_event, BSTEventSource<TESLoadGameEvent>* a_source) override;  // 01

		// members
		std::uint8_t unk09[0x4F];  // 09
	};
	static_assert(sizeof(InstalledContent) == 0x58);

	/**
	 * The message box callback asking whether to load a save made with another load order. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) LoadGameDifferentLoadOrderCallBack :
		public IMessageBoxCallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadGameDifferentLoadOrderCallBack };
		static constexpr auto VTABLE{ VTABLE::LoadGameDifferentLoadOrderCallBack };

		~LoadGameDifferentLoadOrderCallBack() override;  // 00

		// override (IMessageBoxCallback)
		void operator()(std::uint8_t a_buttonIdx) override;  // 01

		// members
		std::uint8_t unk10[0x58];  // 10
	};
	static_assert(sizeof(LoadGameDifferentLoadOrderCallBack) == 0x68);

	/**
	 * A button of the Creations menu (on UI_element2). Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_button2 :
		public UI_element2  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_button2 };
		static constexpr auto VTABLE{ VTABLE::UI_button2 };

		~UI_button2() override;  // 00

		// members
		std::uint8_t unk70[0x50];  // 70
	};
	static_assert(sizeof(UI_button2) == 0xC0);

	/**
	 * A text element of the Creations menu (on UI_element2). Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_Text2 :
		public UI_element2  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_Text2 };
		static constexpr auto VTABLE{ VTABLE::UI_Text2 };

		~UI_Text2() override;  // 00

		// members
		std::uint8_t unk70[0x90];  // 70
	};
	static_assert(sizeof(UI_Text2) == 0x100);

	/**
	 * An image element of the Creations menu (on UI_element2). Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_image2 :
		public UI_element2  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_image2 };
		static constexpr auto VTABLE{ VTABLE::UI_image2 };

		~UI_image2() override;  // 00

		// members
		std::uint8_t unk70[0x90];  // 70
	};
	static_assert(sizeof(UI_image2) == 0x100);

	/**
	 * A banner entry of a Creations menu list. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_bannerEntry :
		public UI_listEntry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_bannerEntry };
		static constexpr auto VTABLE{ VTABLE::UI_bannerEntry };

		~UI_bannerEntry() override;  // 00

		// members
		std::uint8_t unk190[0x70];  // 190
	};
	static_assert(sizeof(UI_bannerEntry) == 0x200);

	/**
	 * A Creation Club entry of the Creations menu's load order. It adds no fields. Only 1.11.240 has it.
	 */
	class __declspec(novtable) LoadOrderEntry_CC :
		public LoadOrderEntry  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::LoadOrderEntry_CC };
		static constexpr auto VTABLE{ VTABLE::LoadOrderEntry_CC };

		~LoadOrderEntry_CC() override;  // 00
	};
	static_assert(sizeof(LoadOrderEntry_CC) == 0x100);

	/**
	 * The message box callback shown when every creation is downloaded. Only 1.11.240 has it.
	 */
	class __declspec(novtable) allCreationsDownloadedCallback :
		public IMessageBoxCallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::allCreationsDownloadedCallback };
		static constexpr auto VTABLE{ VTABLE::allCreationsDownloadedCallback };

		~allCreationsDownloadedCallback() override;  // 00

		// override (IMessageBoxCallback)
		void operator()(std::uint8_t a_buttonIdx) override;  // 01
	};
	static_assert(sizeof(allCreationsDownloadedCallback) == 0x10);

	/**
	 * The message box callback of the Creations download prompt. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) DownloadDataPrompt_Callback :
		public IMessageBoxCallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::DownloadDataPrompt_Callback };
		static constexpr auto VTABLE{ VTABLE::DownloadDataPrompt_Callback };

		~DownloadDataPrompt_Callback() override;  // 00

		// override (IMessageBoxCallback)
		void operator()(std::uint8_t a_buttonIdx) override;  // 01

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(DownloadDataPrompt_Callback) == 0x20);

	/**
	 * The thread that makes the Creations menu's images. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) ImageCreationThread :
		public BSTaskThread  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ImageCreationThread };
		static constexpr auto VTABLE{ VTABLE::ImageCreationThread };

		~ImageCreationThread() override;  // 00

		// members
		std::uint8_t unk98[0xA8];  // 98
	};
	static_assert(sizeof(ImageCreationThread) == 0x140);

	/**
	 * The message box callback confirming a reset of the Creations downloads. Only 1.11.240 has it.
	 */
	class __declspec(novtable) downloadConfirmResetCallback :
		public IMessageBoxCallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::downloadConfirmResetCallback };
		static constexpr auto VTABLE{ VTABLE::downloadConfirmResetCallback };

		~downloadConfirmResetCallback() override;  // 00

		// override (IMessageBoxCallback)
		void operator()(std::uint8_t a_buttonIdx) override;  // 01
	};
	static_assert(sizeof(downloadConfirmResetCallback) == 0x10);

	/**
	 * An image element of the Creations menu (on UI_image). It adds no fields. Only 1.11.240 has it.
	 */
	class __declspec(novtable) UI_image3 :
		public UI_image  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_image3 };
		static constexpr auto VTABLE{ VTABLE::UI_image3 };

		~UI_image3() override;  // 00
	};
	static_assert(sizeof(UI_image3) == 0x100);

	/**
	 * A text element of the Creations menu (on UI_Text). Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) UI_Text3 :
		public UI_Text  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::UI_Text3 };
		static constexpr auto VTABLE{ VTABLE::UI_Text3 };

		~UI_Text3() override;  // 00

		// members
		std::uint8_t unk100[0x20];  // 100
	};
	static_assert(sizeof(UI_Text3) == 0x120);

	/**
	 * The Creations marketplace menu. Only 1.11.240 has it. Its fields are not mapped.
	 */
	class __declspec(novtable) MarketplaceMenu :
		public GameMenuBase,                     // 00
		public BSTEventSink<MenuOpenCloseEvent>  // E0
	{
	public:
		static constexpr auto RTTI{ RTTI::MarketplaceMenu };
		static constexpr auto VTABLE{ VTABLE::MarketplaceMenu };

		class errorCallback;

		// override (BSTEventSink<MenuOpenCloseEvent>)
		BSEventNotifyControl ProcessEvent(const MenuOpenCloseEvent& a_event, BSTEventSource<MenuOpenCloseEvent>* a_source) override;  // 01

		// members
		std::uint8_t unkE8[0x20];  // E8
	};
	static_assert(sizeof(MarketplaceMenu) == 0x108);

	/**
	 * An IMessageBoxCallback of the engine's. It adds no fields. Only 1.11 has it.
	 */
	class __declspec(novtable) MarketplaceMenu::errorCallback :
		public IMessageBoxCallback  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::MarketplaceMenu__errorCallback };
		static constexpr auto VTABLE{ VTABLE::MarketplaceMenu__errorCallback };

		// override (IMessageBoxCallback)
		~errorCallback() override;                           // 00
		void operator()(std::uint8_t a_buttonIdx) override;  // 01
	};
	static_assert(sizeof(MarketplaceMenu::errorCallback) == 0x10);
}
