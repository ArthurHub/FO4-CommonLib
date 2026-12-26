#pragma once

#include "RE/Havok/hkRefPtr.h"
#include "RE/Havok/hknpCollisionFilter.h"
#include "RE/Havok/hknpCollisionFlags.h"

namespace RE
{
	class hknpCollisionDetector;
	class hknpConstraintSolver;
	class hknpModifier;
	class hknpWeldingModifier;

	/**
	 * A world's modifiers by the callback they want, its constraint solvers and collision detectors, and its collision
	 * filter: hknpWorld::modifierManager.
	 */
	class hknpModifierManager
	{
	public:
		/**
		 * The callbacks of hknpModifier, by the bit that its second virtual (the mask of callbacks it wants) has for them.
		 */
		enum class Callback : std::uint32_t
		{
			kManifoldCreatedOrDestroyed = 0,
			kManifoldProcess = 1,
			kPostContactJacobianSetup = 2,
			kPostContactJacobianReused = 3,
			kPostContactSolve = 4,
			kPostContactImpulseClipped = 5,
			kPostConstraintExport = 6,
			kCompositeKeys = 7,
			kUnk8 = 8,         // nothing in the engine reads its entries
			kPairCollide = 9,  // and hknpModifier::PairActivatedCallback

			kTotal = 10
		};

		/**
		 * The place AddModifier gives a modifier among those of its callbacks.
		 */
		enum class Priority : std::int32_t
		{
			kFirst = 0,
			kLast = 1
		};

		struct Entry
		{
		public:
			// members
			hknpCollisionFlags flags;     // 00
			std::uint32_t      pad04;     // 04
			hknpModifier*      modifier;  // 08
		};
		static_assert(sizeof(Entry) == 0x10);

		struct ModifierEntries
		{
		public:
			// members
			hknpCollisionFlags anyFlags;    // 00 - the entries' flags, or-ed
			std::int32_t       numEntries;  // 04
			Entry              entries[8];  // 08
		};
		static_assert(sizeof(ModifierEntries) == 0x88);

		/**
		 * Puts another solver in the place of a type: 5 is the contact solver of the game's worlds. The world doesn't own it.
		 * Only between steps, with the write lock.
		 */
		void SetSolver(std::int32_t a_type, hknpConstraintSolver* a_solver) noexcept
		{
			if (a_type >= 0 && a_type < 8) {
				constraintSolvers[a_type] = a_solver;
			}
		}

		/**
		 * The same for the collision detector of a kind of cache.
		 */
		void SetCollisionDetector(std::int32_t a_type, hknpCollisionDetector* a_detector) noexcept
		{
			if (a_type >= 0 && a_type < 8) {
				collisionDetectors[a_type] = a_detector;
			}
		}

		/**
		 * Has a_modifier called for the pairs whose flags (the bodies', their materials' and motion properties') have one of
		 * a_flags. It is held by pointer, without a reference. A callback has room for eight modifiers: a ninth is dropped
		 * without a word, so look at numEntries first. Call it with the world's write lock, outside a step.
		 */
		void AddModifier(hknpCollisionFlags a_flags, hknpModifier* a_modifier, Priority a_priority = Priority::kLast)
		{
			using func_t = decltype(&hknpModifierManager::AddModifier);
			static REL::Relocation<func_t> func{ REL::RelocationID(1455691, 2257400) };  // VR: tested
			return func(this, a_flags, a_modifier, a_priority);
		}

		/**
		 * Replaces the filter the world asks whether two bodies collide. It holds a reference to a_filter and gives back the
		 * old one's.
		 */
		void SetCollisionFilter(hknpCollisionFilter* a_filter)
		{
			using func_t = decltype(&hknpModifierManager::SetCollisionFilter);
			static REL::Relocation<func_t> func{ REL::RelocationID(644020, 2257404) };  // VR: tested
			return func(this, a_filter);
		}

		// members
		ModifierEntries               modifiers[static_cast<std::size_t>(Callback::kTotal)];  // 000 - by Callback
		hknpWeldingModifier*          neighborWelding;                                        // 550 - for a body quality with flag 1 << 7
		hknpWeldingModifier*          motionWelding;                                          // 558 - 1 << 8
		hknpWeldingModifier*          triangleWelding;                                        // 560 - 1 << 9
		hknpConstraintSolver*         constraintSolvers[8];                                   // 568 - by the solver's type
		hknpCollisionDetector*        collisionDetectors[8];                                  // 5A8 - by the collision cache's type
		hkRefPtr<hknpCollisionFilter> collisionFilter;                                        // 5E8
		hknpCollisionFlags            globalFlags;                                            // 5F0 - or-ed into the flags of every pair
		std::uint32_t                 unk5F4[8];                                              // 5F4 - 0 from the constructor, and nothing reads them
		std::uint32_t                 pad614;                                                 // 614
	};
	static_assert(sizeof(hknpModifierManager) == 0x618);
	static_assert(offsetof(hknpModifierManager, collisionFilter) == 0x5E8);
}
