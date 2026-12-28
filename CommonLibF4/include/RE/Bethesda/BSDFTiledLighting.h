#pragma once

#include "RE/Bethesda/Settings.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"
#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSLight;
	class BSIStream;

	namespace BSGraphics
	{
		struct Buffer;
	}

	// The lights the deferred renderer draws with a compute shader, tile by tile, instead of a volume each. The scene fills
	// one side of the double buffer while it culls (ShadowSceneNode::UpdateLightList) and the frame's draw flips it.
	namespace BSDFTiledLighting
	{
		inline constexpr std::size_t MAX_LIGHTS{ 625 };

		/**
		 * One light as the compute shader reads it. FO4VR's has its place in the view of each eye.
		 */
		struct LightRecord
		{
		public:
			// members
			std::uint32_t flags;  // 00 - 1 point light, 2 no roughness, 4 no rim light, 8 attenuation only, 10 specular
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
			float    viewPosition[2][4];  // 04 - per eye
			float    radius;              // 24
			NiColor  color;               // 28
			NiPoint3 attenuation;         // 34 - the falloff's coefficients
#else
			NiPoint3      viewPosition;  // 04
			float         radius;        // 10
			NiColor       color;         // 14
			NiPoint3      attenuation;   // 20 - the falloff's coefficients
			std::uint32_t pad2C;         // 2C
#endif
		};
#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		static_assert(sizeof(LightRecord) == 0x40);
#else
		static_assert(sizeof(LightRecord) == 0x30);
#endif

		/**
		 * The side of the double buffer that is filled now, 0 or 1.
		 */
		[[nodiscard]] inline std::uint32_t& GetWriteSide()
		{
			static REL::Relocation<std::uint32_t*> data{ REL::RelocationID(1577505, 2713010) };  // VR: checked
			return *data;
		}

		/**
		 * How many lights each side holds.
		 */
		[[nodiscard]] inline std::uint32_t (&GetLightCounts())[2]
		{
			static REL::Relocation<std::uint32_t(*)[2]> data{ REL::RelocationID(1366811, 2713007) };  // VR: checked
			return *data;
		}

#if !defined(FALLOUT_CROSS_VR)
		/**
		 * The lights of each side.
		 */
		[[nodiscard]] inline LightRecord (&GetLightRecords())[2][MAX_LIGHTS]
		{
			static REL::Relocation<LightRecord(*)[2][MAX_LIGHTS]> data{ REL::RelocationID(223744, 2713009) };  // VR: checked
			return *data;
		}
#endif

		/**
		 * The structured buffers the compute shader reads, one per side.
		 */
		[[nodiscard]] inline BSGraphics::Buffer* (&GetLightBuffers())[2]
		{
			static REL::Relocation<BSGraphics::Buffer*(*)[2]> data{ REL::RelocationID(489494, 2713003) };  // VR: tested
			return *data;
		}

		/**
		 * bComputeShaderDeferredTiledLighting:Display, see DrawWorld::SetDoTiledLighting.
		 */
		[[nodiscard]] inline Setting* GetEnableSetting()
		{
			static REL::Relocation<Setting*> setting{ REL::RelocationID(1268028, 2677971, 1268028, 4784639) };  // VR: tested
			return setting.get();
		}

		/**
		 * iTiledLightingMinLights:Display: with fewer lights each gets a volume of its own.
		 */
		[[nodiscard]] inline Setting* GetMinLightsSetting()
		{
			static REL::Relocation<Setting*> setting{ REL::VariantID(343723, 2677973, 0x391DC28, 4784641) };  // VR: tested
			return setting.get();
		}

#if defined(ENABLE_FALLOUT_VR) && !defined(FALLOUT_CROSS_VR)
		/**
		 * Adds a light to the side that is filled now, with its view position for each eye. No bounds check: keep the count
		 * under MAX_LIGHTS. For the scene's culling; a_type is 0 for a point light and the four bools are the record's flags.
		 */
		inline void AddLight(std::uint32_t a_type, const float (&a_leftPosition)[4], const float (&a_rightPosition)[4], float a_radius, const NiColor& a_color, const NiPoint3& a_attenuation, bool a_noRoughness, bool a_noRimLight, bool a_attenuationOnly, bool a_specular)
		{
			using func_t = decltype(&AddLight);
			static REL::Relocation<func_t> func{ REL::VariantID(0, 0, 0x2889940) };  // VR: checked
			return func(a_type, a_leftPosition, a_rightPosition, a_radius, a_color, a_attenuation, a_noRoughness, a_noRimLight, a_attenuationOnly, a_specular);
		}
#elif !defined(FALLOUT_CROSS_VR)
		/**
		 * Adds a light to the side that is filled now. No bounds check: keep the count under MAX_LIGHTS. For the scene's
		 * culling; a_type is 0 for a point light and the four bools are the record's flags.
		 */
		inline void AddLight(std::uint32_t a_type, const NiPoint3& a_viewPosition, float a_radius, const NiColor& a_color, const NiPoint3& a_attenuation, bool a_noRoughness, bool a_noRimLight, bool a_attenuationOnly, bool a_specular)
		{
			using func_t = decltype(&AddLight);
			static REL::Relocation<func_t> func{ REL::VariantID(1250844, 2318542, 0) };  // VR: broken (VR's takes a position for each eye)
			return func(a_type, a_viewPosition, a_radius, a_color, a_attenuation, a_noRoughness, a_noRimLight, a_attenuationOnly, a_specular);
		}
#endif

		/**
		 * Packs one light of the scene for the tiled lighting. ShadowSceneNode::UpdateLightList calls it for each;
		 * a_data is what that call has set up. a_remove is set for a light nothing holds any more. The result says to
		 * go on.
		 */
		[[nodiscard]] inline std::uint32_t UpdateLightListTiledPackingCallback(void* a_data, NiPointer<BSLight>& a_light, bool& a_remove)
		{
			using func_t = decltype(&UpdateLightListTiledPackingCallback);
			static REL::Relocation<func_t> func{ REL::VariantID(999390, 2317525, 0x27EE6C0) };  // VR: checked
			return func(a_data, a_light, a_remove);
		}

		/**
		 * Loads the tiled lighting's compute shader and makes its buffers, when bComputeShaderDeferredTiledLighting is
		 * on.
		 */
		inline void InitSDM(BSIStream* a_stream)
		{
			using func_t = decltype(&InitSDM);
			static REL::Relocation<func_t> func{ REL::VariantID(186923, 2318543, 0x2889A80) };  // VR: checked
			return func(a_stream);
		}
	}
}
