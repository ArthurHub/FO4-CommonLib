#pragma once

#include "RE/Havok/hkReferencedObject.h"

namespace RE
{
	/**
	 * A hkReferencedObject of the engine's. It adds no fields to hkReferencedObject.
	 */
	class __declspec(novtable) hkbSceneModifier :
		public hkReferencedObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbSceneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbSceneModifier };

		// add
		virtual void Modify();  // 04 - PDB: hkbFootIkSceneModifier::modify(hkbSceneCharacters&,float)
	};
	static_assert(sizeof(hkbSceneModifier) == 0x10);

	/**
	 * A hkbSceneModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbAttachmentFixupSceneModifier :
		public hkbSceneModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAttachmentFixupSceneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbAttachmentFixupSceneModifier };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbAttachmentFixupSceneModifier) == 0x18);

	/**
	 * A hkbSceneModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbAttachmentSceneModifier :
		public hkbSceneModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbAttachmentSceneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbAttachmentSceneModifier };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbAttachmentSceneModifier) == 0x18);

	/**
	 * A hkbSceneModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbCharacterControllerSceneModifier :
		public hkbSceneModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbCharacterControllerSceneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbCharacterControllerSceneModifier };

		// members
		std::uint8_t unk10[0x10];  // 10
	};
	static_assert(sizeof(hkbCharacterControllerSceneModifier) == 0x20);

	/**
	 * A hkbSceneModifier of the engine's. It adds no fields to hkbSceneModifier.
	 */
	class __declspec(novtable) hkbDockingSceneModifier :
		public hkbSceneModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbDockingSceneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbDockingSceneModifier };
	};
	static_assert(sizeof(hkbDockingSceneModifier) == 0x10);

	/**
	 * A hkbSceneModifier of the engine's. It adds no fields to hkbSceneModifier.
	 */
	class __declspec(novtable) hkbFootIkSceneModifier :
		public hkbSceneModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbFootIkSceneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbFootIkSceneModifier };
	};
	static_assert(sizeof(hkbFootIkSceneModifier) == 0x10);

	/**
	 * A hkbSceneModifier of the engine's. It adds no fields to hkbSceneModifier.
	 */
	class __declspec(novtable) hkbHandIkFixupSceneModifier :
		public hkbSceneModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandIkFixupSceneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbHandIkFixupSceneModifier };
	};
	static_assert(sizeof(hkbHandIkFixupSceneModifier) == 0x10);

	/**
	 * A hkbSceneModifier of the engine's. It adds no fields to hkbSceneModifier.
	 */
	class __declspec(novtable) hkbHandIkSceneModifier :
		public hkbSceneModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbHandIkSceneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbHandIkSceneModifier };
	};
	static_assert(sizeof(hkbHandIkSceneModifier) == 0x10);

	/**
	 * A hkbSceneModifier of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) hkbRagdollSceneModifier :
		public hkbSceneModifier  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbRagdollSceneModifier };
		static constexpr auto VTABLE{ VTABLE::hkbRagdollSceneModifier };

		// members
		std::uint8_t unk10[0x8];  // 10
	};
	static_assert(sizeof(hkbRagdollSceneModifier) == 0x18);
}
