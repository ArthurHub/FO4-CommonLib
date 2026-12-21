#pragma once

namespace RE
{
	class hkbContext;
	class hkbGeneratorOutput;

	// Havok Behavior's node that plays one animation clip. Only its update and generate are bound, the functions in
	// its vtable's slots 8 and 23 on every runtime: its members and bases aren't mapped, so take one from the engine.
	class hkbClipGenerator
	{
	public:
		static constexpr auto RTTI{ RTTI::hkbClipGenerator };
		static constexpr auto VTABLE{ VTABLE::hkbClipGenerator };

		hkbClipGenerator() = delete;
		hkbClipGenerator(const hkbClipGenerator&) = delete;
		hkbClipGenerator& operator=(const hkbClipGenerator&) = delete;

		// hkbClipGenerator::update, the clip's own: a_timestep in seconds.
		void Update(hkbContext& a_context, float a_timestep)
		{
			using func_t = decltype(&hkbClipGenerator::Update);
			static REL::Relocation<func_t> func{ REL::VariantID(935260, 2261061, 0x192D0D0) };  // VR: tested
			return func(this, a_context, a_timestep);
		}

		// hkbClipGenerator::generate, the clip's own: writes the clip's pose into a_output. A clip has no children, so
		// a_activeChildrenOutput isn't read.
		void Generate(hkbContext& a_context, const hkbGeneratorOutput** a_activeChildrenOutput, hkbGeneratorOutput& a_output, float a_timeOffset)
		{
			using func_t = decltype(&hkbClipGenerator::Generate);
			static REL::Relocation<func_t> func{ REL::VariantID(1091200, 2261065, 0x192D9A0) };  // VR: tested
			return func(this, a_context, a_activeChildrenOutput, a_output, a_timeOffset);
		}
	};
}
