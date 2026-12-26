#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkaFootstepAnalysisInfo;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaFootstepAnalysisInfoContainer :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaFootstepAnalysisInfoContainer };
		static constexpr auto VTABLE{ VTABLE::hkaFootstepAnalysisInfoContainer };

		// members
		hkArray<hkaFootstepAnalysisInfo*> previewInfo;  // 10
	};
	static_assert(sizeof(hkaFootstepAnalysisInfoContainer) == 0x20);
}
