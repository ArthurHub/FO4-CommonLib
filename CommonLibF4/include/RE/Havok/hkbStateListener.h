#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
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
		virtual void OnEnterImplementation();  // 04 - PDB: BSiStateTaggingStateListener::onEnterImplementation(hkbContext&,hkbStateMachine&)
		virtual void Unk_05();                 // 05
		virtual void OnExitImplementation();   // 06 - PDB: BSiStateTaggingStateListener::onExitImplementation(hkbContext&,hkbStateMachine&)
		virtual void Unk_07();                 // 07
	};
	static_assert(sizeof(hkbStateListener) == 0x10);

	/**
	 * A hkbStateListener of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSiStateTaggingStateListener :
		public hkbStateListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSiStateTaggingStateListener };
		static constexpr auto VTABLE{ VTABLE::BSiStateTaggingStateListener };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BSiStateTaggingStateListener) == 0x18);
}
