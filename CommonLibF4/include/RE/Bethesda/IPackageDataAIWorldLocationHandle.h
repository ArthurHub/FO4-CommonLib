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

	/**
	 * A IPackageDataAIWorldLocationHandle of the engine's. It adds no fields to IPackageDataAIWorldLocationHandle.
	 */
	class __declspec(novtable) IAITarget :
		public IPackageDataAIWorldLocationHandle  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IAITarget };
		static constexpr auto VTABLE{ VTABLE::IAITarget };

		// add
		virtual void Unk_04();  // 04
		virtual void Unk_05();  // 05
		virtual void Unk_06();  // 06
		virtual void Unk_07();  // 07
		virtual void Unk_08();  // 08
		virtual void Unk_09();  // 09
		virtual void Unk_0A();  // 0A
		virtual void Unk_0B();  // 0B
	};
	static_assert(sizeof(IAITarget) == 0x10);

	/**
	 * A IAITarget of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) ObjectListItem :
		public IAITarget  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::ObjectListItem };
		static constexpr auto VTABLE{ VTABLE::ObjectListItem };

		// add
		virtual void Unk_0C();  // 0C

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(ObjectListItem) == 0x30);
}
