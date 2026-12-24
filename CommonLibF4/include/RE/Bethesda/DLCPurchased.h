#pragma once

#include "RE/Bethesda/MessageMenuManager.h"

namespace RE
{
	namespace DLCPurchased
	{
		/**
		 * The message box callback that offers to visit the Creation Club after a purchase. Only 1.11.240 has it. It
		 * adds no fields.
		 */
		class __declspec(novtable) OpenVisitCreationClubCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::DLCPurchased__OpenVisitCreationClubCallback };
			static constexpr auto VTABLE{ VTABLE::DLCPurchased__OpenVisitCreationClubCallback };

			~OpenVisitCreationClubCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(OpenVisitCreationClubCallback) == 0x10);

		/**
		 * The message box callback of the purchased-DLC dialog. Only 1.11.240 has it. It adds no fields.
		 */
		class __declspec(novtable) PurchasedDLCDialogCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::DLCPurchased__PurchasedDLCDialogCallback };
			static constexpr auto VTABLE{ VTABLE::DLCPurchased__PurchasedDLCDialogCallback };

			~PurchasedDLCDialogCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(PurchasedDLCDialogCallback) == 0x10);
	}
}
