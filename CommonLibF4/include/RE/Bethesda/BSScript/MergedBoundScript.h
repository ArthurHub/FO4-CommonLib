#pragma once

#include "RE/Bethesda/BSContainer.h"
#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSLock.h"
#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTEvent.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/BSTTuple.h"
#include "RE/Bethesda/MemoryManager.h"

namespace RE
{
	namespace BSScript
	{
		class BoundScript;  // stub

		class MergedBoundScript
		{
		public:
			// members
			BSTSmartPointer<BoundScript> childScript;   // 00
			BSTSmartPointer<BoundScript> parentScript;  // 08
		};
		static_assert(sizeof(MergedBoundScript) == 0x10);

		/**
		 * A script on a form with the values its properties were given in the plugin.
		 */
		class BoundScript
		{
		public:
			/**
			 * Frees the values of the properties and leaves none.
			 */
			void ClearProperties()
			{
				using func_t = decltype(&BoundScript::ClearProperties);
				static REL::Relocation<func_t> func{ REL::RelocationID(1314501, 2314644) };  // VR: checked
				return func(this);
			}

			// members
			std::uint32_t refCount;                  // 00
			BSFixedString type;                      // 08 - the script's name
			std::uint32_t diffTypeAndPropertyCount;  // 10 - the low 3 bits: how it differs from the same script of the parent form; the rest: the number of properties, which follow at 18, each 0x20 bytes and its name first
		};
	}
}
