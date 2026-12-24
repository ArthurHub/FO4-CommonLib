#pragma once

#include "RE/Havok/hkReferencedObject.h"
#include "RE/Havok/hkSingleton.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkTypeInfoRegistry :
		public hkReferencedObject,              // 00
		public hkSingleton<hkTypeInfoRegistry>  // 10
	{
	public:
		static constexpr auto RTTI{ RTTI::hkTypeInfoRegistry };
		static constexpr auto VTABLE{ VTABLE::hkTypeInfoRegistry };

		// add
		virtual void Unk_04();               // 04
		virtual void FinishLoadedObject();   // 05 - PDB: hkTypeInfoRegistry::finishLoadedObject(void*,char*)
		virtual void CleanupLoadedObject();  // 06 - PDB: hkTypeInfoRegistry::cleanupLoadedObject(void*,char*)
		virtual void Merge();                // 07 - PDB: hkTypeInfoRegistry::merge(hkTypeInfoRegistry&)
		virtual void Unk_08();               // 08

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkTypeInfoRegistry) == 0x30);
}
