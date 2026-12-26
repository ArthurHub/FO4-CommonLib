#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkbBehaviorGraph;
	class hkbGenerator;

	/**
	 * A hkReferencedObject of the engine's.
	 */
	class __declspec(novtable) hkbSetBehaviorCommand :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSetBehaviorCommand };
		static constexpr auto VTABLE{ VTABLE::hkbSetBehaviorCommand };

		// members
		std::uint64_t              characterId;          // 10
		hkRefPtr<hkbBehaviorGraph> behavior;             // 18
		hkRefPtr<hkbGenerator>     rootGenerator;        // 20
		hkArray<hkbBehaviorGraph*> referencedBehaviors;  // 28
		std::int32_t               startStateIndex;      // 38
		hkBool                     randomizeSimulation;  // 3C
		std::int32_t               padding;              // 40
	};
	static_assert(sizeof(hkbSetBehaviorCommand) == 0x48);
}
