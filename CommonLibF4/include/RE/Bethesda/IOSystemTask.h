#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) IOSystemTask :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IOSystemTask };
		static constexpr auto VTABLE{ VTABLE::IOSystemTask };

		// add
		virtual ~IOSystemTask();  // 00
		virtual void Unk_01();    // 01

		// members
		std::uint8_t unk0C[0x14];  // 0C
	};
	static_assert(sizeof(IOSystemTask) == 0x20);
}
