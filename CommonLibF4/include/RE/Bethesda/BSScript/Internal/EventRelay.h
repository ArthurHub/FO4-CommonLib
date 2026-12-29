#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	namespace BSScript
	{
		class Object;

		namespace Internal
		{
			class EventRelay :
				public BSIntrusiveRefCounted  // 00
			{
			public:
				F4_HEAP_REDEFINE_NEW(EventRelay);

				struct TargetList :
					public BSIntrusiveRefCounted  // 00
				{
				public:
					F4_HEAP_REDEFINE_NEW(TargetList);

					// members
					BSTSet<BSTSmartPointer<Object>> targets;  // 00
				};
				static_assert(sizeof(TargetList) == 0x38);

				// members
				BSTHashMap<BSFixedString, BSTSmartPointer<TargetList>> events;  // 00
			};
			static_assert(sizeof(EventRelay) == 0x38);
		}
	}
}
