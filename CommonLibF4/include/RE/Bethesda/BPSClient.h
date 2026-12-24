#pragma once

#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	namespace bps
	{
		namespace client
		{
			/**
			 * The interface of a Bethesda platform services request. Only 1.11.240 has it. It adds no fields.
			 */
			class __declspec(novtable) BaseRequestImpl
			{
			public:
				static constexpr auto RTTI{ RTTI::bps__client__BaseRequestImpl };
				static constexpr auto VTABLE{ VTABLE::bps__client__BaseRequestImpl };

				virtual ~BaseRequestImpl();  // 00

				// add
				virtual void Unk_01() = 0;  // 01
				virtual void Unk_02() = 0;  // 02
				virtual void Unk_03() = 0;  // 03
				virtual void Unk_04() = 0;  // 04
				virtual void Unk_05() = 0;  // 05
				virtual void Unk_06() = 0;  // 06
				virtual void Unk_07() = 0;  // 07
			};
			static_assert(sizeof(BaseRequestImpl) == 0x8);

			/**
			 * The Bethesda platform services client, a singleton. Only 1.11.240 has it. Its fields are not mapped.
			 */
			class __declspec(novtable) Services :
				public BSTSingletonSDM<bps::client::Services>  // 08
			{
			public:
				static constexpr auto RTTI{ RTTI::bps__client__Services };
				static constexpr auto VTABLE{ VTABLE::bps__client__Services };

				virtual ~Services();  // 00

				// members
				std::uint8_t unk09[0x197];  // 09
			};
			static_assert(sizeof(Services) == 0x1A0);
		}
	}
}
