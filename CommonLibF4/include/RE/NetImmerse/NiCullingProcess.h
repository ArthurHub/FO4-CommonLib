#pragma once

#include "RE/NetImmerse/NiFrustum.h"
#include "RE/NetImmerse/NiFrustumPlanes.h"

namespace RE
{
	class BSGeometry;
	class NiAVObject;
	class NiCamera;
	struct NiRTTI;

	class NiVisibleArray
	{
	public:
		// members
		BSGeometry**  array;          // 00
		std::uint32_t currentSize;    // 08
		std::uint32_t allocatedSize;  // 0C
		std::uint32_t growBy;         // 10
	};
	static_assert(sizeof(NiVisibleArray) == 0x18);

	// Walks a scene for a camera and collects the geometry it sees. Its vtable has NiObject's casts (slots 01 to 17, to 19
	// on FO4VR, which has two more), all of which answer null, so the slots after them are two higher there.
	class __declspec(novtable) NiCullingProcess
	{
	public:
		static constexpr auto RTTI{ RTTI::NiCullingProcess };
		static constexpr auto VTABLE{ VTABLE::NiCullingProcess };
		static constexpr auto Ni_RTTI{ Ni_RTTI::NiCullingProcess };

		// add
		virtual const NiRTTI* GetRTTI() const;  // 00

		void Process(NiAVObject* a_object)  // 19
		{
			using func_t = void (NiCullingProcess::*)(NiAVObject*);
			REL::RelocateVirtual<func_t>(0x19, 0x1B, this, a_object);
		}

		// Culls a whole scene. Does nothing here: BSCullingProcess has the implementation.
		void Process(const NiCamera* a_camera, NiAVObject* a_scene, NiVisibleArray* a_visibleSet)  // 1A
		{
			using func_t = void (NiCullingProcess::*)(const NiCamera*, NiAVObject*, NiVisibleArray*);
			REL::RelocateVirtual<func_t>(0x1A, 0x1C, this, a_camera, a_scene, a_visibleSet);
		}

		void AppendVirtual(BSGeometry& a_visible)  // 1B
		{
			REL::RelocateVirtual<decltype(&NiCullingProcess::AppendVirtual)>(0x1B, 0x1D, this, a_visible);
		}

		// Takes a_frustum over and computes planes from it and the world transform of camera; does nothing while camera is
		// null.
		void SetFrustum(const NiFrustum& a_frustum)
		{
			using func_t = decltype(&NiCullingProcess::SetFrustum);
			static REL::Relocation<func_t> func{ REL::RelocationID(1142496, 2270782) };  // VR: verified
			return func(this, a_frustum);
		}

		// members
		bool            useVirtualAppend;      // 008
		NiVisibleArray* visibleSet;            // 010
		NiCamera*       camera;                // 018
		NiFrustum       frustum;               // 020
		NiFrustumPlanes planes;                // 03C
		NiFrustumPlanes customCullPlanes;      // 0AC
		bool            cameraRelatedUpdates;  // 11C
		bool            updateAccumulateFlag;  // 11D
		bool            ignorePreprocess;      // 11E
		bool            customCullPlanesSet;   // 11F
	};
	static_assert(sizeof(NiCullingProcess) == 0x120);

	/**
	 * A NiCullingProcess of the engine's. It adds no fields.
	 */
	class __declspec(novtable) BSFadeNodeCuller :
		public NiCullingProcess  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::BSFadeNodeCuller };
		static constexpr auto VTABLE{ VTABLE::BSFadeNodeCuller };

		// override (NiCullingProcess)
		const NiRTTI* GetRTTI() const override;  // 00
	};
	static_assert(sizeof(BSFadeNodeCuller) == 0x120);
}
