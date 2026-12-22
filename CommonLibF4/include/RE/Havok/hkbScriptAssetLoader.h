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
		virtual void Unk_04();  // 04 - hkbScriptAssetLoader::loadScript
		virtual void Unk_05();  // 05 - hkbScriptAssetLoader::clearEntries

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbScriptAssetLoader) == 0x30);
}
