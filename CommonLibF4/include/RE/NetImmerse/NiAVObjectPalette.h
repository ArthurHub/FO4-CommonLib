#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTHashMap.h"
#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class NiAVObject;

	/**
	 * Finds the scene graph's objects by name for a NiControllerManager (its objectPalette). Its slots after NiObject's
	 * are two higher on VR, as every NiObject slot after IsLight is, so they are reached through RelocateVirtual.
	 */
	class __declspec(novtable) NiAVObjectPalette :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiAVObjectPalette };
		static constexpr auto VTABLE{ VTABLE::NiAVObjectPalette };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiAVObjectPalette };

		/**
		 * The object of that name, or null. Pure in NiAVObjectPalette.
		 */
		NiAVObject* GetAVObject(const BSFixedString& a_name)  // 28, VR 2A
		{
			return REL::RelocateVirtual<decltype(&NiAVObjectPalette::GetAVObject)>(0x28, 0x2A, this, a_name);
		}

		/**
		 * Files an object under a name. Pure in NiAVObjectPalette.
		 */
		void SetAVObject(const BSFixedString& a_name, NiAVObject* a_object)  // 29, VR 2B
		{
			REL::RelocateVirtual<decltype(&NiAVObjectPalette::SetAVObject)>(0x29, 0x2B, this, a_name, a_object);
		}

		/**
		 * Refills the palette from its scene. Does nothing in NiAVObjectPalette.
		 */
		void ResetAndFillFromScenegraph()  // 2A, VR 2C
		{
			REL::RelocateVirtual<decltype(&NiAVObjectPalette::ResetAndFillFromScenegraph)>(0x2A, 0x2C, this);
		}
	};
	static_assert(sizeof(NiAVObjectPalette) == 0x10);

	/**
	 * The engine's NiAVObjectPalette: a hash map of the objects below its scene root by name. Its constructor stores
	 * the scene at 40 and fills the map; GetAVObject looks the name up in the map.
	 */
	class __declspec(novtable) NiDefaultAVObjectPalette :
		public NiAVObjectPalette  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiDefaultAVObjectPalette };
		static constexpr auto VTABLE{ VTABLE::NiDefaultAVObjectPalette };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiDefaultAVObjectPalette };

		/**
		 * Sets the scene root (40). Our name; the slot stores its argument at 40 and nothing else.
		 */
		void SetScene(NiAVObject* a_scene)  // 2B, VR 2D
		{
			REL::RelocateVirtual<decltype(&NiDefaultAVObjectPalette::SetScene)>(0x2B, 0x2D, this, a_scene);
		}

		/**
		 * The scene root (40). Our name; the slot returns the pointer at 40.
		 */
		NiAVObject* GetScene()  // 2C, VR 2E
		{
			return REL::RelocateVirtual<decltype(&NiDefaultAVObjectPalette::GetScene)>(0x2C, 0x2E, this);
		}

		// members
		BSTHashMap<BSFixedString, NiAVObject*> objects;  // 10
		NiAVObject*                            scene;    // 40
	};
	static_assert(sizeof(NiDefaultAVObjectPalette) == 0x48);
	static_assert(offsetof(NiDefaultAVObjectPalette, scene) == 0x40);
}
