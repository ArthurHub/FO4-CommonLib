#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/TESForms.h"

namespace RE
{
	/**
	 * A TESForm of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSObjectVisibilityManager :
		public TESForm,                                          // 00
		public BSTSingletonImplicit<BGSObjectVisibilityManager>  // 20
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSObjectVisibilityManager };
		static constexpr auto VTABLE{ VTABLE::BGSObjectVisibilityManager };

		// members
		std::uint8_t unk21[0x5F];  // 21
	};
	static_assert(sizeof(BGSObjectVisibilityManager) == 0x80);
}
