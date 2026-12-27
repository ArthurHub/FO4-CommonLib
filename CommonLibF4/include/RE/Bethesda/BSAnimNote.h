#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	/**
	 * A NiObject of the engine's.
	 */
	class __declspec(novtable) BSAnimNote :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSAnimNote };
		static constexpr auto VTABLE{ VTABLE::BSAnimNote };

		// members
		std::int32_t type;  // 10
		float        time;  // 14 - in seconds, from its text key
	};
	static_assert(sizeof(BSAnimNote) == 0x18);

	/**
	 * A BSAnimNote of the engine's.
	 */
	class __declspec(novtable) BSGrabIKNote :
		public BSAnimNote  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSGrabIKNote };
		static constexpr auto VTABLE{ VTABLE::BSGrabIKNote };

		// members
		std::int32_t arm;    // 18 - 1: the right one
		float        gain;   // 1C
		std::int32_t state;  // 20 - 1: start; 2: stop
	};
	static_assert(sizeof(BSGrabIKNote) == 0x28);

	/**
	 * A BSAnimNote of the engine's.
	 */
	class __declspec(novtable) BSLookIKNote :
		public BSAnimNote  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSLookIKNote };
		static constexpr auto VTABLE{ VTABLE::BSLookIKNote };

		// members
		float        gain;   // 18
		std::int32_t state;  // 1C - 1: start; 2: stop
	};
	static_assert(sizeof(BSLookIKNote) == 0x20);
}
