#pragma once

namespace RE
{
	namespace BSRandom
	{
		inline std::uint32_t UnsignedInt(std::uint32_t a_min, std::uint32_t a_max)
		{
			using func_t = decltype(&BSRandom::UnsignedInt);
			static REL::Relocation<func_t> func{ REL::RelocationID(694400, 2267950) };
			return func(a_min, a_max);
		}

		// A number from a_min up to a_max, from the game's generator.
		inline std::int32_t Int(std::int32_t a_min, std::int32_t a_max)
		{
			using func_t = decltype(&BSRandom::Int);
			static REL::Relocation<func_t> func{ REL::RelocationID(1212543, 2267952) };  // VR: tested
			return func(a_min, a_max);
		}

		inline float Float(float a_min, float a_max)
		{
			using func_t = decltype(&BSRandom::Float);
			static REL::Relocation<func_t> func{ REL::RelocationID(1118937, 2267953) };  // VR: tested
			return func(a_min, a_max);
		}

		inline float Float0To1()
		{
			using func_t = decltype(&BSRandom::Float0To1);
			static REL::Relocation<func_t> func{ REL::RelocationID(1025602, 2267954) };  // VR: tested
			return func();
		}
	}
}
