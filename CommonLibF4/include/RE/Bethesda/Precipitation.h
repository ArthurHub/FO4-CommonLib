#pragma once

#include "RE/NetImmerse/NiSmartPointer.h"

namespace RE
{
	class BSCullingProcess;
	class BSGeometry;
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
			static REL::Relocation<func_t> func{ REL::RelocationID(1114882, 2208812) };  // VR: tested
			return func();
		}

		/**
		 * Takes the current and the previous weather's particles out of the scene.
		 */
		void FlushAll()
		{
			using func_t = decltype(&Precipitation::FlushAll);
			static REL::Relocation<func_t> func{ REL::RelocationID(258883, 2208821) };  // VR: tested
			return func(this);
		}

		// members
		std::uint8_t          unk08[0x48];        // 08
		NiPointer<NiCamera>   occlusionCamera;    // 50 - the camera of the map of what shelters from the rain
		std::uint8_t          unk58[0x10];        // 58
		BSCullingProcess*     occlusionCuller;    // 68
		std::uint8_t          unk70[0x10];        // 70
		NiPointer<BSGeometry> particles;          // 80 - the current weather's
		NiPointer<BSGeometry> previousParticles;  // 88 - the ones that fade out
		std::uint8_t          unk90[0x10];        // 90
	};
	static_assert(offsetof(Precipitation, occlusionCuller) == 0x68);
	static_assert(offsetof(Precipitation, previousParticles) == 0x88);
	static_assert(sizeof(Precipitation) == 0xA0);
}
