#pragma once

#include "RE/Bethesda/MessageMenuManager.h"

namespace RE
{
	namespace BNETSystem
	{
		/**
		 * The message box callback that confirms Bethesda.net's reset. Only 1.11.240 has it. It adds no fields.
		 */
		class __declspec(novtable) ConfirmResetCallback :
			public IMessageBoxCallback  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::BNETSystem__ConfirmResetCallback };
			static constexpr auto VTABLE{ VTABLE::BNETSystem__ConfirmResetCallback };

			~ConfirmResetCallback() override;  // 00

			// override (IMessageBoxCallback)
			void operator()(std::uint8_t a_buttonIdx) override;  // 01
		};
		static_assert(sizeof(ConfirmResetCallback) == 0x10);
	}
}
