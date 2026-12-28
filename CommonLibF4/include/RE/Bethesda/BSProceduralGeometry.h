#pragma once

#include "RE/Bethesda/BSTArray.h"
#include "RE/NetImmerse/NiColor.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	class BSTextureSet;
	class NiNode;

	/**
	 * A curve through control points, with samples along it that tell how far each is from the start. The points come first, then
	 * whoever fills them in samples the curve; the functions here only read the samples.
	 */
	class BSBezierCurve
	{
	public:
		struct Sample
		{
		public:
			// members
			NiPoint3 position;             // 00
			float    approximateDistance;  // 0C - from the start, along the samples
		};
		static_assert(sizeof(Sample) == 0x10);

		/**
		 * The constructor: both arrays empty.
		 */
		[[nodiscard]] BSBezierCurve* ctor()
		{
			using func_t = decltype(&BSBezierCurve::ctor);
			static REL::Relocation<func_t> func{ REL::RelocationID(257547, 2276461) };  // VR: checked
			return func(this);
		}

		/**
		 * The place about a_distance along the curve: the samples give how far through it that is, the points where it lies.
		 */
		void GetPositionAtDistance(float a_distance, NiPoint3& a_position) const
		{
			using func_t = decltype(&BSBezierCurve::GetPositionAtDistance);
			static REL::Relocation<func_t> func{ REL::RelocationID(762218, 2276466) };  // VR: checked
			return func(this, a_distance, a_position);
		}

		/**
		 * How long the curve is: the last sample's distance.
		 */
		[[nodiscard]] float QApproximateLength() const
		{
			using func_t = decltype(&BSBezierCurve::QApproximateLength);
			static REL::Relocation<func_t> func{ REL::RelocationID(29351, 2276468) };  // VR: checked
			return func(this);
		}

		// members
		BSTArray<NiPoint3> points;   // 00
		BSTArray<Sample>   samples;  // 18
	};
	static_assert(sizeof(BSBezierCurve) == 0x30);
}

/**
 * A tube along a curve, as the game's wires are made.
 */
namespace RE::BSProceduralGeometry::BendableSpline
{
	/**
	 * What a tube is made with. The values are those the game makes a wire with when nothing else is said.
	 */
	struct GenerationParams
	{
	public:
		// members
		NiPoint3      start;                       // 00 - in the node's space, as end
		NiPoint3      end;                         // 0C
		float         thickness{ 10.0f };          // 18
		float         segmentLength{ 0.0f };       // 1C
		float         segmentLengthMult{ 1.0f };   // 20
		float         slack{ 0.0f };               // 24 - how far the wire hangs down, as a part of its length
		float         flexibility{ 0.0f };         // 28
		float         windSensibility{ 0.0f };     // 2C
		bool          endDetached{ false };        // 30
		float         numTiles{ 1.0f };            // 34 - how often the texture repeats along the tube
		NiColor       color{ 0.1f, 0.1f, 0.1f };   // 38
		std::uint16_t slices{ 4 };                 // 44 - of the tube's circle
		std::uint8_t  bendAxis{ 0xFF };            // 46
		bool          scaleTextureCoords{ true };  // 47
	};
	static_assert(sizeof(GenerationParams) == 0x48);

	/**
	 * Makes the 3D of a tube from start to end, which hangs down by slack, and attaches it to a_parent. Nothing when the ends are the
	 * same place. The engine doesn't read a_unk4. a_sway has the tube move in the wind also when a_params.windSensibility is 0.
	 */
	inline void CreateInstance(NiNode* a_parent, const GenerationParams& a_params, BSTextureSet* a_textures, bool a_unk4, bool a_sway)
	{
		using func_t = void (*)(NiNode*, const GenerationParams&, BSTextureSet*, bool, bool);
		static REL::Relocation<func_t> func{ REL::RelocationID(602951, 2276107) };  // VR: checked
		return func(a_parent, a_params, a_textures, a_unk4, a_sway);
	}

	/**
	 * The same along a curve that is sampled already.
	 */
	inline void CreateInstance(NiNode* a_parent, const GenerationParams& a_params, const BSBezierCurve& a_curve, BSTextureSet* a_textures, bool a_unk5, bool a_sway)
	{
		using func_t = void (*)(NiNode*, const GenerationParams&, const BSBezierCurve&, BSTextureSet*, bool, bool);
		static REL::Relocation<func_t> func{ REL::RelocationID(43181, 2276108) };  // VR: checked
		return func(a_parent, a_params, a_curve, a_textures, a_unk5, a_sway);
	}

	/**
	 * The lowest point of a tube between two ends: the middle, moved down by the slack.
	 */
	inline void GetMidpoint(const GenerationParams& a_params, NiPoint3& a_midpoint)
	{
		using func_t = decltype(&GetMidpoint);
		static REL::Relocation<func_t> func{ REL::RelocationID(1112011, 2276109) };  // VR: checked
		return func(a_params, a_midpoint);
	}
}
