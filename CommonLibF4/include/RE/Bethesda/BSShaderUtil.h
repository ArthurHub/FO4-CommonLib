#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"
#include "RE/NetImmerse/NiTransform.h"

namespace RE
{
	class BSSceneGraph;

	class BSCullingProcess;
	class BSShader;
	class BSShaderAccumulator;
	class BSShaderMaterial;
	class NiNode;
	class NiAVObject;
	class NiCamera;

	namespace BSGraphics
	{
		class DomainShader;
		class HullShader;
		class PixelShader;
		class VertexShader;
	}
}

namespace RE::BSShaderUtil
{
	/**
	 * What FO4VR's render functions pass along with the accumulator, made on the stack for each scene drawn. Flat has none: the
	 * functions of the same names lack the argument. The name is ours.
	 */
	struct SceneRenderState
	{
	public:
		/**
		 * The game's constructor: the state a scene is drawn with, for a_camera and a_accumulator, which may be null. FO4VR only.
		 */
		SceneRenderState(NiCamera* a_camera, BSShaderAccumulator* a_accumulator)
		{
			using func_t = SceneRenderState* (*)(SceneRenderState*, NiCamera*, BSShaderAccumulator*);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2812BE0) };  // VR: checked
			func(this, a_camera, a_accumulator);
		}

		// members
		void*                     unk000;            // 000
		BSGraphics::VertexShader* vertexShader;      // 008 - these four are set by BSShader::BeginTechniqueVR
		BSGraphics::HullShader*   hullShader;        // 010
		BSGraphics::DomainShader* domainShader;      // 018
		BSGraphics::PixelShader*  pixelShader;       // 020
		std::uint64_t             unk028;            // 028 - BeginTechniqueVR clears it
		BSShaderAccumulator*      accumulator;       // 030
		BSShader*                 shader;            // 038 - whose technique is set up, null for none
		std::uint32_t             technique;         // 040
		const BSShaderMaterial*   material;          // 048 - the one that is set up
		bool                      unk050;            // 050
		std::int32_t              renderTarget;      // 054 - an index into the render target manager's, -1 for none
		std::uint32_t             unk058;            // 058
		std::uint32_t             unk05C;            // 05C
		NiCamera*                 camera;            // 060
		bool                      unk068;            // 068
		float                     unk06C[6];         // 06C
		std::uint32_t             viewport[4];       // 084 - the render target manager's
		float                     unk094;            // 094
		std::uint8_t              unk098[0x6];       // 098
		std::uint64_t             unk0A0;            // 0A0
		std::uint32_t             unk0A8;            // 0A8
		float                     unk0AC;            // 0AC
		float                     unk0B0;            // 0B0
		std::uint32_t             unk0B4;            // 0B4
		std::uint64_t             unk0B8;            // 0B8
		std::uint32_t             unk0C0;            // 0C0
		std::uint32_t             unk0C4[2][16][4];  // 0C4
		std::uint16_t             unk2C4;            // 2C4
	};
	static_assert(sizeof(SceneRenderState) == 0x2C8);

	/**
	 * Draws what a_accumulator holds, as AccumulateScene filled it, with a_camera: into the render targets that are set. Inside the
	 * frame's own draw only.
	 */
	inline void RenderScene(NiCamera* a_camera, BSShaderAccumulator* a_accumulator, bool a_useJitter)
	{
		if (REL::Module::IsVR()) {
			using func_t = void (*)(NiCamera*, BSShaderAccumulator*, SceneRenderState*, bool);
			static REL::Relocation<func_t> func{ REL::VariantID(1310228, 2317576, 0x27FF820) };  // VR: checked
			SceneRenderState               state(a_camera, a_accumulator);
			return func(a_camera, a_accumulator, &state, a_useJitter);
		}
		using func_t = decltype(&RenderScene);
		static REL::Relocation<func_t> func{ REL::VariantID(1310228, 2317576, 0x27FF820) };  // VR: checked
		return func(a_camera, a_accumulator, a_useJitter);
	}

	// Culls a_scene for a_camera and hands what is seen to the accumulator of a_process. For the render thread.
	inline void AccumulateScene(NiCamera* a_camera, NiAVObject* a_scene, BSCullingProcess& a_process, bool a_fadeNodeOnVisible)
	{
		using func_t = decltype(&AccumulateScene);
		static REL::Relocation<func_t> func{ REL::RelocationID(1551978, 2317574) };  // VR: checked
		return func(a_camera, a_scene, a_process, a_fadeNodeOnVisible);
	}

	// AccumulateScene for each object of a_scenes. For the render thread.
	inline void AccumulateSceneArray(NiCamera* a_camera, BSTArray<NiPointer<NiAVObject>>& a_scenes, BSCullingProcess& a_process, bool a_skipHidden)
	{
		using func_t = decltype(&AccumulateSceneArray);
		static REL::Relocation<func_t> func{ REL::RelocationID(899120, 2317575) };  // VR: checked
		return func(a_camera, a_scenes, a_process, a_skipHidden);
	}

	// Drops the render passes of every geometry under a_object, through its shader property. For the render thread:
	// the passes are what it draws.
	inline void ClearRenderPasses(NiAVObject* a_object)
	{
		using func_t = decltype(&ClearRenderPasses);
		static REL::Relocation<func_t> func{ REL::RelocationID(613616, 2317600) };  // VR: checked
		return func(a_object);
	}

	// Gives a_camera a frustum of a_fov degrees. The far distance comes before the near one; equal ones make a frustum
	// without depth. FO4VR gives each view the headset's eye projection instead (not symmetric) unless a debug override is
	// set; there a_fov only sets the camera's LOD factor (+0x224), as it does on every version.
	inline void SetCameraFOV(NiCamera* a_camera, float a_fov, float a_far, float a_near)
	{
		using func_t = decltype(&SetCameraFOV);
		static REL::Relocation<func_t> func{ REL::RelocationID(1463640, 2317602) };  // VR: verified
		return func(a_camera, a_fov, a_far, a_near);
	}

	// Fades the materials of everything under a_object to a_alpha.
	inline void SetMaterialAlpha(NiAVObject* a_object, float a_alpha, bool a_onlyFade)
	{
		using func_t = decltype(&SetMaterialAlpha);
		static REL::Relocation<func_t> func{ REL::RelocationID(211260, 2317566) };  // VR: checked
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
		static REL::Relocation<func_t> func{ REL::RelocationID(1098043, 2317589) };  // VR: tested
		return func(a_radius, a_color, a_unk3, a_segments, a_rings);
	}

	/**
	 * Sets the horizontal field of view, in degrees, of a scene graph's camera, or of a_camera when it isn't null.
	 * The settings can lock the value; a_force sets it anyway. With a_setLODMult the camera's LOD
	 * factor follows the field of view.
	 */
	inline void SetCameraFOV(BSSceneGraph* a_sceneGraph, float a_fov, bool a_force, NiCamera* a_camera, bool a_setLODMult)
	{
		using func_t = void (*)(BSSceneGraph*, float, bool, NiCamera*, bool);
		static REL::Relocation<func_t> func{ REL::RelocationID(1491349, 2317601) };  // VR: checked
		return func(a_sceneGraph, a_fov, a_force, a_camera, a_setLODMult);
	}

	/**
	 * The matrix that projects the world along a_direction, which needs no unit length, for the space a_transform gives:
	 * 16 floats, aligned to 16 bytes.
	 */
	inline void GenerateWorldSpaceProjectionFromWorldSpaceVector(const NiPoint3& a_direction, const NiTransform& a_transform, float* a_projection)
	{
		using func_t = decltype(&GenerateWorldSpaceProjectionFromWorldSpaceVector);
		static REL::Relocation<func_t> func{ REL::RelocationID(406838, 2317587) };  // VR: checked
		return func(a_direction, a_transform, a_projection);
	}
}
