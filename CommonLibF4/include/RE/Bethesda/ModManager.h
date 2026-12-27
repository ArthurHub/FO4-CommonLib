#pragma once

#include "RE/Bethesda/MessageMenuManager.h"

namespace RE
{
	namespace ModManager
	{
		/**
		 * The base of the mod manager's queued Bethesda.net requests. 1.10.163, 1.10.984 and 1.11.240 have it (VR:
		 * ModManager_Priv::AsyncModRequest). Its fields are not mapped.
		 */
		class __declspec(novtable) AsyncModRequest
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__AsyncModRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager__AsyncModRequest };

			virtual ~AsyncModRequest();  // 00

			// members
			std::uint8_t unk08[0x18];  // 08
		};
		static_assert(sizeof(AsyncModRequest) == 0x20);

		/**
		 * The mod manager's search of a mod category. Only 1.10.163, 1.10.984 and 1.11.240 have it. Its fields are
		 * not mapped.
		 */
		class __declspec(novtable) CategorySearchRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__CategorySearchRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager__CategorySearchRequest };

			~CategorySearchRequest() override;  // 00

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(CategorySearchRequest) == 0x40);

		/**
		 * The mod manager's download of a mod's image. Only 1.10.163, 1.10.984 and 1.11.240 have it. Its fields are
		 * not mapped.
		 */
		class __declspec(novtable) DownloadImageRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__DownloadImageRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager__DownloadImageRequest };

			~DownloadImageRequest() override;  // 00

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(DownloadImageRequest) == 0x40);

		/**
		 * The mod manager's download of a mod. Only 1.10.163, 1.10.984 and 1.11.240 have it. Its fields are not
		 * mapped.
		 */
		class __declspec(novtable) DownloadModRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__DownloadModRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager__DownloadModRequest };

			~DownloadModRequest() override;  // 00

			// members
			std::uint8_t unk20[0x10];  // 20
		};
		static_assert(sizeof(DownloadModRequest) == 0x30);

		/**
		 * A mod manager request that answers an integer. Only 1.10.163, 1.10.984 and 1.11.240 have it. Its fields are
		 * not mapped.
		 */
		class __declspec(novtable) GetIntRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__GetIntRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager__GetIntRequest };

			~GetIntRequest() override;  // 00

			// members
			std::uint8_t unk20[0x8];  // 20
		};
		static_assert(sizeof(GetIntRequest) == 0x28);

		/**
		 * A mod manager request that answers into a saved Scaleform value. Only 1.10.163, 1.10.984 and 1.11.240 have
		 * it. Its fields are not mapped.
		 */
		class __declspec(novtable) SavedGFxValueRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__SavedGFxValueRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager__SavedGFxValueRequest };

			~SavedGFxValueRequest() override;  // 00

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(SavedGFxValueRequest) == 0x40);

		/**
		 * A mod manager request that takes two strings. Only 1.10.163, 1.10.984 and 1.11.240 have it. Its fields are
		 * not mapped.
		 */
		class __declspec(novtable) StringStringRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__StringStringRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager__StringStringRequest };

			~StringStringRequest() override;  // 00

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(StringStringRequest) == 0x40);

		/**
		 * The message box callback that confirms closing the mod manager. Only 1.10.163, 1.10.984 and 1.11.240 have
		 * it. It adds no fields.
		 */
		class __declspec(novtable) CloseModManager_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__CloseModManager_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager__CloseModManager_ConfirmCallback };

			~CloseModManager_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(CloseModManager_ConfirmCallback) == 0x10);

		/**
		 * The message box callback that confirms deleting every mod. Only 1.10.163, 1.10.984 and 1.11.240 have it. It
		 * adds no fields.
		 */
		class __declspec(novtable) DeleteAllMods_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__DeleteAllMods_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager__DeleteAllMods_ConfirmCallback };

			~DeleteAllMods_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(DeleteAllMods_ConfirmCallback) == 0x10);

		/**
		 * The message box callback that confirms deleting a mod from the library. Only 1.10.163, 1.10.984 and
		 * 1.11.240 have it. Its fields are not mapped.
		 */
		class __declspec(novtable) DeleteLibraryMod_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__DeleteLibraryMod_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager__DeleteLibraryMod_ConfirmCallback };

			~DeleteLibraryMod_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(DeleteLibraryMod_ConfirmCallback) == 0x30);

		/**
		 * The message box callback that confirms deleting a mod. Only 1.10.163, 1.10.984 and 1.11.240 have it. Its
		 * fields are not mapped.
		 */
		class __declspec(novtable) DeleteMod_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__DeleteMod_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager__DeleteMod_ConfirmCallback };

			~DeleteMod_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(DeleteMod_ConfirmCallback) == 0x30);

		/**
		 * The message box callback of a mod manager error. Only 1.11.240 has it. It adds no fields.
		 */
		class __declspec(novtable) ErrorMessageCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__ErrorMessageCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager__ErrorMessageCallback };

			~ErrorMessageCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(ErrorMessageCallback) == 0x10);

		/**
		 * The message box callback that confirms the reset after the mods changed. Only 1.10.163, 1.10.984 and
		 * 1.11.240 have it. It adds no fields.
		 */
		class __declspec(novtable) ModsChanged_ConfirmResetCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__ModsChanged_ConfirmResetCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager__ModsChanged_ConfirmResetCallback };

			~ModsChanged_ConfirmResetCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(ModsChanged_ConfirmResetCallback) == 0x10);

		/**
		 * The message box callback that picks the category of a mod report. Only 1.10.163, 1.10.984 and 1.11.240 have
		 * it. Its fields are not mapped.
		 */
		class __declspec(novtable) ReportMod_CategoryCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__ReportMod_CategoryCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager__ReportMod_CategoryCallback };

			~ReportMod_CategoryCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(ReportMod_CategoryCallback) == 0x30);

		/**
		 * The message box callback that confirms a mod report. Only 1.10.163, 1.10.984 and 1.11.240 have it. Its
		 * fields are not mapped.
		 */
		class __declspec(novtable) ReportMod_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__ReportMod_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager__ReportMod_ConfirmCallback };

			~ReportMod_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(ReportMod_ConfirmCallback) == 0x30);

		namespace serverStatus
		{
			/**
			 * The message box callback of the Bethesda.net server status dialog. Only 1.10.984 and 1.11.240 have it.
			 * It adds no fields.
			 */
			class __declspec(novtable) ServerStatusDialogCallback :
				public IMessageBoxCallback  // 00
			{
			public:
				static constexpr auto RTTI{ RTTI::ModManager__serverStatus__ServerStatusDialogCallback };
				static constexpr auto VTABLE{ VTABLE::ModManager__serverStatus__ServerStatusDialogCallback };

				~ServerStatusDialogCallback() override;  // 00

				// override (IMessageBoxCallback)
				void operator()(std::uint8_t a_buttonIdx) override;  // 01
			};
			static_assert(sizeof(ServerStatusDialogCallback) == 0x10);
		}
	}

	namespace ModManager_Priv
	{
		/**
		 * The base of the mod manager's queued Bethesda.net requests. VR has it (1.10.x and 1.11.x:
		 * ModManager::AsyncModRequest). Its fields are not mapped.
		 */
		class __declspec(novtable) AsyncModRequest
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__AsyncModRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__AsyncModRequest };

			virtual ~AsyncModRequest();  // 00

			// members
			std::uint8_t unk08[0x18];  // 08
		};
		static_assert(sizeof(AsyncModRequest) == 0x20);

		/**
		 * The mod manager's search of a mod category. Only VR has it. Its fields are not mapped.
		 */
		class __declspec(novtable) CategorySearchRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__CategorySearchRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__CategorySearchRequest };

			~CategorySearchRequest() override;  // 00

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(CategorySearchRequest) == 0x40);

		/**
		 * The mod manager's download of a mod's image. Only VR has it. Its fields are not mapped.
		 */
		class __declspec(novtable) DownloadImageRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__DownloadImageRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__DownloadImageRequest };

			~DownloadImageRequest() override;  // 00

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(DownloadImageRequest) == 0x40);

		/**
		 * The mod manager's download of a mod. Only VR has it. Its fields are not mapped.
		 */
		class __declspec(novtable) DownloadModRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__DownloadModRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__DownloadModRequest };

			~DownloadModRequest() override;  // 00

			// members
			std::uint8_t unk20[0x10];  // 20
		};
		static_assert(sizeof(DownloadModRequest) == 0x30);

		/**
		 * The mod manager's request for a mod's details. Only VR has it. Its fields are not mapped.
		 */
		class __declspec(novtable) GetDetailsRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__GetDetailsRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__GetDetailsRequest };

			~GetDetailsRequest() override;  // 00

			// members
			std::uint8_t unk20[0x108];  // 20
		};
		static_assert(sizeof(GetDetailsRequest) == 0x128);

		/**
		 * The message box callback that confirms closing the mod manager. Only VR has it. It adds no fields.
		 */
		class __declspec(novtable) CloseModManager_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__CloseModManager_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__CloseModManager_ConfirmCallback };

			~CloseModManager_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(CloseModManager_ConfirmCallback) == 0x10);

		/**
		 * The message box callback that confirms deleting every mod. Only VR has it. It adds no fields.
		 */
		class __declspec(novtable) DeleteAllMods_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__DeleteAllMods_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__DeleteAllMods_ConfirmCallback };

			~DeleteAllMods_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(DeleteAllMods_ConfirmCallback) == 0x10);

		/**
		 * The message box callback that confirms deleting a mod from the library. Only VR has it. Its fields are not
		 * mapped.
		 */
		class __declspec(novtable) DeleteLibraryMod_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__DeleteLibraryMod_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__DeleteLibraryMod_ConfirmCallback };

			~DeleteLibraryMod_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(DeleteLibraryMod_ConfirmCallback) == 0x30);

		/**
		 * The message box callback that confirms deleting a mod. Only VR has it. Its fields are not mapped.
		 */
		class __declspec(novtable) DeleteMod_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__DeleteMod_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__DeleteMod_ConfirmCallback };

			~DeleteMod_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(DeleteMod_ConfirmCallback) == 0x30);

		/**
		 * The message box callback that confirms the reset after the mods changed. Only VR has it. It adds no fields.
		 */
		class __declspec(novtable) ModsChanged_ConfirmResetCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__ModsChanged_ConfirmResetCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__ModsChanged_ConfirmResetCallback };

			~ModsChanged_ConfirmResetCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(ModsChanged_ConfirmResetCallback) == 0x10);

		/**
		 * The message box callback that picks the category of a mod report. Only VR has it. Its fields are not
		 * mapped.
		 */
		class __declspec(novtable) ReportMod_CategoryCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__ReportMod_CategoryCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__ReportMod_CategoryCallback };

			~ReportMod_CategoryCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(ReportMod_CategoryCallback) == 0x30);

		/**
		 * The message box callback that confirms a mod report. Only VR has it. Its fields are not mapped.
		 */
		class __declspec(novtable) ReportMod_ConfirmCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager_Priv__ReportMod_ConfirmCallback };
			static constexpr auto VTABLE{ VTABLE::ModManager_Priv__ReportMod_ConfirmCallback };

			~ReportMod_ConfirmCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01

			// members
			std::uint8_t unk10[0x20];  // 10
		};
		static_assert(sizeof(ReportMod_ConfirmCallback) == 0x30);
	}

	namespace ModManager
	{
		/**
		 * An AsyncModRequest of the engine's. Its fields are not mapped. VR does not have it. It is 0x190 bytes on 1.10.984.
		 * It is 0x2B8 bytes on 1.11. The declared size is the smaller one.
		 */
		class __declspec(novtable) GetDetailsRequest :
			public ModManager::AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ModManager__GetDetailsRequest };
			static constexpr auto VTABLE{ VTABLE::ModManager__GetDetailsRequest };

			// override (ModManager::AsyncModRequest)
			~GetDetailsRequest() override;  // 00

			// members
			std::uint8_t unk20[0x160];  // 20
		};
		static_assert(sizeof(GetDetailsRequest) == 0x180);
	}
}
