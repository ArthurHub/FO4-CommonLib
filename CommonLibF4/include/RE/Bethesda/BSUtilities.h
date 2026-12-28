#pragma once

#include "RE/Bethesda/BSFixedString.h"

namespace RE
{
	class NiCamera;
	class NiPlane;

	class BSFlattenedBoneTree;
	class NiAVObject;
}

namespace RE::BSUtilities
{
	inline std::uint16_t ConvertFloatToHalf(float a_value)
	{
		using func_t = decltype(&ConvertFloatToHalf);
		static REL::Relocation<func_t> func{ REL::RelocationID(1085643, 2212098) };
		return func(a_value);
	}

	inline float ConvertHalfToFloat(std::uint16_t a_value)
	{
		using func_t = decltype(&ConvertHalfToFloat);
		static REL::Relocation<func_t> func{ REL::RelocationID(1502141, 2195843) };
		return func(a_value);
	}

	inline NiAVObject* GetObjectByName(NiAVObject* a_root, const BSFixedString& a_name, bool a_tryInternal, bool a_dontAttach)
	{
		using func_t = decltype(&GetObjectByName);
		static REL::Relocation<func_t> func{ REL::RelocationID(843650, 2274841) };
		return func(a_root, a_name, a_tryInternal, a_dontAttach);
	}

	// The flat bone tree at or under a_root, null without.
	[[nodiscard]] inline BSFlattenedBoneTree* GetFlattenedBoneTree(NiAVObject* a_root)
	{
		using func_t = decltype(&GetFlattenedBoneTree);
		static REL::Relocation<func_t> func{ REL::RelocationID(1539401, 2274858) };  // VR: tested
		return func(a_root);
	}

	// Marks a_object and everything under it to be drawn whatever culling says.
	inline void SetAlwaysDraw(NiAVObject* a_object)
	{
		using func_t = decltype(&SetAlwaysDraw);
		static REL::Relocation<func_t> func{ REL::RelocationID(59285, 2274840) };  // VR: tested
		return func(a_object);
	}

	/**
	 * Puts a_reflected where a mirror in a_plane shows a_camera, with its view frustum. The name is ours.
	 */
	inline void ReflectCamera(const NiCamera& a_camera, const NiPlane& a_plane, NiCamera& a_reflected)
	{
		using func_t = decltype(&ReflectCamera);
		static REL::Relocation<func_t> func{ REL::RelocationID(1452194, 2274848) };  // VR: checked
		return func(a_camera, a_plane, a_reflected);
	}
}
