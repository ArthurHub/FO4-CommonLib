#pragma once

#include "RE/Bethesda/BSFixedString.h"
#include "RE/Bethesda/BSTObjectArena.h"
#include "RE/Bethesda/BSTSmartPointer.h"
#include "RE/Bethesda/Movement.h"
#include "RE/NetImmerse/NiPoint.h"

namespace RE
{
	/**
	 * A BSIntrusiveRefCounted of the engine's.
	 */
	class __declspec(novtable) AnimationSpeedContour :
		public BSIntrusiveRefCounted  // 08
	{
	public:
		static constexpr auto RTTI{ RTTI::AnimationSpeedContour };
		static constexpr auto VTABLE{ VTABLE::AnimationSpeedContour };

		// add
		virtual ~AnimationSpeedContour();                                              // 00
		virtual std::uint32_t GetGraphSpeedForRequestedSpeedAndDirectionImpl() const;  // 01 - PDB: IndividualClipAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionImpl(AnimationSpeedInformationTypes::RequestedSpeed const &,float,BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,16> const &,AnimationSpeedInformationTypes::GraphSpeedInput &,BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment,BSTObjectArenaScrapAlloc,16> &)const
		virtual void          GetOptimalSpeedsForDirectionImpl();                      // 02 - PDB: IndividualClipAnimationSpeedContour::GetOptimalSpeedsForDirectionImpl(float,BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed>&)
		virtual bool          CreateDirectionalMinAndMaxArraysImpl() const;            // 03 - PDB: CollectionAnimationSpeedContour::CreateDirectionalMinAndMaxArraysImpl(BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator> &,BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>,BSTArrayHeapAllocator> &)const
		virtual void          Unk_04();                                                // 04
		virtual void          LoadBinaryImpl();                                        // 05 - PDB: IndividualClipAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream&,uint)

		/**
		 * What the behavior graph has to be told so that the animation moves at a speed in a direction: the graph's
		 * speed in a_input, and in a_adjustments the variable and the event that lead to this contour's clips. It asks
		 * slot 1 for the speed and returns its answer.
		 */
		[[nodiscard]] std::uint32_t GetGraphSpeedForRequestedSpeedAndDirection(const AnimationSpeedInformationTypes::RequestedSpeed& a_speed, float a_direction, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& a_lastAdjustments, AnimationSpeedInformationTypes::GraphSpeedInput& a_input, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& a_adjustments) const
		{
			using func_t = decltype(&AnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirection);
			static REL::Relocation<func_t> func{ REL::RelocationID(289793, 2257819) };  // VR: checked
			return func(this, a_speed, a_direction, a_lastAdjustments, a_input, a_adjustments);
		}

		// members
		std::uint32_t pad0C;                        // 0C
		std::uint8_t  directionMin[0x18];           // 10 - a BSTArray: the lowest speed of each direction
		std::uint8_t  directionMax[0x18];           // 28 - a BSTArray: the highest speed of each direction
		BSFixedString eventToReachNode;             // 40
		BSFixedString stateVariableToSet;           // 48
		std::int32_t  stateToSet;                   // 50
		float         moveStopDistanceSpeedFactor;  // 54
	};
	static_assert(sizeof(AnimationSpeedContour) == 0x58);

	/**
	 * A AnimationSpeedContour of the engine's.
	 */
	class __declspec(novtable) CollectionAnimationSpeedContour :
		public AnimationSpeedContour  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::CollectionAnimationSpeedContour };
		static constexpr auto VTABLE{ VTABLE::CollectionAnimationSpeedContour };

		// members
		std::uint8_t contours[0x18];       // 58 - a BSTArray of counted AnimationSpeedContours
		bool         directionCollection;  // 70 - its contours are directions, merged; else speeds
	};
	static_assert(sizeof(CollectionAnimationSpeedContour) == 0x78);

	/**
	 * A AnimationSpeedContour of the engine's.
	 */
	class __declspec(novtable) IndividualClipAnimationSpeedContour :
		public AnimationSpeedContour  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::IndividualClipAnimationSpeedContour };
		static constexpr auto VTABLE{ VTABLE::IndividualClipAnimationSpeedContour };

		// members
		NiPoint3      offset;    // 58
		BSFixedString clipName;  // 68
		std::uint32_t unk70;     // 70
	};
	static_assert(sizeof(IndividualClipAnimationSpeedContour) == 0x78);

	/**
	 * A AnimationSpeedContour of the engine's.
	 */
	class __declspec(novtable) SpeedSampledAnimationSpeedContour :
		public AnimationSpeedContour  // 00
	{
	public:
		static constexpr auto RTTI{ RTTI::SpeedSampledAnimationSpeedContour };
		static constexpr auto VTABLE{ VTABLE::SpeedSampledAnimationSpeedContour };

		// members
		std::uint8_t storedSpeedData[0x30];  // 58 - a BSSpeedSampleStateData
		std::uint8_t optimalSpeeds[0x18];    // 88 - a BSTArray: the best speed of each direction
		bool         dataZeroCentered;       // A0 - the directions run from -pi to pi already
	};
	static_assert(sizeof(SpeedSampledAnimationSpeedContour) == 0xA8);
}
