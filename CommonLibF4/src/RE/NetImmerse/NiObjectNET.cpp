#include "RE/NetImmerse/NiObjectNET.h"

#include "RE/NetImmerse/NiTimeController.h"

namespace RE
{
	NiObjectNET::NiObjectNET() { stl::emplace_vtable(this); }

	NiObjectNET::~NiObjectNET() {}

	NiExtraData* NiObjectNET::GetExtraData(BSFixedString a_key) const noexcept
	{
		return extra ? extra->FindExtra(a_key) : nullptr;
	}
	// NOLINT(modernize-use-equals-default)
}
