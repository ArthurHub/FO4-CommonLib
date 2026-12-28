#pragma once

// hknpActionManager — Manages Havok actions (force appliers) in the physics world.
//
// Actions are custom force appliers that run every physics step. They are
// distinct from constraints — actions directly manipulate body velocities,
// while constraints are solved by the Havok constraint solver.
//
// The primary action used in FO4VR is hknpBSMouseSpringAction (the grab spring).
//
// The action manager is accessed via hknpWorld at an internal offset.
// Actions are registered/unregistered during grab/release.
//
// Key addresses (FO4VR):
//   AddAction:    VR 0x14155b6d0 (REL::ID 411727)
//   RemoveAction: VR 0x14155ba60 (REL::ID 104709)

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"
#include "RE/Havok/hkBitField.h"
#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSignal.h"

namespace RE
{
	class hknpAction;
	class hknpBSMouseSpringAction;
	class hknpWorld;

	/// hknpActionManager — registers and runs Havok actions each physics step.
	///
	/// Usage:
	///   // Get the action manager from the world (internal offset)
	///   // Register a spring action for grab:
	///   actionManager->AddAction(springAction);
	///   // Remove on release:
	///   actionManager->RemoveAction(springAction);
	class __declspec(novtable) hknpActionManager :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpActionManager };
		static constexpr auto VTABLE{ VTABLE::hknpActionManager };

		/// Register an action to run every physics step.
		/// The action's applyAction() method will be called each step until removed.
		///
		/// @param a_action  The action to register (e.g., hknpBSMouseSpringAction*)
		/// @return kSuccess, or kFailure when it is there already
		hkResult AddAction(void* a_action)
		{
			using func_t = hkResult* (*)(hknpActionManager*, hkResult*, void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(411727, 2255882) };  // VR: checked
			hkResult                       result{ hkResultEnum::kFailure };
			func(this, &result, a_action);
			return result;
		}

		/// Remove a previously registered action.
		/// The action will no longer run during physics steps.
		///
		/// @param a_action  The action to remove
		/// @return kSuccess, or kFailure when it is not there
		hkResult RemoveAction(void* a_action)
		{
			using func_t = hkResult* (*)(hknpActionManager*, hkResult*, void*);
			static REL::Relocation<func_t> func{ REL::RelocationID(104709, 2255883) };  // VR: checked
			hkResult                       result{ hkResultEnum::kFailure };
			func(this, &result, a_action);
			return result;
		}

		// members
		hknpWorld*             world;              // 10
		hkArray<hknpAction*>   actions;            // 18
		hkBitField             bodiesWithActions;  // 28 - by body index
		hkSignal1<hknpAction*> actionAdded;        // 40
		hkSignal1<hknpAction*> actionRemoved;      // 48
	};
	static_assert(sizeof(hknpActionManager) == 0x50);
}
