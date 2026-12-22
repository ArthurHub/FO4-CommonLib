#pragma once

#include "RE/NetImmerse/NiObject.h"

namespace RE
{
	class NiUpdateData;

	class __declspec(novtable) NiCollisionObject :
		public NiObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCollisionObject };
		static constexpr auto VTABLE{ VTABLE::NiCollisionObject };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiCollisionObject };

		// FO4VR slot of UpdateWorldData (flat 0x29). NiAVObject::UpdateWorldData
		// (FO4VR 0x141C23740) jumps through it when it gets update data and the object has a
		// collision object; with null update data the collision object is not updated.
		static constexpr std::size_t VR_UpdateWorldDataSlot{ 0x2B };

		// add
		void SetSceneGraphObject(NiAVObject* a_sceneObject)  // 28
		{
			REL::RelocateVirtual<decltype(&NiCollisionObject::SetSceneGraphObject)>(0x28, 0x2A, this, a_sceneObject);
		}

		void UpdateWorldData(NiUpdateData& a_updateData)  // 29
		{
			REL::RelocateVirtual<decltype(&NiCollisionObject::UpdateWorldData)>(0x29, 0x2B, this, a_updateData);
		}

		void Initialize(void* a_data)  // 2A
		{
			REL::RelocateVirtual<decltype(&NiCollisionObject::Initialize)>(0x2A, 0x2C, this, a_data);
		}

		void Convert(std::uint32_t a_version, void* a_data)  // 2B
		{
			REL::RelocateVirtual<decltype(&NiCollisionObject::Convert)>(0x2B, 0x2D, this, a_version, a_data);
		}

		[[nodiscard]] NiAVObject* GetSceneGraphObject() const noexcept { return sceneObject; }

		// members
		NiAVObject* sceneObject;  // 10
	};
	static_assert(sizeof(NiCollisionObject) == 0x18);

	/**
	 * A NiCollisionObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) NiCollisionData :
		public NiCollisionObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCollisionData };
		static constexpr auto VTABLE{ VTABLE::NiCollisionData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiCollisionData };

		// members
		std::uint8_t unk18[0x60];  // 18
	};
	static_assert(sizeof(NiCollisionData) == 0x78);

	/**
	 * A NiCollisionObject of the engine's. Its fields are not mapped.
	 */
	class __declspec(novtable) BSPistonController :
		public NiCollisionObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPistonController };
		static constexpr auto VTABLE{ VTABLE::BSPistonController };

		// members
		std::uint8_t unk18[0x20];  // 18
	};
	static_assert(sizeof(BSPistonController) == 0x38);
}
