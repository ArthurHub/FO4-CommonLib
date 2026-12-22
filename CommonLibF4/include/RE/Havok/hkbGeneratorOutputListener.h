#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbGeneratorOutputListener :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbGeneratorOutputListener };
		static constexpr auto VTABLE{ VTABLE::hkbGeneratorOutputListener };

		// add
		virtual void Unk_04();  // 04
	};
	static_assert(sizeof(hkbGeneratorOutputListener) == 0x10);

	/**
	 * A hkbGeneratorOutputListener of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbPoseStoringGeneratorOutputListener :
		public hkbGeneratorOutputListener  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPoseStoringGeneratorOutputListener };
		static constexpr auto VTABLE{ VTABLE::hkbPoseStoringGeneratorOutputListener };

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbPoseStoringGeneratorOutputListener) == 0x30);
}
