#pragma once

#include "RE/NetImmerse/NiFrustum.h"
#include "RE/NetImmerse/NiPlane.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	// The six sides of a view volume in the world, their normals pointing inwards.
	class NiFrustumPlanes
	{
	public:
		enum class Plane
		{
			kNearPlane = 0x0,
			kFarPlane = 0x1,
			kLeftPlane = 0x2,
			kRightPlane = 0x3,
			kTopPlane = 0x4,
			kBottomPlane = 0x5
		};

		// The planes of a_frustum as a camera with the world transform a_transform sees it; activePlanes isn't touched.
		void Set(const NiFrustum& a_frustum, const NiTransform& a_transform)
		{
			using func_t = decltype(&NiFrustumPlanes::Set);
			static REL::Relocation<func_t> func{ REL::RelocationID(656803, 2270323) };  // VR: tested
			return func(this, a_frustum, a_transform);
		}

		[[nodiscard]] const NiPlane& GetPlane(Plane a_plane) const noexcept { return cullingPlanes[std::to_underlying(a_plane)]; }

		// members
		NiPlane       cullingPlanes[6];      // 00
		std::uint32_t activePlanes{ 0 };     // 60 - a bit per plane, 3F for all
		std::uint32_t basePlaneStates{ 0 };  // 64
		std::uint32_t pad68[2]{};            // 68
	};
	static_assert(sizeof(NiFrustumPlanes) == 0x70);
}
