#pragma once

#include "RE/NetImmerse/NiObject.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class NiBoundingVolume;
	class NiAVObject;
	class NiOBBRoot;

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
	 * A NiCollisionObject of the engine's.
	 */
	class __declspec(novtable) NiCollisionData :
		public NiCollisionObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCollisionData };
		static constexpr auto VTABLE{ VTABLE::NiCollisionData };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiCollisionData };

		// members
		NiPoint3          localVelocity;            // 18
		NiPoint3          worldVelocity;            // 24
		std::uint32_t     propagationMode;          // 30
		std::uint32_t     collisionMode;            // 34
		NiBoundingVolume* modelBound;               // 38
		NiBoundingVolume* worldBound;               // 40
		NiOBBRoot*        obbRoot;                  // 48
		void*             collideCallback;          // 50
		void*             collideCallbackData;      // 58
		NiPoint3*         worldVertices;            // 60
		NiPoint3*         worldNormals;             // 68
		bool              worldVerticesNeedUpdate;  // 70
		bool              worldNormalsNeedUpdate;   // 71
		std::uint16_t     numVertices;              // 72
		std::uint16_t     numTriangles;             // 74
		bool              auxCallbacks;             // 76
	};
	static_assert(sizeof(NiCollisionData) == 0x78);

	/**
	 * A NiCollisionObject of the engine's.
	 */
	class __declspec(novtable) BSPistonController :
		public NiCollisionObject  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSPistonController };
		static constexpr auto VTABLE{ VTABLE::BSPistonController };

		// members
		NiAVObject* upperMountTarget;  // 18
		const void* upperMountPoint;   // 20 - a BSConnectPoint::Parent
		float       shaftLength;       // 28
		float       pistonLength;      // 2C
		bool        enabled;           // 30
	};
	static_assert(sizeof(BSPistonController) == 0x38);
}
