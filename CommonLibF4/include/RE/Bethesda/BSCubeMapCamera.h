#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/Bethesda/MemoryManager.h"
#include "RE/NetImmerse/NiCamera.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSShaderAccumulator;

	class CubeMapSide
	{
	public:
		// members
		std::uint32_t side;        // 00
		float         renderTime;  // 04
	};
	static_assert(sizeof(CubeMapSide) == 0x8);

	// Draws a scene into the faces of a cube map, as for the water's reflections.
	class __declspec(novtable) BSCubeMapCamera :
		public NiCamera  // 000
	{
	public:
		static constexpr auto RTTI{ RTTI::BSCubeMapCamera };
		static constexpr auto VTABLE{ VTABLE::BSCubeMapCamera };
		static constexpr auto Ni_RTTI{ Ni_RTTI::BSCubeMapCamera };

		enum class FaceEnableFlags
		{
			kEnablePosX = 0x1,
			kEnableNegX = 0x2,
			kEnablePosY = 0x4,
			kEnableNegY = 0x8,
			kEnablePosZ = 0x10,
			kEnableNegZ = 0x20,
			kEnableAll = 0x3F
		};

		enum class Face
		{
			kPosX = 0x0,
			kNegX = 0x1,
			kPosY = 0x2,
			kNegY = 0x3,
			kPosZ = 0x4,
			kNegZ = 0x5
		};

		// add
		// Draws the faces now: only for the render thread.
		void Click(FaceEnableFlags a_faceEnableFlags, bool a_silhouette, bool a_clearScene, bool a_lodOnly)  // 3A
		{
			REL::RelocateVirtual<decltype(&BSCubeMapCamera::Click)>(0x3A, 0x3D, this, a_faceEnableFlags, a_silhouette, a_clearScene, a_lodOnly);
		}

		/**
		 * A new camera on the game's heap with nothing to draw yet (AddCubeMapScene). Hold it in a NiPointer.
		 */
		[[nodiscard]] static BSCubeMapCamera* Create()
		{
			using func_t = BSCubeMapCamera* (*)(void*);
			static REL::Relocation<func_t> func{ REL::VariantID(941893, 2318825, 0x28988F0) };  // VR: tested
			const auto                     memory = aligned_alloc(0x10, REL::Module::IsVR() ? 0x270 : 0x1E0);
			return memory ? func(memory) : nullptr;
		}

		/**
		 * Adds an object, with what is under it, to what the camera draws; the camera holds it.
		 */
		void AddCubeMapScene(NiAVObject* a_scene)
		{
			using func_t = decltype(&BSCubeMapCamera::AddCubeMapScene);
			static REL::Relocation<func_t> func{ REL::VariantID(1420188, 2213983, 0x7D4C40) };  // VR: tested
			return func(this, a_scene);
		}

		/**
		 * Turns the camera to look out of a face of the cube.
		 */
		void SetupTransformation(Face a_face)
		{
			using func_t = decltype(&BSCubeMapCamera::SetupTransformation);
			static REL::Relocation<func_t> func{ REL::VariantID(1166706, 2318828, 0x2898BF0) };  // VR: checked
			return func(this, a_face);
		}

		// members
		BSTArray<NiPointer<NiAVObject>> cubeMapScene;           // 1A0, VR 230
		NiPointer<BSShaderAccumulator>  accumulator;            // 1B8, VR 248
		NiPointer<BSShaderAccumulator>  accumulatorBackground;  // 1C0, VR 250
		NiPointer<NiCamera>             cameraBackground;       // 1C8, VR 258
		NiColorA                        silhouetteColor;        // 1D0, VR 260
	};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
	static_assert(sizeof(BSCubeMapCamera) == 0x270);
#else
	static_assert(sizeof(BSCubeMapCamera) == 0x1E0);
#endif
}
