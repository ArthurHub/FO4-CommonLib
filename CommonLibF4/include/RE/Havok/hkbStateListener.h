#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	class hkbContext;
	class hkbStateMachine;

	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbStateListener :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbStateListener };
		static constexpr auto VTABLE{ VTABLE::hkbStateListener };

		// add
		virtual void              OnEnterImplementation();                                                                                 // 04 - PDB: BSiStateTaggingStateListener::onEnterImplementation(hkbContext&,hkbStateMachine&)
		virtual void              onUpdateImplementation(const hkbContext& a_context, float a_timestep, hkbStateMachine& a_stateMachine);  // 05
		virtual void              OnExitImplementation();                                                                                  // 06 - PDB: BSiStateTaggingStateListener::onExitImplementation(hkbContext&,hkbStateMachine&)
		virtual hkbStateListener* clone();                                                                                                 // 07
	};
	static_assert(sizeof(hkbStateListener) == 0x10);

	/**
	 * A hkbStateListener of the engine's.
	 */
	class __declspec(novtable) BSiStateTaggingStateListener :
		public hkbStateListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSiStateTaggingStateListener };
		static constexpr auto VTABLE{ VTABLE::BSiStateTaggingStateListener };

		// members
		std::int32_t iStateToSetAs;  // 10
		std::int32_t iPriority;      // 14
	};
	static_assert(sizeof(BSiStateTaggingStateListener) == 0x18);
}
