#pragma once

#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/Events.h"

namespace RE
{
	namespace BSResource::SDirectory2
	{
		/**
		 * A BSTEventSink of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) ThreadCursor :
			public BSTEventSink<BSThreadEvent::ThreadEvent>,               // 00
			public BSTSingletonSDM<BSResource::SDirectory2::ThreadCursor>  // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::BSResource__SDirectory2__ThreadCursor };
			static constexpr auto VTABLE{ VTABLE::BSResource__SDirectory2__ThreadCursor };

			// members
			std::uint8_t unk09[0x27];  // 09
		};
		static_assert(sizeof(ThreadCursor) == 0x30);
	}
}
