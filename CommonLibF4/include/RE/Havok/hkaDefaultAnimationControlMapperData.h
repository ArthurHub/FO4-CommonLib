#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkaSkeletonMapper;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkaDefaultAnimationControlMapperData :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkaDefaultAnimationControlMapperData };
		static constexpr auto VTABLE{ VTABLE::hkaDefaultAnimationControlMapperData };

		// members
		const hkaSkeletonMapper* mapper;             // 10
		hkArray<std::int16_t>    sourceBoneToTrack;  // 18
		hkArray<std::int16_t>    targetBoneToTrack;  // 28
		hkArray<std::int16_t>    targetTrackToBone;  // 38
	};
	static_assert(sizeof(hkaDefaultAnimationControlMapperData) == 0x48);
}
