#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * One entry of an hknpBSMaterialProperties.
	 */
	class __declspec(novtable) hknpBSMaterial :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSMaterial };
		static constexpr auto VTABLE{ VTABLE::hknpBSMaterial };

		// members
		std::uint32_t unk10;  // 10 - 0 when added
		std::uint32_t unk14;  // 14 - the value the properties look an entry up by
	};
	static_assert(sizeof(hknpBSMaterial) == 0x18);

	/**
	 * The game's material table of a shape (a land's height field collision gets one). bhkUtilFunctions::
	 * AddTagForMaterial finds or adds an entry and gives its index, which the land stores per height field cell.
	 */
	class __declspec(novtable) hknpBSMaterialProperties :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hknpBSMaterialProperties };
		static constexpr auto VTABLE{ VTABLE::hknpBSMaterialProperties };

		// members
		hkArray<hknpBSMaterial> materials;  // 10
	};
	static_assert(sizeof(hknpBSMaterialProperties) == 0x20);
}
