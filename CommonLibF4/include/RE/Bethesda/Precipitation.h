#pragma once

#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BGSShaderParticleGeometryData;
	class BSGeometry;
	class BSParticleShaderCubeEmitter;
	class NiCamera;

	class BSCullingProcess;
	class BSGeometry;
	class BSShaderAccumulator;
	class NiCamera;

	/**
	 * The sky's rain and snow: the particles, and the map of what shelters from them.
	 */
	class __declspec(novtable) Precipitation
	{
	public:
		static constexpr auto RTTI{ RTTI::Precipitation };
		static constexpr auto VTABLE{ VTABLE::Precipitation };

		// add
		virtual ~Precipitation();  // 00

		/**
		 * Draws the map of what shelters from the rain; the frame's own draw calls it.
		 */
		static void RenderOcclusionMap()
		{
			using func_t = decltype(&Precipitation::RenderOcclusionMap);
			static REL::Relocation<func_t> func{ REL::RelocationID(1114882, 2208812) };  // VR: checked
			return func();
		}

		/**
		 * Takes the current and the previous weather's particles out of the scene.
		 */
		void FlushAll()
		{
			using func_t = decltype(&Precipitation::FlushAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(258883, 2208821) };  // VR: checked
			return func(this);
		}

		/**
		 * Whether the map of what shelters from the rain is used, see ToggleRainOcclusion.
		 */
		[[nodiscard]] static bool& GetOcclusionEnabled()
		{
			static REL::Relocation<bool*> data{ REL::RelocationID(834419, 2692284, 834419, 4799576) };  // VR: tested
			return *data;
		}

		/**
		 * The width of the box around the camera that the map of what shelters from the rain covers, in game units.
		 */
		[[nodiscard]] static float& GetOcclusionBoxSize()
		{
			static REL::Relocation<float*> data{ REL::RelocationID(153127, 2692285, 153127, 4799577) };  // VR: checked
			return *data;
		}

		/**
		 * The direction the rain falls in, which the map is drawn along; UpdateRainOcclusionData writes it each frame.
		 */
		[[nodiscard]] static NiPoint3& GetOcclusionDirection()
		{
			static REL::Relocation<NiPoint3*> data{ REL::RelocationID(348873, 2692288, 348873, 4799580) };  // VR: checked
			return *data;
		}

		/**
		 * Switches GetOcclusionEnabled.
		 */
		static void ToggleRainOcclusion()
		{
			using func_t = decltype(&Precipitation::ToggleRainOcclusion);
			static REL::Relocation<func_t> func{ REL::RelocationID(1007797, 2208813) };  // VR: tested
			return func();
		}

		/**
		 * Makes the geometry of a weather's precipitation in a_geometry.
		 */
		static void CreatePrecip(NiPointer<BSGeometry>& a_geometry, BGSShaderParticleGeometryData& a_data, float& a_unk3, float& a_unk4)
		{
			using func_t = decltype(&Precipitation::CreatePrecip);
			static REL::Relocation<func_t> func{ REL::RelocationID(338325, 2208822) };  // VR: checked
			return func(a_geometry, a_data, a_unk3, a_unk4);
		}

		/**
		 * Draws the map of what shelters one emitter's rain; RenderOcclusionMap calls it inside the frame's own draw.
		 */
		void RenderOcclusionMapImpl(BSParticleShaderCubeEmitter* a_emitter)
		{
			using func_t = decltype(&Precipitation::RenderOcclusionMapImpl);
			static REL::Relocation<func_t> func{ REL::VariantID(856638, 2208823, 0x6350C0) };  // VR: checked
			return func(this, a_emitter);
		}

		/**
		 * Works out GetOcclusionDirection from the wind and the particles' speed.
		 */
		void UpdateRainOcclusionData(BGSShaderParticleGeometryData* a_data)
		{
			using func_t = decltype(&Precipitation::UpdateRainOcclusionData);
			static REL::Relocation<func_t> func{ REL::VariantID(1171599, 2208825, 0x635AF0) };  // VR: checked
			return func(this, a_data);
		}

		/**
		 * Makes the particles of the sky's current and last weather and fades them with the change between the two. Once a frame, by
		 * Sky::Update.
		 */
		void Update(float a_delta)
		{
			using func_t = decltype(&Precipitation::Update);
			static REL::Relocation<func_t> func{ REL::VariantID(1298357, 2208820, 0x634990) };  // VR: checked
			return func(this, a_delta);
		}

		/**
		 * The 16 numbers of the matrix that takes a place in the world to the precipitation map. FO4VR has no such global
		 * (address 0 there).
		 */
		[[nodiscard]] static float* GetOcclusionMatrix()
		{
			static REL::Relocation<float*> data{ REL::VariantID(817636, 2713095, 0) };  // VR: broken (VR has none)
			return data.address() ? data.get() : nullptr;
		}

		// members
		std::uint8_t                   unk08[0x48];           // 08
		NiPointer<NiCamera>            occlusionCamera;       // 50 - the camera of the map of what shelters from the rain
		NiPointer<BSShaderAccumulator> occlusionAccumulator;  // 58
		std::uint64_t                  unk60;                 // 60
		BSCullingProcess*              occlusionCuller;       // 68
		BSFixedString                  wetnessEnvMap;         // 70
		std::uint64_t                  wetnessEnvMapTexture;  // 78
		NiPointer<BSGeometry>          particles;             // 80 - the current weather's
		NiPointer<BSGeometry>          previousParticles;     // 88 - the ones that fade out
		float                          precipUpdateValue;     // 90
		float                          precipFadeScale;       // 94
		float                          prevPrecipFade;        // 98
		float                          prevPrecipOcclusion;   // 9C
	};
	static_assert(offsetof(Precipitation, occlusionCuller) == 0x68);
	static_assert(offsetof(Precipitation, previousParticles) == 0x88);
	static_assert(sizeof(Precipitation) == 0xA0);
}
