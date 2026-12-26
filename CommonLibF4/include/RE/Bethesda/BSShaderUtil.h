#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSCullingProcess;
	class NiNode;
	class NiAVObject;
	class NiCamera;
}

namespace RE::BSShaderUtil
{
	// Culls a_scene for a_camera and hands what is seen to the accumulator of a_process. For the render thread.
	inline void AccumulateScene(NiCamera* a_camera, NiAVObject* a_scene, BSCullingProcess& a_process, bool a_unk)
	{
		using func_t = decltype(&AccumulateScene);
		static REL::Relocation<func_t> func{ REL::RelocationID(1551978, 2317574) };  // VR: tested
		return func(a_camera, a_scene, a_process, a_unk);
	}

	// AccumulateScene for each object of a_scenes. For the render thread.
	inline void AccumulateSceneArray(NiCamera* a_camera, BSTArray<NiPointer<NiAVObject>>& a_scenes, BSCullingProcess& a_process, bool a_unk)
	{
		using func_t = decltype(&AccumulateSceneArray);
		static REL::Relocation<func_t> func{ REL::RelocationID(899120, 2317575) };  // VR: tested
		return func(a_camera, a_scenes, a_process, a_unk);
	}

	// Drops the render passes of every geometry under a_object, through its shader property. For the render thread:
	// the passes are what it draws.
	inline void ClearRenderPasses(NiAVObject* a_object)
	{
		using func_t = decltype(&ClearRenderPasses);
		static REL::Relocation<func_t> func{ REL::RelocationID(613616, 2317600) };  // VR: tested
		return func(a_object);
	}

	// Gives a_camera a frustum of a_fov degrees. The far distance comes before the near one; equal ones make a frustum
	// without depth. FO4VR gives each view the headset's eye projection instead (not symmetric) and leaves a_fov aside
	// unless a debug override is set.
	inline void SetCameraFOV(NiCamera* a_camera, float a_fov, float a_far, float a_near)
	{
		using func_t = decltype(&SetCameraFOV);
		static REL::Relocation<func_t> func{ REL::RelocationID(1463640, 2317602) };  // VR: tested
		return func(a_camera, a_fov, a_far, a_near);
	}

	// Fades the materials of everything under a_object to a_alpha.
	inline void SetMaterialAlpha(NiAVObject* a_object, float a_alpha, bool a_onlyFade)
	{
		using func_t = decltype(&SetMaterialAlpha);
		static REL::Relocation<func_t> func{ REL::RelocationID(211260, 2317566) };  // VR: tested
		return func(a_object, a_alpha, a_onlyFade);
	}

	/**
	 * Sets how bloody the weapon under a_root is, from 0 to 1: the alpha test's threshold of its blended decals.
	 */
	inline void SetWeaponBloodAmount(NiAVObject* a_root, float a_amount)
	{
		using func_t = decltype(&SetWeaponBloodAmount);
		static REL::Relocation<func_t> func{ REL::RelocationID(914465, 2317581) };  // VR: tested
		return func(a_root, a_amount);
	}

	/**
	 * A new node with a see-through sphere around its origin, in vertex color a_color: two effect shapes, one for each side of the
	 * triangles. Each count is at most 30. Nothing owns the node yet.
	 */
	[[nodiscard]] inline NiNode* GenerateSphere(float a_radius, NiColorA a_color, NiColorA a_unk3, std::int32_t a_segments, std::int32_t a_rings)
	{
		using func_t = decltype(&GenerateSphere);
		static REL::Relocation<func_t> func{ REL::RelocationID(1098043, 2317589) };  // VR: checked
		return func(a_radius, a_color, a_unk3, a_segments, a_rings);
	}
}
