#pragma once

namespace RE
{
	namespace BSRandom
	{
		/**
		 * Seeds the game's generator (a Mersenne Twister) with a_seed, 1 for 0; the first call also fills the engine's table
		 * of 512 random floats.
		 */
		inline void Init(std::uint32_t a_seed)
		{
			using func_t = decltype(&BSRandom::Init);
			static REL::Relocation<func_t> func{ REL::VariantID(455270, 2267947, 0x1B95490) };  // VR: tested
			return func(a_seed);
		}

		inline std::uint32_t UnsignedInt(std::uint32_t a_min, std::uint32_t a_max)
		{
			using func_t = std::uint32_t (*)(std::uint32_t, std::uint32_t);  // CHANGED: was decltype(&BSRandom::UnsignedInt), now overloaded
			static REL::Relocation<func_t> func{ REL::RelocationID(694400, 2267950) };
			return func(a_min, a_max);
		}

		// A number from a_min up to a_max, from the game's generator.
		inline std::int32_t Int(std::int32_t a_min, std::int32_t a_max)
		{
			using func_t = std::int32_t (*)(std::int32_t, std::int32_t);                 // CHANGED: was decltype(&BSRandom::Int), now overloaded
			static REL::Relocation<func_t> func{ REL::RelocationID(1212543, 2267952) };  // VR: tested
			return func(a_min, a_max);
		}

		// CHANGED: UnsignedInt and Int are overloaded now, so &BSRandom::UnsignedInt and &BSRandom::Int are ambiguous:
		// cast to the function type meant, e.g. static_cast<std::uint32_t (*)(std::uint32_t, std::uint32_t)>.

		// A random 32-bit number from the game's generator.
		inline std::uint32_t UnsignedInt()
		{
			using func_t = std::uint32_t (*)();
			static REL::Relocation<func_t> func{ REL::RelocationID(960019, 2267949) };  // VR: tested
			return func();
		}

		// A number from 0 up to a_max, a_max left out.
		inline std::uint32_t UnsignedInt(std::uint32_t a_max)
		{
			using func_t = std::uint32_t (*)(std::uint32_t);
			static REL::Relocation<func_t> func{ REL::RelocationID(1053275, 2267948) };  // VR: tested
			return func(a_max);
		}

		// A random signed 32-bit number from the game's generator.
		inline std::int32_t Int()
		{
			using func_t = std::int32_t (*)();
			static REL::Relocation<func_t> func{ REL::RelocationID(1478604, 2267951) };  // VR: tested
			return func();
		}

		inline float Float(float a_min, float a_max)
		{
			using func_t = decltype(&BSRandom::Float);
			static REL::Relocation<func_t> func{ REL::RelocationID(1118937, 2267953) };  // VR: checked
			return func(a_min, a_max);
		}

		inline float Float0To1()
		{
			using func_t = decltype(&BSRandom::Float0To1);
			static REL::Relocation<func_t> func{ REL::RelocationID(1025602, 2267954) };  // VR: checked
			return func();
		}

		// A number from -1 to 1.
		inline float FloatNeg1To1()
		{
			using func_t = float (*)();
			static REL::Relocation<func_t> func{ REL::RelocationID(932454, 2267956) };  // VR: tested
			return func();
		}

		// An angle from 0 to 2 pi, in radians.
		inline float FloatTwoPi()
		{
			using func_t = float (*)();
			static REL::Relocation<func_t> func{ REL::RelocationID(1544113, 2267957) };  // VR: tested
			return func();
		}

		// An angle from -pi to pi, in radians.
		inline float FloatNegPiToPi()
		{
			using func_t = float (*)();
			static REL::Relocation<func_t> func{ REL::RelocationID(573403, 2267958) };  // VR: tested
			return func();
		}
	}
}
