#pragma once

#include "RE/Bethesda/BSTHashMap.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class NiObject;

	class NiCloningProcess
	{
	public:
		enum class CopyType
		{
			kNone = 0,
			kCopyExact,
			kCopyUnique,
		};

		/**
		 * The copyType the engine's own clones take. TES' constructor sets it, to kCopyExact.
		 */
		[[nodiscard]] static CopyType& GetDefaultCopyType()
		{
			static REL::Relocation<CopyType*> data{ REL::RelocationID(895701, 2703475) };  // VR: checked
			return *data;
		}

		/**
		 * The appendChar the engine's own clones take.
		 */
		[[nodiscard]] static char& GetDefaultAppendChar()
		{
			static REL::Relocation<char*> data{ REL::RelocationID(1412389, 2666440) };  // VR: checked
			return *data;
		}

		// members - defaults as the engine's own clones use them
		BSTHashMap<NiObject*, NiObject*>      cloneMap;                          // 00
		BSTHashMap<NiObject*, bool>           processMap;                        // 30
		REX::EnumSet<CopyType, std::uint32_t> copyType{ CopyType::kCopyExact };  // 60
		char                                  appendChar{ '$' };                 // 64
		NiPoint3                              scale{ 1.0f, 1.0f, 1.0f };         // 68
	};
	static_assert(sizeof(NiCloningProcess) == 0x78);
}
