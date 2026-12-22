#pragma once

#include "RE/Bethesda/BSTSmartPointer.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) IPromptMenuRequest :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::IPromptMenuRequest };
		static constexpr auto VTABLE{ VTABLE::IPromptMenuRequest };

		// add
		virtual ~IPromptMenuRequest();  // 00
		virtual void Unk_01();          // 01
		virtual void Unk_02();          // 02

		// members
		std::uint8_t unk0C[0x1C];  // 0C
	};
	static_assert(sizeof(IPromptMenuRequest) == 0x28);
}
