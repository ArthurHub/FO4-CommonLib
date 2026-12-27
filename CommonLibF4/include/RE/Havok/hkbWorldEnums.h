#pragma once

namespace RE
{
	struct hkbBlendCurveUtils
	{
	public:
		enum class BlendCurve : std::int32_t
		{
			kSmooth = 0,
			kLinear = 1,
			kLinearToSmooth = 2,
			kSmoothToLinear = 3
		};

		/**
		 * The weight of a blend at a time between 0 and 1, by the curve's kind.
		 */
		[[nodiscard]] static float evaluateBlendCurve(std::int32_t a_curve, float a_time)
		{
			using func_t = decltype(&hkbBlendCurveUtils::evaluateBlendCurve);
			static REL::Relocation<func_t> func{ REL::RelocationID(703643, 2258401) };  // VR: checked
			return func(a_curve, a_time);
		}

		// members
		std::uint8_t unk00[0x1];  // 00
	};
	static_assert(sizeof(hkbBlendCurveUtils) == 0x1);

	struct hkbToolNodeType
	{
	public:
		enum class NodeType : std::int32_t
		{
			kUnknown = 0,
			kStateMachine = 1,
			kClip = 2,
			kBlend = 4,
			kModifier = 8,
			kGenerator = 16,
			kModifierGenerator = 32,
			kTransitionEffect = 64,
			kBehaviorFileReference = 128
		};

		// members
		std::uint8_t unk00[0x1];  // 00
	};
	static_assert(sizeof(hkbToolNodeType) == 0x1);

	struct hkbWorldEnums
	{
	public:
		enum class SimulationState : std::int32_t
		{
			kPlay = 0,
			kPause = 1,
			kStep = 2,
			kStop = 3
		};

		enum class AccumulateMotionState : std::int32_t
		{
			kAccumulateMotion = 0,
			kDoNotAccumulateMotion = 1
		};

		// members
		std::uint8_t unk00[0x1];  // 00
	};
	static_assert(sizeof(hkbWorldEnums) == 0x1);
}
