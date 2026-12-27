#pragma once

#include "RE/Scaleform/Kernel/SF_MemoryHeap.h"
#include "RE/Scaleform/Kernel/SF_SysAlloc.h"

namespace RE::Scaleform
{
	class System;

	class System
	{
	public:
		/**
		 * Makes Scaleform's global heap, unless it is there: the game does it at the start.
		 */
		static void Init(const MemoryHeap::HeapDesc& a_root, SysAllocBase* a_allocator)
		{
			using func_t = decltype(&System::Init);
			static REL::Relocation<func_t> func{ REL::RelocationID(303712, 2284709) };  // VR: checked
			return func(a_root, a_allocator);
		}
	};
	static_assert(std::is_empty_v<System>);
}
