#pragma once

#include "RE/Bethesda/MessageMenuManager.h"

namespace RE
{
	namespace LoginPortal
	{
		/**
		 * The base of the Bethesda.net login portal's queued requests. Only 1.11.240 has it. Its fields are not
		 * mapped.
		 */
		class __declspec(novtable) AsyncModRequest
		{
		public:
			static constexpr auto RTTI{ RTTI::LoginPortal__AsyncModRequest };
			static constexpr auto VTABLE{ VTABLE::LoginPortal__AsyncModRequest };

			virtual ~AsyncModRequest();  // 00

			// members
			std::uint8_t unk08[0x18];  // 08
		};
		static_assert(sizeof(AsyncModRequest) == 0x20);

		/**
		 * A login portal request that answers an integer. Only 1.11.240 has it. Its fields are not mapped.
		 */
		class __declspec(novtable) GetIntRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LoginPortal__GetIntRequest };
			static constexpr auto VTABLE{ VTABLE::LoginPortal__GetIntRequest };

			~GetIntRequest() override;  // 00

			// members
			std::uint8_t unk20[0x8];  // 20
		};
		static_assert(sizeof(GetIntRequest) == 0x28);

		/**
		 * A login portal request that answers into a saved Scaleform value. Only 1.11.240 has it. Its fields are not
		 * mapped.
		 */
		class __declspec(novtable) SavedGFxValueRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LoginPortal__SavedGFxValueRequest };
			static constexpr auto VTABLE{ VTABLE::LoginPortal__SavedGFxValueRequest };

			~SavedGFxValueRequest() override;  // 00

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(SavedGFxValueRequest) == 0x40);

		/**
		 * A login portal request that takes two strings. Only 1.11.240 has it. Its fields are not mapped.
		 */
		class __declspec(novtable) StringStringRequest :
			public AsyncModRequest  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LoginPortal__StringStringRequest };
			static constexpr auto VTABLE{ VTABLE::LoginPortal__StringStringRequest };

			~StringStringRequest() override;  // 00

			// members
			std::uint8_t unk20[0x20];  // 20
		};
		static_assert(sizeof(StringStringRequest) == 0x40);

		/**
		 * The message box callback of a login portal error. Only 1.11.240 has it. It adds no fields.
		 */
		class __declspec(novtable) ErrorMessageCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::LoginPortal__ErrorMessageCallback };
			static constexpr auto VTABLE{ VTABLE::LoginPortal__ErrorMessageCallback };

			~ErrorMessageCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(ErrorMessageCallback) == 0x10);

		namespace serverStatus
		{
			/**
			 * The message box callback of the login portal's server status dialog. Only 1.11.240 has it. It adds no
			 * fields.
			 */
			class __declspec(novtable) ServerStatusDialogCallback :
				public IMessageBoxCallback  // 00
			{
			public:
				static constexpr auto RTTI{ RTTI::LoginPortal__serverStatus__ServerStatusDialogCallback };
				static constexpr auto VTABLE{ VTABLE::LoginPortal__serverStatus__ServerStatusDialogCallback };

				~ServerStatusDialogCallback() override;  // 00

				// override (IMessageBoxCallback)
				void operator()(std::uint8_t a_buttonIdx) override;  // 01
			};
			static_assert(sizeof(ServerStatusDialogCallback) == 0x10);
		}
	}
}
