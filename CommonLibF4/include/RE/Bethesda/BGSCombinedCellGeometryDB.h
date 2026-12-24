#pragma once

#include "RE/Bethesda/Archive2.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	namespace BGSCombinedCellGeometryDB
	{
		/**
		 * A BSTEventSink of the engine's. Its fields are not mapped.
		 */
		class __declspec(novtable) CDX :
			public BSTEventSink<BSResource::Archive2::ClearRegistryEvent>,  // 00
			public BSTSingletonSDM<BGSCombinedCellGeometryDB::CDX>          // 08
		{
		public:
			static constexpr auto RTTI{ RTTI::BGSCombinedCellGeometryDB__CDX };
			static constexpr auto VTABLE{ VTABLE::BGSCombinedCellGeometryDB__CDX };

			// members
			std::uint8_t unk09[0x2F];  // 09
		};
		static_assert(sizeof(CDX) == 0x38);
	}
}
