#pragma once

#include "RE/Havok/hkHandle.h"

namespace RE
{
	struct hknpConstraintIdDiscriminant
	{};
	static_assert(std::is_empty_v<hknpConstraintIdDiscriminant>);

	/**
	 * A constraint's index in the world's constraint manager. 0x7FFFFFFF is none.
	 */
	struct hknpConstraintId :
		public hkHandle<std::uint32_t, 0x7FFF'FFFF, hknpConstraintIdDiscriminant>
	{};
	static_assert(sizeof(hknpConstraintId) == 0x4);
}
