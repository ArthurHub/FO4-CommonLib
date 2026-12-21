#pragma once

#include "RE/Bethesda/BSCullingProcess.h"
#include "RE/NetImmerse/NiCamera.h"
#include "RE/NetImmerse/NiNode.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	// The root of a scene, with the camera it is drawn from.
	class __declspec(novtable) BSSceneGraph :
		public NiNode  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSSceneGraph };
		static constexpr auto VTABLE{ VTABLE::BSSceneGraph };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSSceneGraph };

		// add
		[[nodiscard]] float GetFarDistance()  // 43
		{
			return REL::RelocateVirtual<decltype(&BSSceneGraph::GetFarDistance)>(0x43, 0x46, this);
		}

		[[nodiscard]] float GetNearDistance()  // 44
		{
			return REL::RelocateVirtual<decltype(&BSSceneGraph::GetNearDistance)>(0x44, 0x47, this);
		}

		void SetViewDistanceBasedOnFrameRate(float a_time)  // 45
		{
			REL::RelocateVirtual<decltype(&BSSceneGraph::SetViewDistanceBasedOnFrameRate)>(0x45, 0x48, this, a_time);
		}

		[[nodiscard]] NiCamera*         GetCamera() const noexcept { return REL::RelocateMember<const NiPointer<NiCamera>>(this, 0x140, 0x180).get(); }
		[[nodiscard]] BSCullingProcess* GetCullingProcess() const noexcept { return REL::RelocateMember<BSCullingProcess* const>(this, 0x150, 0x190); }
		[[nodiscard]] float             GetCurrentFOV() const noexcept { return REL::RelocateMember<const float>(this, 0x15C, 0x19C); }

		// members
		NiPointer<NiCamera> camera;          // 140, VR 180
		NiVisibleArray*     visArray;        // 148, VR 188
		BSCullingProcess*   culler;          // 150, VR 190
		bool                menuSceneGraph;  // 158, VR 198
		float               currentFOV;      // 15C, VR 19C
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSSceneGraph) == 0x1A0);
#else
	static_assert(sizeof(BSSceneGraph) == 0x160);
#endif

	class __declspec(novtable) SceneGraph :
		public BSSceneGraph  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::SceneGraph };
		static constexpr auto VTABLE{ VTABLE::SceneGraph };
		static constexpr auto Ni_RTTI{ Ni_RTTI::SceneGraph };

		// members
		float customNearDistance;        // 160, VR 1A0
		float customFarDistance;         // 164, VR 1A4
		bool  customNearDistanceActive;  // 168, VR 1A8
		bool  customFarDistanceActive;   // 169, VR 1A9
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(SceneGraph) == 0x1B0);
#else
	static_assert(sizeof(SceneGraph) == 0x170);
#endif
}
