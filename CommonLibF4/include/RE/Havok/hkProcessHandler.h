#pragma once

#include "RE/Havok/hkArray.h"
#include "RE/Havok/hkBaseTypes.h"

namespace RE
{
	class hkProcess;

	/**
	 * A class of the engine's.
	 */
	class __declspec(novtable) hkProcessHandler
	{
	public:
		static constexpr auto RTTI{ RTTI::hkProcessHandler };
		static constexpr auto VTABLE{ VTABLE::hkProcessHandler };

		// add
		virtual ~hkProcessHandler();  // 00
		virtual void Unk_01();        // 01
		virtual void Unk_02();        // 02
		virtual void Unk_03();        // 03
		virtual void Unk_04();        // 04
		virtual void Unk_05();        // 05
		virtual void Unk_06();        // 06
		virtual void Unk_07();        // 07
		virtual void Unk_08();        // 08
	};
	static_assert(sizeof(hkProcessHandler) == 0x8);
}
