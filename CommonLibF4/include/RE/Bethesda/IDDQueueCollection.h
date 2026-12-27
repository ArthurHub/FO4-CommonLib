#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/BSTSingleton.h"

namespace RE
{
	/**
	 * The queues of what is loaded with a priority by its distance.
	 */
	class __declspec(novtable) IDDQueueCollection :
		public BSTSingletonExplicit<IDDQueueCollection>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IDDQueueCollection };
		static constexpr auto VTABLE{ VTABLE::IDDQueueCollection };

		// add
		virtual void Unk_00() = 0;  // 00

		// members
		BSTArray<void*> queues;  // 08
	};
	static_assert(sizeof(IDDQueueCollection) == 0x20);
}
