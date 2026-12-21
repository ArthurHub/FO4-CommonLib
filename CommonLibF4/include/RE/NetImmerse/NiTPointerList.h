#pragma once

#include "RE/NetImmerse/NiTPointerAllocator.h"
#include "RE/NetImmerse/NiTPointerListBase.h"

namespace RE
{
	template <class T>
	class NiTPointerList :
		public NiTPointerListBase<NiTPointerAllocator<std::uintptr_t>, T>  // 00
	{
	public:
	};
	static_assert(sizeof(NiTPointerList<void*>) == 0x18);
}
