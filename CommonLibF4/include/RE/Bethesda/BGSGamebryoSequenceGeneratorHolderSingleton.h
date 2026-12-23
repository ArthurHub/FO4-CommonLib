#pragma once

#include "RE/Bethesda/BSTSingleton.h"
#include "RE/Bethesda/IGamebryoSequenceGeneratorHolderSingleton.h"

namespace RE
{
	/**
	 * A IGamebryoSequenceGeneratorHolderSingleton of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSGamebryoSequenceGeneratorHolderSingleton :
		public IGamebryoSequenceGeneratorHolderSingleton,                    // 00
		public BSTSingletonSDM<BGSGamebryoSequenceGeneratorHolderSingleton>  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSGamebryoSequenceGeneratorHolderSingleton };
		static constexpr auto VTABLE{ VTABLE::BGSGamebryoSequenceGeneratorHolderSingleton };

		// members
		std::uint8_t unk09[0x7];  // 09
	};
	static_assert(sizeof(BGSGamebryoSequenceGeneratorHolderSingleton) == 0x10);
}
