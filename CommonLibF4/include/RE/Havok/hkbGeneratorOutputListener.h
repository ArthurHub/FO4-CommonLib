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
		virtual void HandleOutput();  // 04 - PDB: hkbPoseStoringGeneratorOutputListener::handleOutput(hkbNode&,hkbGeneratorOutput&)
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
		class StoredPose;

		// members
		std::uint8_t unk10[0x20];  // 10
	};
	static_assert(sizeof(hkbPoseStoringGeneratorOutputListener) == 0x30);

	/**
	 * A hkReferencedObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbPoseStoringGeneratorOutputListener::StoredPose :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbPoseStoringGeneratorOutputListener__StoredPose };
		static constexpr auto VTABLE{ VTABLE::hkbPoseStoringGeneratorOutputListener__StoredPose };

		// members
		std::uint8_t unk10[0x60];  // 10
	};
	static_assert(sizeof(hkbPoseStoringGeneratorOutputListener::StoredPose) == 0x70);
}
