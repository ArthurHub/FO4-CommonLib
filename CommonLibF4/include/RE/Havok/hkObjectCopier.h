#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkObjectCopier :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkObjectCopier };
		static constexpr auto VTABLE{ VTABLE::hkObjectCopier };

		// add
		virtual void CopyObject();  // 04 - PDB: hkObjectCopier::copyObject(void*,hkClass&,hkStreamWriter*,hkClass&,hkRelocationInfo&)
		virtual void Unk_05();      // 05
		virtual void Unk_06();      // 06

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkObjectCopier) == 0x20);
}
