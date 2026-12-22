#pragma once

#include "RE/Bethesda/IAIWorldLocationHandle.h"
#include "RE/Bethesda/IPackageData.h"

namespace RE
{
	/**
	 * A IAIWorldLocationHandle of the engine's. It adds no fields to IAIWorldLocationHandle.
	 */
	class __declspec(novtable) IPackageDataAIWorldLocationHandle :
		public IAIWorldLocationHandle,  // 00
		public IPackageData             // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IPackageDataAIWorldLocationHandle };
		static constexpr auto VTABLE{ VTABLE::IPackageDataAIWorldLocationHandle };
	};
	static_assert(sizeof(IPackageDataAIWorldLocationHandle) == 0x10);

	/**
	 * A IPackageDataAIWorldLocationHandle of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BGSPackageDataLocationWrapper :
		public IPackageDataAIWorldLocationHandle  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BGSPackageDataLocationWrapper };
		static constexpr auto VTABLE{ VTABLE::BGSPackageDataLocationWrapper };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(BGSPackageDataLocationWrapper) == 0x18);
}
