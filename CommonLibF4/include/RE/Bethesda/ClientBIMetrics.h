#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	struct BSSysMonFrameCaptured;

	namespace ClientBIMetrics
	{
		namespace HeartBeat
		{
			/**
			 * The telemetry heartbeat's sink of captured frame statistics, a singleton. Only 1.11.240 has it. Its
			 * fields are not mapped.
			 */
			class __declspec(novtable) EventSink :
				public BSTEventSink<BSSysMonFrameCaptured>,                    // 00
				public BSTSingletonSDM<ClientBIMetrics::HeartBeat::EventSink>  // 08
			{
			public:
				static constexpr auto RTTI{ RTTI::ClientBIMetrics__HeartBeat__EventSink };
				static constexpr auto VTABLE{ VTABLE::ClientBIMetrics__HeartBeat__EventSink };

				~EventSink() override;  // 00

				// override (BSTEventSink<BSSysMonFrameCaptured>)
				BSEventNotifyControl ProcessEvent(const BSSysMonFrameCaptured& a_event, BSTEventSource<BSSysMonFrameCaptured>* a_source) override;  // 01

				// members
				std::uint8_t unk09[0x7];  // 09
			};
			static_assert(sizeof(EventSink) == 0x10);
		}

		namespace PrebuiltHTTPSPost
		{
			/**
			 * The interface of the telemetry's HTTPS post. Its 1.11.240 vtable has no Address Library ID. Only
			 * 1.11.240 has it. It adds no fields.
			 */
			class __declspec(novtable) Implementation
			{
			public:
				static constexpr auto RTTI{ RTTI::ClientBIMetrics__PrebuiltHTTPSPost__Implementation };

				virtual ~Implementation();  // 00

				// add
				virtual void Unk_01() = 0;  // 01
				virtual void Unk_02() = 0;  // 02
				virtual void Unk_03() = 0;  // 03
			};
			static_assert(sizeof(Implementation) == 0x8);
		}
	}

	namespace ClientBIPrebuiltHTTPSPostPrivate
	{
		/**
		 * The telemetry's HTTPS post through curl. Only 1.11.240 has it. Its fields are not mapped.
		 */
		class __declspec(novtable) CurlHTTPSPost :
			public ClientBIMetrics::PrebuiltHTTPSPost::Implementation  // 00
		{
		public:
			static constexpr auto RTTI{ RTTI::ClientBIPrebuiltHTTPSPostPrivate__CurlHTTPSPost };
			static constexpr auto VTABLE{ VTABLE::ClientBIPrebuiltHTTPSPostPrivate__CurlHTTPSPost };

			~CurlHTTPSPost() override;  // 00

			// members
			std::uint8_t unk08[0x8];  // 08
		};
		static_assert(sizeof(CurlHTTPSPost) == 0x10);
	}
}
