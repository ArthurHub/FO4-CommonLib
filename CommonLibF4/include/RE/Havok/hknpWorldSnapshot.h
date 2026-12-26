#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkStringPtr.h"
#include "RE/Havok/hknpWorldCinfo.h"

namespace RE
{
	struct hknpBody;
	struct hknpConstraintCinfo;
	struct hknpMotion;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hknpWorldSnapshot :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpWorldSnapshot };
		static constexpr auto VTABLE{ VTABLE::hknpWorldSnapshot };

		// members
		hknpWorldCinfo               worldCinfo;   // 10
		hkArray<hknpBody>            bodies;       // 110
		hkArray<hkStringPtr>         bodyNames;    // 120
		hkArray<hknpMotion>          motions;      // 130
		hkArray<hknpConstraintCinfo> constraints;  // 140
	};
	static_assert(sizeof(hknpWorldSnapshot) == 0x150);
}
