#pragma once

namespace RE
{
	/**
	 * A class of the engine's. Its fields are not mapped.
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

		// members
		std::uint8_t unk08[0x98];  // 08
	};
	static_assert(sizeof(Precipitation) == 0xA0);
}
