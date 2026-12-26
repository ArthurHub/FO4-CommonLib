#pragma once

#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hknpConstraintId.h"

namespace RE
{
	class hknpWorld;
	struct hknpConstraint;

	/**
	 * The world's constraints. A free slot of the buffer has 0x7FFFFFFF as its first body.
	 */
	class hknpConstraintManager
	{
	public:
		/**
		 * Takes a free slot, zeroed: what hknpWorld::CreateConstraint starts with. None when the table is full, which the engine
		 * also warns of: RelocateConstraintBuffer makes it larger.
		 */
		[[nodiscard]] hknpConstraintId AllocateConstraint()
		{
			using func_t = hknpConstraintId* (*)(hknpConstraintManager*, hknpConstraintId*);
			static REL::Relocation<func_t> func{ REL::RelocationID(1074576, 2258794) };  // VR: checked
			hknpConstraintId               id{};
			func(this, &id);
			return id;
		}

		/**
		 * Moves the table into a_buffer (a_capacity slots of 0x38 bytes, the caller's to free) or, with null, into one of the
		 * Havok heap that the engine owns. False, and nothing moved, when a constraint in use has an index past the new end.
		 * Pointers into the old table are dead afterwards. Not during a physics step.
		 */
		bool RelocateConstraintBuffer(hknpConstraint* a_buffer, std::uint32_t a_capacity)
		{
			using func_t = hkBool* (*)(hknpConstraintManager*, hkBool*, hknpConstraint*, std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(929337, 2258793) };  // VR: checked
			hkBool                         moved{ false };
			func(this, &moved, a_buffer, a_capacity);
			return moved;
		}

		// members
		hknpWorld*       world;                        // 00
		hknpConstraint*  constraintBuffer;             // 08
		std::uint32_t    capacity;                     // 10
		hkBool           constraintBufferIsUserOwned;  // 14
		hknpConstraintId firstDestroyedConstraintId;   // 18
		hknpConstraintId firstFreeConstraintId;        // 1C
		std::uint32_t    numAllocatedConstraints;      // 20
		std::uint32_t    numDestroyedConstraints;      // 24
		hknpConstraintId peakConstraintId;             // 28 - the highest one in use so far
	};
	static_assert(sizeof(hknpConstraintManager) == 0x30);
}
