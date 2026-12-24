#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbScriptAssetLoader :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbScriptAssetLoader };
		static constexpr auto VTABLE{ VTABLE::hkbScriptAssetLoader };

		// add
		virtual void LoadScript();    // 04 - PDB: hkbScriptAssetLoader::loadScript(char*,bool)
		virtual void ClearEntries();  // 05 - PDB: hkbScriptAssetLoader::clearEntries(void)

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbScriptAssetLoader) == 0x30);
}
