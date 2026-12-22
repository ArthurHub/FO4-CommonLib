#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) IMultiActivateUser :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IMultiActivateUser };
		static constexpr auto VTABLE{ VTABLE::IMultiActivateUser };

		// add
		virtual ~IMultiActivateUser();  // 00
		virtual void Unk_01();          // 01
		virtual void Unk_02();          // 02
		virtual void Unk_03();          // 03

		// members
		std::uint8_t unk0C[0x4];  // 0C
	};
	static_assert(sizeof(IMultiActivateUser) == 0x10);
}
